#include "contiki.h"
#include "net/routing/rpl-lite/rpl.h"
#include "net/ipv6/uip-ds6-nbr.h"
#include "net/linkaddr.h"
#include "net/ipv6/uip.h"
#include "sys/log.h"
#include "coap-engine.h"
#include "coap-blocking-api.h"
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

/* ==========================================================
 * CONFIGURACIÓN Y LOGS
 * ========================================================== */
#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

#define MAX_WHITELIST 20
#define MAX_TRACKED   20
#define MAX_ATTEMPTS  5  
#define SERVER_EP "coap://[bbbb::1]" 

PROCESS_NAME(contiki_ng_br);
PROCESS(nac_coap_process, "NAC CoAP Notifier");

/* ==========================================================
 * ESTRUCTURAS DE DATOS
 * ========================================================== */
typedef enum {
  NAC_EMPTY = 0,
  NAC_PENDING,      // Detectado, esperando recarga de whitelist
  NAC_AUTHORIZED,   // MAC validada, esperando confirmación de red (DAO)
  NAC_BANNED,       // Nodo bloqueado por intentos o token
  NAC_OPERATIVE     // Nodo totalmente funcional y validado
} nac_state_t;

typedef struct {
  uip_ipaddr_t ip;
  uint8_t mac[8];
  nac_state_t state;
  uint8_t attempts; 
  uint8_t token_errors;
} nac_entry_t;

/* Variables Globales */
static nac_entry_t tracked_nodes[MAX_TRACKED];
uint8_t whitelist_ram[MAX_WHITELIST][8];
int nodes_count = 0;
static bool need_reload = false;
static struct etimer nbr_timer;
static char coap_payload[128];

/* ==========================================================
 * GESTIÓN DE WHITELIST (ARCHIVO -> RAM)
 * ========================================================== */
void cargar_desde_txt() {
  FILE *f = fopen("whitelist.txt", "r");
  if(f == NULL) {
    LOG_ERR("NAC: No se pudo abrir whitelist.txt\n");
    return;
  }
  nodes_count = 0;
  char line[20];
  while(fgets(line, sizeof(line), f) && nodes_count < MAX_WHITELIST) {
    if(strlen(line) >= 4) {
      unsigned int m1, m2;
      if(sscanf(line, "%x%x", &m1, &m2) == 2) {
        memset(whitelist_ram[nodes_count], 0, 8);
        whitelist_ram[nodes_count][6] = (uint8_t)m1;
        whitelist_ram[nodes_count][7] = (uint8_t)m2;
        nodes_count++;
      }
    }
  }
  fclose(f);
  LOG_INFO("NAC: RAM actualizada. %d nodos en whitelist.\n", nodes_count);
}

bool mac_en_whitelist(const uint8_t *mac) {
  for(int i = 0; i < nodes_count; i++) {
    if(whitelist_ram[i][6] == mac[6] && whitelist_ram[i][7] == mac[7]) {
      return true;
    }
  }
  return false;
}

/* ==========================================================
 * NOTIFICACIONES COAP
 * ========================================================== */
void avisar_a_nodered(const uint8_t *mac, const char *estado) {
  snprintf(coap_payload, sizeof(coap_payload),
           "{\"mac\":\"%02x%02x%02x%02x%02x%02x%02x%02x\",\"status\":\"%s\"}",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], mac[6], mac[7], estado);
  process_post(&nac_coap_process, PROCESS_EVENT_CONTINUE, NULL);
}

/* ==========================================================
 * LÓGICA NAC CORE
 * ========================================================== */

// Llamada desde dao_input en rpl-icmp6.c
void nac_confirm_operative(const linkaddr_t *lladdr) {
  if(lladdr == NULL) return;

  for(int i = 0; i < MAX_TRACKED; i++) {
    // Comparamos usando memcmp o linkaddr_cmp con la MAC guardada
    if(tracked_nodes[i].state != NAC_EMPTY && 
       memcmp(tracked_nodes[i].mac, lladdr->u8, 8) == 0) {
      
      if(tracked_nodes[i].state == NAC_AUTHORIZED) {
        tracked_nodes[i].state = NAC_OPERATIVE;
        LOG_INFO("NAC: Token VALIDADO para %02x%02x. Nodo OPERATIVO\n", 
                 tracked_nodes[i].mac[6], tracked_nodes[i].mac[7]);
        avisar_a_nodered(tracked_nodes[i].mac, "OPERATIVO");
      }
      return;
    }
  }
}

