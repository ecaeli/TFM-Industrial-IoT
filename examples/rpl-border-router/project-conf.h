#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID             0x81a5

/* ================== LLSEC IEEE 802.15.4 ================== */

#undef NETSTACK_CONF_LLSEC
#define NETSTACK_CONF_LLSEC nullsec_driver

#define LLSEC802154_CONF_ENABLED 0

/* ================== CoAP ================== */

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

/* 1. Desactivamos la verificación de Checksum UDP */
/* Muchos generadores de paquetes en Linux (como nc) no calculan el checksum 
   correctamente para paquetes inyectados en TUN, y Contiki los tira. */
#undef UIP_CONF_UDP_CHECKSUMS
#define UIP_CONF_UDP_CHECKSUMS                0

/* 2. Forzamos a que la pila UDP esté activa y acepte paquetes */
#undef UIP_CONF_UDP
#define UIP_CONF_UDP                          1

/* Aumentar el tamaño del buffer por si el paquete es más grande de lo esperado */
#undef UIP_CONF_BUFFER_SIZE
#define UIP_CONF_BUFFER_SIZE 1280

/* Asegurar que la raíz conozca la ruta hacia el host bbbb::1 */
#undef UIP_CONF_ROUTER
#define UIP_CONF_ROUTER                 1

/* Permitir que los paquetes hacia bbbb::1 se despachen directamente por el canal tun/slip */
#define BORDER_ROUTER_CONF_LOCAL_ROUTES 1

/* Verbosidad de los Logs */
#undef LOG_CONF_LEVEL_RPL
#define LOG_CONF_LEVEL_RPL                         LOG_LEVEL_DBG

///*Específicamente para ver errores de paquetes descartados */
//#undef LOG_CONF_LEVEL_6LOWPAN
//#define LOG_CONF_LEVEL_6LOWPAN                     LOG_LEVEL_DBG

/* Esto nos dirá si CoAP está rechazando el paquete por formato */
#undef LOG_CONF_LEVEL_COAP
#define LOG_CONF_LEVEL_COAP                        LOG_LEVEL_DBG

#endif /* PROJECT_CONF_H_ */