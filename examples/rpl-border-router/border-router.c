#include "contiki.h"
#include "net/routing/rpl-lite/rpl.h"
#include "net/ipv6/uip-ds6-nbr.h"
#include "net/linkaddr.h"
#include "sys/log.h"
#include <string.h>
#include <stdio.h>

/* CONFIGURAR LOGS */
#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

#define MAX_NODES 20
static uint8_t whitelist_ram[MAX_NODES][8];
static int nodes_count = 0;

/* VARIABLES PARA DETECTAR NUEVOS NODOS */
static uint8_t need_reload = 0;
static struct etimer reload_timer;
static struct etimer nbr_timer;

/* --- FUNCIÓN DE LECTURA WHITELIST --- */
void cargar_desde_txt() {
  FILE *f;
  char linea[20];
  
  LOG_INFO("NAC-PASO-1: Intentando abrir whitelist.\n");

  f = fopen("/home/elizabeth/whitelist.txt", "r");
  if(f == NULL) {
    LOG_ERR("NAC-ERROR: No se pudo abrir el archivo\n");
    return;
  }

  nodes_count = 0; 
  
  while(fgets(linea, sizeof(linea), f) != NULL && nodes_count < MAX_NODES) {
    unsigned int m[8];
    int res = sscanf(linea, "%2x%2x%2x%2x%2x%2x%2x%2x", 
              &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7]);
    
    if(res == 8) {
      for(int i=0; i<8; i++) {
        whitelist_ram[nodes_count][i] = (uint8_t)m[i];
      }
      nodes_count++;
      LOG_INFO("NAC-EXITO: MAC cargada: %s", linea);
    }
  }

  LOG_INFO("NAC-PASO-2: Total en RAM: %d\n", nodes_count);
  fclose(f);
}

/* BUSCAR MAC EN RAM */
int mac_en_whitelist(const uint8_t *mac) {
  for(int i = 0; i < nodes_count; i++) {
    if(memcmp(whitelist_ram[i], mac, 8) == 0) {
      return 1;
    }
  }
  return 0;
}

/* Declare and auto-start this file's process */
PROCESS(contiki_ng_br, "Contiki-NG Border Router");
AUTOSTART_PROCESSES(&contiki_ng_br);

PROCESS_THREAD(contiki_ng_br, ev, data)
{
  PROCESS_BEGIN();

  /* CARGA INICIAL */
  cargar_desde_txt();

  /* INICIAR TIMER DE DETECCIÓN DE VECINOS */
  etimer_set(&nbr_timer, CLOCK_SECOND * 5);

#if BORDER_ROUTER_CONF_WEBSERVER
  PROCESS_NAME(webserver_nogui_process);
  process_start(&webserver_nogui_process, NULL);
#endif /* BORDER_ROUTER_CONF_WEBSERVER */

  LOG_INFO("Contiki-NG Border Router started\n");

  while(1) {

    PROCESS_YIELD();

    /* DETECCIÓN PERIÓDICA DE NODOS RPL */
    if(ev == PROCESS_EVENT_TIMER && data == &nbr_timer) {

      uip_ds6_nbr_t *nbr = uip_ds6_nbr_head();

      while(nbr != NULL) {

        const uip_lladdr_t *lladdr = uip_ds6_nbr_get_ll(nbr);

        if(lladdr != NULL) {

          if(!mac_en_whitelist(lladdr->addr)) {

            LOG_WARN("NAC-ALERTA: Nodo desconocido detectado\n");

            /* 🔥 activar reload SOLO una vez */
            if(!need_reload) {
              need_reload = 1;
              etimer_set(&reload_timer, CLOCK_SECOND * 2);
            }
          } else {
            LOG_INFO("Nodo autorizado detectado\n");
          }
        }

        nbr = uip_ds6_nbr_next(nbr);
      }

      etimer_reset(&nbr_timer);
    }

    /* RELOAD CONTROLADO (DEBOUNCE) */
    if(ev == PROCESS_EVENT_TIMER && data == &reload_timer) {

      LOG_INFO("NAC-RELOAD: Recargando whitelist desde archivo...\n");

      cargar_desde_txt();

      need_reload = 0;

      LOG_INFO("NAC-RELOAD: Whitelist actualizada. Total nodos: %d\n", nodes_count);
    }
  }

  PROCESS_END();
}