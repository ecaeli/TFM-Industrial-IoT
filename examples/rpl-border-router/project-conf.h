#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID             0x81a5

/* --- CONFIGURACIÓN DE ADMISIÓN (NAC) --- */
/* Definimos nuestra llave secreta de 32 bits */
#define NAC_AUTH_TOKEN                    0x34

/* Desactivamos el modo seguro nativo para evitar fragmentación y errores de MTU */
#undef RPL_CONF_WITH_SECURITY
#define RPL_CONF_WITH_SECURITY            0

#ifdef CONTIKI_TARGET_SKY
/* Save some RAM and ROM */
#define QUEUEBUF_CONF_NUM              4
#define UIP_CONF_BUFFER_SIZE         140
#define BORDER_ROUTER_CONF_WEBSERVER   0
#endif

#ifndef WEBSERVER_CONF_CFS_CONNS
#define WEBSERVER_CONF_CFS_CONNS 2
#endif

#ifndef BORDER_ROUTER_CONF_WEBSERVER
#define BORDER_ROUTER_CONF_WEBSERVER 1
#endif

#if BORDER_ROUTER_CONF_WEBSERVER
#define UIP_CONF_TCP 1
#endif

/* Verbosidad de los Logs */
#undef LOG_CONF_LEVEL_RPL
#define LOG_CONF_LEVEL_RPL                         LOG_LEVEL_DBG

/* Específicamente para ver errores de paquetes descartados */
#undef LOG_CONF_LEVEL_6LOWPAN
#define LOG_CONF_LEVEL_6LOWPAN                     LOG_LEVEL_DBG

#endif /* PROJECT_CONF_H_ */