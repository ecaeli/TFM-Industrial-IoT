#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* ================== 802.15.4 (Radio) ================== */
/* Deben coincidir exactamente con el Border Router y el Client */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0x81a5

#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL 0

#undef NETSTACK_CONF_RADIO
#define NETSTACK_CONF_RADIO prop_mode_driver

/* ================== RPL (Enrutamiento) ================== */
/* Obligatorio 0 para funcionar con el BR "native" de la Raspberry */
#undef RPL_CONF_WITH_STORING
#define RPL_CONF_WITH_STORING 0

/* ================== MAC / RDC ================== */
#undef NETSTACK_CONF_MAC
#define NETSTACK_CONF_MAC csma_driver

/* Mantenemos nullrdc para que la radio esté siempre encendida y escuche */
#undef NETSTACK_CONF_RDC
#define NETSTACK_CONF_RDC nullrdc_driver 

/* ================== Network / CoAP ================== */
/* Bajamos el buffer a 256. 1280 es mucho para la RAM del LPSTK y 
   podría estar bloqueando el procesamiento de paquetes UDP */
#undef UIP_CONF_BUFFER_SIZE
#define UIP_CONF_BUFFER_SIZE 256

/*  */
#define UIP_CONF_UDP_CHECKSUMS 1

#define COAP_OBSERVE_CLIENT 0

/* ================== Hardware ================== */
#define PLATFORM_HAS_LEDS 1
/* Prueba ahora con 1, si falla al compilar o al leer, vuelve a 0 */
#define PLATFORM_HAS_TEMPERATURE 1 

/* ================== Seguridad ================== */

/* 1. Activar el modo de seguridad de RPL */
#undef RPL_CONF_WITH_SECURITY
#define RPL_CONF_WITH_SECURITY 1

/* 2. Definir la clave de red (16 bytes para AES-128) */
#undef RPL_CONF_SECURITY_KEY
#define RPL_CONF_SECURITY_KEY { 0x01, 0x02, 0x03, 0x04, \
                                0x05, 0x06, 0x07, 0x08, \
                                0x09, 0x0a, 0x0b, 0x0c, \
                                0x0d, 0x0e, 0x0f, 0x10 }

/* 3. Definir el nivel de seguridad (AES-128 con CCM) */
#undef RPL_CONF_SECURITY_LEVEL
#define RPL_CONF_SECURITY_LEVEL 1

/* ================== LOGS ================== */
#define LOG_CONF_LEVEL_RPL    LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_TCPIP  LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_COAP   LOG_LEVEL_INFO
#define LOG_LEVEL_APP         LOG_LEVEL_INFO

#endif /* PROJECT_CONF_H_ */