#include "contiki.h"
#include "net/routing/rpl-lite/rpl.h"
#include "net/ipv6/uip-ds6-nbr.h"
#include "net/linkaddr.h"
#include "net/ipv6/uip.h"
#include "sys/log.h"
#include <string.h>
#include <stdio.h>
#include <stdbool.h> // //modificado: Necesario para usar bool

/* =========================
 * CONFIG LOG
 * ========================= */
#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

#define MAX_WHITELIST 20
#define MAX_TRACKED   20
PROCESS_NAME(contiki_ng_br);
/* =========================
 * ESTRUCTURAS Y VARIABLES
 * ========================= */
typedef enum {
  NAC_EMPTY = 0,
  NAC_PENDING,
  NAC_AUTHORIZED
} nac_state_t;

typedef struct {
  uip_ipaddr_t ip;
  uint8_t mac[8];
  nac_state_t state;
} nac_entry_t;

static nac_entry_t tracked_nodes[MAX_TRACKED];
uint8_t whitelist_ram[MAX_WHITELIST][8];
int nodes_count = 0;

static bool need_reload = false; // //modificado: Bandera para no bloquear el DIS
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
  char linea[20];
  LOG_INFO("NAC: Cargando whitelist desde archivo... (Asincrono)\n");

  f = fopen("/home/elizabeth/whitelist.txt", "r");
  if(f == NULL) {
    LOG_ERR("NAC: No se pudo abrir el archivo whitelist.txt\n");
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
  LOG_INFO("NAC: Whitelist cargada. %d nodos en RAM\n", nodes_count);
}

static nac_entry_t* get_entry(const uip_ipaddr_t *ip, const uint8_t *mac) {
  for(int i=0; i<MAX_TRACKED; i++) {
    if(tracked_nodes[i].state != NAC_EMPTY) {
      if(mac && memcmp(tracked_nodes[i].mac, mac, 8) == 0) return &tracked_nodes[i];
    }
  }
  for(int i=0; i<MAX_TRACKED; i++) {
    if(tracked_nodes[i].state == NAC_EMPTY) return &tracked_nodes[i];
  }
  return NULL;
}

/* ==========================================================
 * NAC CORE LOGIC
 * ========================================================== */
// //modificado: Ahora es bool para que rpl-icmp6 sepa si autorizar el DIS
bool border_router_on_dis(const uip_ipaddr_t *src, const linkaddr_t *lladdr) {
  const uint8_t *mac = (lladdr != NULL) ? lladdr->u8 : NULL;

  nac_entry_t *entry = get_entry(src, mac);
  if(entry == NULL) {
    LOG_ERR("NAC: Tabla de rastreo llena\n");
    return false;
  }

  /* Si ya esta autorizado en esta sesion, permitimos */
  if(entry->state == NAC_AUTHORIZED) {
    return true;
  }

  if(mac != NULL) {
    memcpy(entry->mac, mac, 8);
    if(mac_en_whitelist(mac)) {
      entry->state = NAC_AUTHORIZED;
      LOG_INFO("NAC: Nodo autorizado mediante RAM\n");
      return true;
    } else {
      entry->state = NAC_PENDING;
      LOG_WARN("NAC: Nodo desconocido. Solicitando recarga de archivo...\n");
      
      // //modificado: Solo activamos la bandera. La lectura se hara en el while(1)
      need_reload = true;
      process_poll(&contiki_ng_br); // Despierta el proceso principal
      return false; // Bloqueamos el DIS por ahora
    }
  }

  return false;
}

/* =========================
 * CONTIKI PROCESS
 * ========================= */
PROCESS(contiki_ng_br, "Contiki-NG Border Router NAC");
AUTOSTART_PROCESSES(&contiki_ng_br);

PROCESS_THREAD(contiki_ng_br, ev, data)
{
  PROCESS_BEGIN();

  cargar_desde_txt(); // Carga inicial al arrancar
  etimer_set(&nbr_timer, CLOCK_SECOND * 5);

#if BORDER_ROUTER_CONF_WEBSERVER
  PROCESS_NAME(webserver_nogui_process);
  process_start(&webserver_nogui_process, NULL);
#endif

  LOG_INFO("BR NAC: Iniciado correctamente\n");

  while(1) {
    PROCESS_YIELD(); // Aqui es donde el servidor web tiene tiempo para respirar

    // //modificado: Aqui ocurre la magia. El archivo se lee en tiempo de ocio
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