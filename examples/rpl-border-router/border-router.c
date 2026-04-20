#include "contiki.h"
#include "net/routing/rpl-lite/rpl.h"
#include "sys/log.h"
#include "nac.h" 

#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

static struct etimer nbr_timer;

PROCESS(contiki_ng_br, "Contiki-NG Border Router NAC");
AUTOSTART_PROCESSES(&contiki_ng_br, &nac_coap_process);

PROCESS_THREAD(contiki_ng_br, ev, data)
{
  PROCESS_BEGIN();
  
  LOG_INFO("BR: Iniciando Border Router NAC\n");
  cargar_desde_txt();
  etimer_set(&nbr_timer, CLOCK_SECOND * 20);

#if BORDER_ROUTER_CONF_WEBSERVER
  PROCESS_NAME(webserver_nogui_process);
  process_start(&webserver_nogui_process, NULL);
#endif

  while(1) {
    PROCESS_YIELD();
    
    /* Solo recargamos en el evento del timer para no saturar CPU */
    if(ev == PROCESS_EVENT_TIMER && data == &nbr_timer) {
      if(need_reload) {
        cargar_desde_txt();
        need_reload = false;
      }
      etimer_reset(&nbr_timer);
    }

    /* Recarga manual si alguien hace un poll al proceso */
    if(ev == PROCESS_EVENT_POLL) {
        cargar_desde_txt();
    }
  }
  
  PROCESS_END();
}