// Lógica ante mensajes DIS
bool border_router_on_dis(const uip_ipaddr_t *src, const linkaddr_t *lladdr) {
  const uint8_t *mac = (lladdr != NULL) ? lladdr->u8 : NULL;
  if(mac == NULL) return false;

  // Buscar entrada existente
  nac_entry_t *entry = NULL;
  for(int i=0; i<MAX_TRACKED; i++) {
    if(tracked_nodes[i].state != NAC_EMPTY && memcmp(tracked_nodes[i].mac, mac, 8) == 0) {
      entry = &tracked_nodes[i];
      break;
    }
  }
  
  // 1. Detección inicial: Siempre pasa por PENDING
  if(!entry) { 
    for(int i=0; i<MAX_TRACKED; i++) {
      if(tracked_nodes[i].state == NAC_EMPTY) {
        entry = &tracked_nodes[i];
        uip_ipaddr_copy(&entry->ip, src);
        memcpy(entry->mac, mac, 8);
        entry->state = NAC_PENDING;
        entry->attempts = 0;
        entry->token_errors = 0;
        LOG_INFO("NAC: Nuevo nodo %02x%02x -> PENDING\n", mac[6], mac[7]);
        avisar_a_nodered(mac, "PENDING_VALIDATION");
        need_reload = true;
        process_poll(&contiki_ng_br);
        return false; 
      }
    }
    return false;
  }

  // 2. Manejo de estados existentes
  if(entry->state == NAC_BANNED) return false;
  if(entry->state == NAC_OPERATIVE) return true; 

  // Si ya estaba autorizado (MAC OK) pero sigue enviando DIS, hay error de Token/Red
  if(entry->state == NAC_AUTHORIZED) {
    entry->token_errors++;
    if(entry->token_errors >= MAX_ATTEMPTS) {
      entry->state = NAC_BANNED;
      LOG_ERR("NAC: Baneo por Token/Timeout en %02x%02x\n", mac[6], mac[7]);
      avisar_a_nodered(mac, "BANNED_TOKEN");
      return false;
    }
    avisar_a_nodered(mac, "TOKEN_RETRY");
    return true; 
  }

  // 3. Validación de la Whitelist (Segunda vuelta del DIS)
  if(entry->state == NAC_PENDING) {
    if(mac_en_whitelist(mac)) {
      entry->state = NAC_AUTHORIZED;
      LOG_INFO("NAC: MAC %02x%02x autorizada. Enviando Token en DIO...\n", mac[6], mac[7]);
      avisar_a_nodered(mac, "AUTHORIZED");
      return true;
    } else {
      entry->attempts++;
      LOG_WARN("NAC: Intento fallido %u/%u para %02x%02x\n", entry->attempts, MAX_ATTEMPTS, mac[6], mac[7]);
      if(entry->attempts >= MAX_ATTEMPTS) {
        entry->state = NAC_BANNED;
        avisar_a_nodered(mac, "BANNED_MAC");
        return false;
      }
      avisar_a_nodered(mac, "PENDING_RETRY");
      need_reload = true;
      process_poll(&contiki_ng_br);
      return false;
    }
  }
  return false;
}

/* ==========================================================
 * PROCESOS CONTIKI-NG
 * ========================================================== */

PROCESS(contiki_ng_br, "Border Router NAC Core");
AUTOSTART_PROCESSES(&contiki_ng_br, &nac_coap_process);

PROCESS_THREAD(contiki_ng_br, ev, data) {
  PROCESS_BEGIN();
  cargar_desde_txt(); 
  etimer_set(&nbr_timer, CLOCK_SECOND * 5);
  LOG_INFO("NAC: Border Router listo. Esperando nodos...\n");

  while(1) {
    PROCESS_YIELD();
    if(ev == PROCESS_EVENT_POLL || need_reload) {
      cargar_desde_txt();
      need_reload = false;
    }
    if(ev == PROCESS_EVENT_TIMER && data == &nbr_timer) {
      etimer_reset(&nbr_timer);
    }
  }
  PROCESS_END();
}

PROCESS_THREAD(nac_coap_process, ev, data) {
  static coap_endpoint_t server_ep;
  static coap_message_t request[1];
  PROCESS_BEGIN();
  coap_endpoint_parse(SERVER_EP, strlen(SERVER_EP), &server_ep);
  
  while(1) {
    PROCESS_YIELD_UNTIL(ev == PROCESS_EVENT_CONTINUE);
    coap_init_message(request, COAP_TYPE_CON, COAP_POST, 0);
    coap_set_header_uri_path(request, "/nac");
    coap_set_payload(request, (uint8_t *)coap_payload, strlen(coap_payload));
    COAP_BLOCKING_REQUEST(&server_ep, request, NULL);
  }
  PROCESS_END();
}