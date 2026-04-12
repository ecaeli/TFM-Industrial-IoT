#include "contiki.h"
#include "net/routing/rpl-lite/rpl.h"
#include "net/ipv6/uip-ds6-nbr.h"
#include "net/linkaddr.h"
#include "net/ipv6/uip.h"
#include "sys/log.h"
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

/* =========================
 * CONFIG LOG Y PARÁMETROS
 * ========================= */
#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

#define MAX_WHITELIST 20
#define MAX_TRACKED   20
#define MAX_ATTEMPTS  5  // Número máximo de intentos antes del baneo

PROCESS_NAME(contiki_ng_br);

/* =========================
 * ESTRUCTURAS Y VARIABLES
 * ========================= */
typedef enum {
  NAC_EMPTY = 0,
  NAC_PENDING,
  NAC_AUTHORIZED,
  NAC_BANNED      // Nuevo estado de baneo
} nac_state_t;

typedef struct {
  uip_ipaddr_t ip;
  uint8_t mac[8];
  nac_state_t state;
  uint8_t attempts; // Contador de reintentos whitelist
  uint8_t token_errors;
} nac_entry_t;

static nac_entry_t tracked_nodes[MAX_TRACKED];
uint8_t whitelist_ram[MAX_WHITELIST][8];
int nodes_count = 0;

static bool need_reload = false;
static struct etimer nbr_timer;

/* =========================
 * FUNCIONES DE WHITELIST
 * ========================= */

bool mac_en_whitelist(const uint8_t *mac) {
  for(int i = 0; i < nodes_count; i++) {
    if(memcmp(whitelist_ram[i], mac, 8) == 0) return true;
  }
  return false;
}

void cargar_desde_txt(void) {
  FILE *f;
  char linea[25];
  LOG_INFO("NAC: Sincronizando RAM con whitelist.txt...\n");

  f = fopen("/home/elizabeth/whitelist.txt", "r");
  if(f == NULL) {
    LOG_ERR("NAC: Error critico al abrir whitelist.txt\n");
    return;
  }

  nodes_count = 0;
  while(fgets(linea, sizeof(linea), f) && nodes_count < MAX_WHITELIST) {
    unsigned int m[8];
    if(sscanf(linea, "%2x%2x%2x%2x%2x%2x%2x%2x", 
       &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7]) == 8) {
      for(int i=0; i<8; i++) whitelist_ram[nodes_count][i] = (uint8_t)m[i];
      nodes_count++;
    }
  }
  fclose(f);
  LOG_INFO("NAC: RAM actualizada. %d nodos permitidos.\n", nodes_count);
}

/* Funcion para validar token */
void nac_confirm_connection(const linkaddr_t *lladdr) {
  if(lladdr == NULL) return;
  for(int i = 0; i < MAX_TRACKED; i++) {
    if(tracked_nodes[i].state == NAC_AUTHORIZED && 
       memcmp(tracked_nodes[i].mac, lladdr->u8, 8) == 0) {
      if(tracked_nodes[i].token_errors > 0) {
        LOG_INFO("NAC: Token validado correctamente para %02x%02x. Reseteando errores.\n", 
                 tracked_nodes[i].mac[6], tracked_nodes[i].mac[7]);
        tracked_nodes[i].token_errors = 0;
      }
      return;
    }
  }
}


static nac_entry_t* get_entry(const uip_ipaddr_t *ip, const uint8_t *mac) {
  for(int i=0; i<MAX_TRACKED; i++) {
    if(tracked_nodes[i].state != NAC_EMPTY) {
      if(mac && memcmp(tracked_nodes[i].mac, mac, 8) == 0) return &tracked_nodes[i];
    }
  }
  for(int i=0; i<MAX_TRACKED; i++) {
    if(tracked_nodes[i].state == NAC_EMPTY) {
      memset(&tracked_nodes[i], 0, sizeof(nac_entry_t));
      return &tracked_nodes[i];
    }
  }
  return NULL;
}

/* ==========================================================
 * NAC CORE LOGIC CON BANEO
 * ========================================================== */
bool border_router_on_dis(const uip_ipaddr_t *src, const linkaddr_t *lladdr) {
  const uint8_t *mac = (lladdr != NULL) ? lladdr->u8 : NULL;

  if(mac == NULL) return false;

  nac_entry_t *entry = get_entry(src, mac);
  if(entry == NULL) {
    LOG_ERR("NAC: Tabla de rastreo llena\n");
    return false;
  }

  /* 1. Verificar si ya está baneado */
  if(entry->state == NAC_BANNED) {
    LOG_INFO("NAC: DIS ignorado. Nodo %02x%02x sigue en lista negra (BANNED).\n", 
             mac[6], mac[7]);
    return false; 
  }

  /* 2. Verificar si ya está autorizado */
  if(entry->state == NAC_AUTHORIZED) {
    entry->token_errors++; 
    
    if(entry->token_errors >= MAX_ATTEMPTS) {
      entry->state = NAC_BANNED;
      LOG_ERR("NAC: Nodo %02x%02x autorizado por MAC pero falla Token.\n", 
              mac[6], mac[7]);
      return false; 
    }
    
    LOG_WARN("NAC: Nodo %02x%02x reincidente (Posible error Token %u/%u)\n", 
             mac[6], mac[7], entry->token_errors, MAX_ATTEMPTS);
    return true; 
  }

  /* 3. Proceso de validación */
  memcpy(entry->mac, mac, 8);
  
  if(mac_en_whitelist(mac)) {
    entry->state = NAC_AUTHORIZED;
    entry->attempts = 0; // Resetear intentos al tener éxito
    LOG_INFO("NAC: Nodo autorizado [%02x%02x]\n", mac[6], mac[7]);
    return true;
  } else {
    // Si no está en RAM, incrementamos intentos
    entry->attempts++;
    
    if(entry->attempts >= MAX_ATTEMPTS) {
      entry->state = NAC_BANNED;
      LOG_ERR("NAC: !!! BANNED !!! MAC %02x%02x excedio intentos.\n", mac[6], mac[7]);
      return false;
    }

    entry->state = NAC_PENDING;
    LOG_WARN("NAC: Desconocido (Intento %u/%u). Recargando...\n", entry->attempts, MAX_ATTEMPTS);
    
    need_reload = true;
    process_poll(&contiki_ng_br);
    return false;
  }
}

/* =========================
 * CONTIKI PROCESS
 * ========================= */
PROCESS(contiki_ng_br, "Contiki-NG Border Router NAC");
AUTOSTART_PROCESSES(&contiki_ng_br);

PROCESS_THREAD(contiki_ng_br, ev, data)
{
  PROCESS_BEGIN();

  cargar_desde_txt(); 
  etimer_set(&nbr_timer, CLOCK_SECOND * 5);

#if BORDER_ROUTER_CONF_WEBSERVER
  PROCESS_NAME(webserver_nogui_process);
  process_start(&webserver_nogui_process, NULL);
#endif

  LOG_INFO("BR NAC: Sistema de baneo activo (Max: %u intentos)\n", MAX_ATTEMPTS);

  while(1) {
    PROCESS_YIELD();

    if(need_reload || ev == PROCESS_EVENT_POLL) {
      cargar_desde_txt();
      need_reload = false;
    }

    if(ev == PROCESS_EVENT_TIMER && data == &nbr_timer) {
      etimer_reset(&nbr_timer);
    }
  }

  PROCESS_END();
}