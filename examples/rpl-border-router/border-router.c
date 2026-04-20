#include "contiki.h"
#include "net/routing/rpl-lite/rpl.h"
#include "sys/log.h"
#include "nac.h"

#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

/* --- Variables de Control --- */
static struct etimer nbr_timer;
bool need_reload = false;

PROCESS(contiki_ng_br, "Contiki-NG Border Router NAC");
AUTOSTART_PROCESSES(&contiki_ng_br, &nac_coap_process);

PROCESS_THREAD(contiki_ng_br, ev, data)
{
  PROCESS_BEGIN();
  
  LOG_INFO("BR: Iniciando Border Router NAC Modular\n");
  
  /* Inicialización del NAC */
  nac_init();

  /* Servidor Web opcional */
#if BORDER_ROUTER_CONF_WEBSERVER
  PROCESS_NAME(webserver_nogui_process);
  process_start(&webserver_nogui_process, NULL);
#endif

  etimer_set(&nbr_timer, CLOCK_SECOND * 20);

  while(1) {
    PROCESS_YIELD();
    
    /* Si el sistema pide recarga del archivo de texto */
    if(need_reload || ev == PROCESS_EVENT_POLL) {
      nac_cargar_whitelist();
      need_reload = false;
    }
    
    if(ev == PROCESS_EVENT_TIMER && data == &nbr_timer) {
      etimer_reset(&nbr_timer);
    }
  }
  
  PROCESS_END();
}