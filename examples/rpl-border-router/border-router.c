#include "contiki.h"
#include "net/routing/routing.h"
#include "net/netstack.h"
#include "sys/log.h"
#include "sys/etimer.h"
#include "nac.h"

#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

/* Timer para la gestión de la Whitelist */
static struct etimer nbr_timer;

PROCESS(contiki_ng_br, "Contiki-NG Border Router NAC");

/* * Modificado (Solución Bug 1 y 4): 
 * Eliminamos nac_coap_process del AUTOSTART. 
 * Ya no enviamos CoAP a bbbb::1, eliminando el atasco de memoria
 * y los errores de enrutamiento SRH.
 */
AUTOSTART_PROCESSES(&contiki_ng_br);

PROCESS_THREAD(contiki_ng_br, ev, data)
{
  PROCESS_BEGIN();
  
  LOG_INFO("BR: Iniciando Border Router con Proteccion NAC activa\n");

#if BORDER_ROUTER_CONF_WEBSERVER
  PROCESS_NAME(webserver_nogui_process);
  process_start(&webserver_nogui_process, NULL);
#endif
  
  /* Cargamos la whitelist inicial desde el archivo de texto */
  cargar_desde_txt(); 
  
  /* * Modificado (Solución Bug 2): 
   * El timer del proceso principal SOLO gestiona la recarga de archivos, 
   * no bloquea la recepción de mensajes DIS en nac.c.
   */
  etimer_set(&nbr_timer, CLOCK_SECOND * 15);


  while(1) {
    PROCESS_YIELD();
    
    /* * Gestión de Recarga Segura:
     * El sistema solo accede al disco si el NAC ha marcado 'need_reload' 
     * y ha pasado el tiempo del timer o se fuerza mediante un POLL.
     */
    if((ev == PROCESS_EVENT_TIMER && data == &nbr_timer) || ev == PROCESS_EVENT_POLL) {
      
      if(need_reload) {
        LOG_INFO("BR: Recargando base de datos de seguridad...\n");
        cargar_desde_txt();
        need_reload = false; 
      }
      
      if(ev == PROCESS_EVENT_TIMER) {
        etimer_reset(&nbr_timer);
      }
    }
  }
  
  PROCESS_END();
}