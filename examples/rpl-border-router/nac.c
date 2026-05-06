#include "nac.h"
#include "sys/log.h"
#include <string.h>
#include <stdio.h>

#define LOG_MODULE "NAC"
#define LOG_LEVEL LOG_LEVEL_INFO

#define MAX_WHITELIST 20
#define MAX_TRACKED   20
#define MAX_ATTEMPTS  3

// Modificado: Eliminamos SERVER_EP y la estructura de cola CoAP que causaba saturación

typedef struct {
  uip_ipaddr_t ip;
  uint8_t mac[8];
  nac_state_t state;
  uint8_t attempts;
  uint8_t token_errors;
  clock_time_t last_dis_time; // Modificado: Timer individual por nodo para evitar Bug 2
} nac_entry_t;

static nac_entry_t tracked_nodes[MAX_TRACKED];
uint8_t whitelist_ram[MAX_WHITELIST][8];
int nodes_count = 0;

bool need_reload = false;

// Modificado: Ya no necesitamos el proceso nac_coap_process, lo eliminamos para liberar RAM

/* --- Lógica de impresión JSON para Node-RED --- */
// Modificado: Nueva función ligera que imprime directamente al log del sistema
void log_nac_json(const uint8_t *mac, int st) {
  printf("NAC_JSON: {\"mac\":\"%02x%02x%02x%02x%02x%02x%02x%02x\",\"st\":%d}\n",
         mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], mac[6], mac[7], st);
  fflush(stdout); // Modificado: Forzamos la escritura inmediata para tiempo real en Node-RED
}

/* --- Tu lógica de WHITELIST (Sin cambios) --- */
bool mac_en_whitelist(const uint8_t *mac) {
  for(int i = 0; i < nodes_count; i++) {
    if(memcmp(whitelist_ram[i], mac, 8) == 0) return true;
  }
  return false;
}

/* --- Cargar desde TXT (Sin cambios relevantes) --- */
void cargar_desde_txt(void) {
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

/* --- Búsqueda de entrada --- */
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

/* --- Confirmación de conexión (DAO) --- */
void nac_confirm_connection(const linkaddr_t *lladdr) {
  nac_entry_t *entry = get_entry(NULL, lladdr->u8);
  if(entry != NULL) {
    if(entry->state == NAC_EMPTY) memcpy(entry->mac, lladdr->u8, 8);
    if(mac_en_whitelist(lladdr->u8)) {
      if(entry->state != NAC_OPERATIVE) {
        entry->state = NAC_OPERATIVE;
        entry->token_errors = 0;
        LOG_INFO("NAC: Nodo %02x%02x OPERATIVO vía DAO\n", lladdr->u8[6], lladdr->u8[7]);
        log_nac_json(lladdr->u8, 5); // Modificado: Uso de impresión JSON directa
      }
    }
  }
}

/* --- Añadir función para detectar intrusos en el DAO --- */

bool nac_validate_dao(const uip_ipaddr_t *prefix, linkaddr_t *mac) {
  if(mac == NULL || prefix == NULL) return false;

  // 1. CORRECCIÓN DE TRAZA: Invertir el bit Universal/Local (bit 7 del primer byte)
  // Esto recupera la MAC real 0012... a partir del formato IPv6 0212...
  mac->u8[0] ^= 0x02; 

  // 2. BUSCAR EL NODO
  if(mac_en_whitelist(mac->u8)) {
    LOG_INFO("TRAZA: DAO autorizado para %02x%02x%02x...\n", mac->u8[5], mac->u8[6], mac->u8[7]);
    
    // Si está en la lista, lo confirmamos como OPERATIVO (esto enviará el st:5)
    nac_confirm_connection(mac);
    return true;
  } else {
    // Si NO está en la lista, reportamos el baneo (st:3) para trazabilidad total
    LOG_WARN("TRAZA: DAO rechazado para ");
    LOG_WARN_6ADDR(prefix);
    LOG_WARN_(" (No esta en la lista)\n");
    
    log_nac_json(mac->u8, 3); // Enviamos "Baneo MAC" a Node-RED
    return false;
  }
}


/* --- Lógica CORE DIS (Resuelve Bug 1, 2, 3 y 4) --- */
bool border_router_on_dis(const uip_ipaddr_t *src, const linkaddr_t *lladdr) {
  const uint8_t *mac = (lladdr != NULL) ? lladdr->u8 : NULL;
  if(mac == NULL) return false;
  
  nac_entry_t *entry = get_entry(src, mac);
  if(!entry) return false;

  // Modificado: Flood control individual (Bug 2). Evita procesar DIS muy seguidos del mismo nodo.
  clock_time_t now = clock_time();
  if(entry->last_dis_time != 0 && (now - entry->last_dis_time) < (CLOCK_SECOND * 2)) {
    return false;
  }
  entry->last_dis_time = now;

  if(entry->state == NAC_BANNED) return false;
  if(entry->state == NAC_OPERATIVE) return true; 

  if(entry->state == NAC_AUTHORIZED) {
    // Modificado: Un DIS en estado AUTHORIZED ya no es penalizado tan severamente (Bug 3)
    // Dejamos pasar el DIS para que el nodo encuentre el camino, pero avisamos a Node-RED
    log_nac_json(mac, 2); 
    return true; 
  }

  if(entry->state == NAC_EMPTY || entry->state == NAC_PENDING) {
    if(entry->state == NAC_EMPTY) {
        memcpy(entry->mac, mac, 8);
        entry->state = NAC_PENDING;
        log_nac_json(mac, 1); // Modificado: Notificación instantánea de "Intento de unión"
    } else {
        if(mac_en_whitelist(mac)) {
            entry->state = NAC_AUTHORIZED;
            log_nac_json(mac, 2); // Modificado: Notificación de "Autorizado"
            return true;
        } else {
            entry->attempts++;
            if(entry->attempts >= MAX_ATTEMPTS) {
                entry->state = NAC_BANNED;
                log_nac_json(mac, 3); // Modificado: Notificación de "Baneo por Whitelist"
            }
        }
    }
  }
  
  need_reload = true; 
  return false;
}

// Modificado: Eliminamos por completo el response_handler y el nac_coap_process