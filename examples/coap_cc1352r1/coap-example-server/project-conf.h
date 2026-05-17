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
#define RPL_VALIDATE_DIO_FUNC my_security_validate_dio

/* ================== MAC / RDC ================== */
#undef NETSTACK_CONF_MAC
#define NETSTACK_CONF_MAC csma_driver

/* Mantenemos nullrdc para que la radio esté siempre encendida y escuche */
#undef NETSTACK_CONF_RDC
#define NETSTACK_CONF_RDC nullrdc_driver 


/* ================== NETWORK ================== */
#undef UIP_CONF_BUFFER_SIZE
#define UIP_CONF_BUFFER_SIZE 1600

#define UIP_CONF_UDP_CHECKSUMS 1


/* ================== COAP + DTLS ================== */
#define WITH_DTLS 1

#define CSPRNG_CONF_ENABLED 1

#define MEM_LIB_CONF_INCLUDE "os/lib/heapmem.h"
#define HEAPMEM_CONF_ARENA_SIZE 16384

#define COAP_DTLS_CONF_ENABLED 1
#define COAP_DTLS_CONF_WITH_SERVER 1
#define COAP_DTLS_CONF_WITH_PSK 1

#define COAP_DTLS_PSK_DEFAULT_IDENTITY "nodo_01"
#define COAP_DTLS_PSK_DEFAULT_KEY "12345678"


/* ================== HARDWARE ================== */
#define PLATFORM_HAS_LEDS 1
#define PLATFORM_HAS_TEMPERATURE 1

/* ================== LOGS ================== */
#define LOG_CONF_LEVEL_RPL    LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_TCPIP  LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_COAP   LOG_LEVEL_INFO
#define LOG_LEVEL_APP         LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_MAIN   LOG_LEVEL_INFO
#define LOG_CONF_MAX_LEVEL    LOG_LEVEL_INFO

#endif /* PROJECT_CONF_H_ */