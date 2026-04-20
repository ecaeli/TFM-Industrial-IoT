#include "nac.h"
#include "sys/log.h"
#include "coap-engine.h"
#include "coap-blocking-api.h"
#include <string.h>
#include <stdio.h>

#define LOG_MODULE "NAC"
#define LOG_LEVEL LOG_LEVEL_INFO

#define MAX_WHITELIST 20
#define MAX_TRACKED   20
#define MAX_ATTEMPTS  3
#define SERVER_EP     "coap://[bbbb::1]"
#define MAX_QUEUE     10

/* --- Estructuras Internas --- */
typedef struct {
  uip_ipaddr_t ip;
  uint8_t mac[8];
  nac_state_t state;
  uint8_t attempts;
  uint8_t token_errors;
} nac_entry_t;

typedef struct {
  char payload[64];
} coap_msg_t;

/* --- Variables del Módulo --- */
static coap_msg_t queue[MAX_QUEUE];
static int q_head = 0, q_tail = 0;
static struct stimer cooldown;
static nac_entry_t tracked_nodes[MAX_TRACKED];
uint8_t whitelist_ram[MAX_WHITELIST][8];
int nodes_count = 0;

PROCESS(nac_coap_process, "NAC CoAP Notifier");

/* --- Gestión de Cola CoAP --- */
void enqueue_msg(const uint8_t *mac, int st) {
  int next = (q_tail + 1) % MAX_QUEUE;
  if(next == q_head) {
    LOG_WARN("NAC: Cola llena, descartando para %02x%02x\n", mac[6], mac[7]);
    return;
  }
  snprintf(queue[q_tail].payload, sizeof(queue[q_tail].payload),
           "{\"mac\":\"%02x%02x%02x%02x%02x%02x%02x%02x\",\"st\":%d}",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], mac[6], mac[7], st);
  LOG_INFO("ENQUEUE: %s\n", queue[q_tail].payload);
  q_tail = next;
  process_poll(&nac_coap_process);
}

/* --- Funciones de Whitelist --- */
bool mac_en_whitelist(const uint8_t *mac) {
  for(int i = 0; i < nodes_count; i++) {
    if(memcmp(whitelist_ram[i], mac, 8) == 0) return true;
  }
  return false;
}

void nac_cargar_whitelist(void) {
  FILE *f;
  char linea[25];
  LOG_INFO("NAC: Recargando whitelist...\n");
  f = fopen("/home/elizabeth/whitelist.txt", "r");
  if(f == NULL) {
    LOG_ERR("NAC: Error abriendo whitelist\n");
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
  LOG_INFO("NAC: Whitelist cargada con %d nodos\n", nodes_count);
}

/* --- Gestión de Entradas --- */
static nac_entry_t* get_entry(const uip_ipaddr_t *ip, const uint8_t *mac) {
  for(int i=0; i<MAX_TRACKED; i++) {
    if(tracked_nodes[i].state != NAC_EMPTY && memcmp(tracked_nodes[i].mac, mac, 8) == 0) {
      return &tracked_nodes[i];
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

/* --- Inicialización --- */
void nac_init(void) {
  memset(tracked_nodes, 0, sizeof(tracked_nodes));
  nac_cargar_whitelist();
}

/* --- Confirmación DAO (Operativo) --- */
void nac_confirm_connection(const linkaddr_t *lladdr) {
  if(lladdr == NULL) return;
  nac_entry_t *entry = get_entry(NULL, lladdr->u8);
  if(entry != NULL) {
    if(entry->state == NAC_EMPTY) memcpy(entry->mac, lladdr->u8, 8);
    if(mac_en_whitelist(lladdr->u8)) {
      if(entry->state != NAC_OPERATIVE) {
        entry->state = NAC_OPERATIVE;
        entry->token_errors = 0;
        LOG_INFO("NAC: Nodo %02x%02x OPERATIVO vía DAO (st:5)\n", lladdr->u8[6], lladdr->u8[7]);
        enqueue_msg(lladdr->u8, 5);
      }
    } else {
      LOG_WARN("NAC: Intento de DAO rechazado para %02x%02x\n", lladdr->u8[6], lladdr->u8[7]);
    }
  }
}

/* --- Core DIS (Control de Acceso) --- */
bool border_router_on_dis(const uip_ipaddr_t *src, const linkaddr_t *lladdr) {
  if(!stimer_expired(&cooldown)) return false;
  const uint8_t *mac = (lladdr != NULL) ? lladdr->u8 : NULL;
  if(mac == NULL) return false;
  nac_entry_t *entry = get_entry(src, mac);
  if(!entry) return false;

  if(entry->state == NAC_BANNED) return false;
  if(entry->state == NAC_OPERATIVE) return true; 

  if(entry->state == NAC_AUTHORIZED) {
    entry->token_errors++;
    LOG_WARN("NAC: Reintento DIS. Token(%u/%d)\n", entry->token_errors, MAX_ATTEMPTS);
    if(entry->token_errors >= MAX_ATTEMPTS) {
      entry->state = NAC_BANNED;
      enqueue_msg(mac, 4);
      return false;
    }
    return true; 
  }

  if(entry->state == NAC_EMPTY || entry->state == NAC_PENDING) {
    if(entry->state == NAC_EMPTY) {
        memcpy(entry->mac, mac, 8);
        entry->state = NAC_PENDING;
        LOG_INFO("NAC: Nuevo nodo (st:1)\n");
        enqueue_msg(mac, 1);
        stimer_set(&cooldown, 2);
    } else {
        if(mac_en_whitelist(mac)) {
            entry->state = NAC_AUTHORIZED;
            LOG_INFO("NAC: MAC OK (st:2)\n");
            enqueue_msg(mac, 2);
            stimer_set(&cooldown, 2);
            return true;
        } else {
            entry->attempts++;
            if(entry->attempts >= MAX_ATTEMPTS) {
                entry->state = NAC_BANNED;
                enqueue_msg(mac, 3);
            }
        }
    }
  }
  need_reload = true;
  process_poll(&contiki_ng_br);
  return false;
}

/* --- Handler y Proceso CoAP --- */
static void response_handler(coap_message_t *response) {
  if(response == NULL) LOG_WARN("NAC: CoAP timeout\n");
  else LOG_INFO("NAC: ACK OK\n");
}

PROCESS_THREAD(nac_coap_process, ev, data) {
  static coap_endpoint_t server_ep;
  static coap_message_t request[1];
  static struct etimer delay_timer;
  PROCESS_BEGIN();
  coap_endpoint_parse(SERVER_EP, strlen(SERVER_EP), &server_ep);
  while(1) {
    PROCESS_WAIT_EVENT_UNTIL(q_head != q_tail);
    while(q_head != q_tail) {
      coap_init_message(request, COAP_TYPE_NON, COAP_POST, 0);
      coap_set_header_uri_path(request, "seguridad");
      coap_set_payload(request, (uint8_t *)queue[q_head].payload, strlen(queue[q_head].payload));
      COAP_BLOCKING_REQUEST(&server_ep, request, response_handler);
      q_head = (q_head + 1) % MAX_QUEUE;
      etimer_set(&delay_timer, CLOCK_SECOND / 10);
      PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&delay_timer));
    }
  }
  PROCESS_END();
}