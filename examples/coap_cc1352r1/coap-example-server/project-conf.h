#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* ================== 802.15.4 (Radio) ================== */
/* Deben coincidir exactamente con el Border Router y el Client */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0xabcd

#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL 0

#undef NETSTACK_CONF_RADIO
#define NETSTACK_CONF_RADIO prop_mode_driver


/* ================== SEGURIDAD CAPA DE ENLACE (AES-128 CCM*) ================== */
/* Activamos el blindaje de capa 2 según el paper de 6TiSCH */

// 1. Habilitar seguridad IEEE 802.15.4
#define LLSEC802154_CONF_ENABLED          1

// 2. Driver para evitar ataques de Replay (Reutilización de paquetes)
#define NETSTACK_CONF_LLSEC               nonreplaying_6lo_web_driver

// 3. Estrategia de seguridad adaptativa
#define LLSEC802154_CONF_STRATEGY         llsec802154_std_strategy

// 4. Nivel 7: Cifrado (AES-128) + Autenticidad (MIC-8)
#define LLSEC802154_CONF_SECURITY_LEVEL   7

// 5. Llave Maestra (Semilla inicial del QR para las pruebas)
#define SHARED_MASTER_KEY { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, \
                             0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F }

#define LLSEC802154_CONF_DEFAULT_KEY0     SHARED_MASTER_KEY


/* ================== MAC / RDC ================== */
#undef NETSTACK_CONF_MAC
#define NETSTACK_CONF_MAC csma_driver

/* Mantenemos nullrdc para que la radio esté siempre encendida y escuche, y
la seguridad LLSEC gestione los paquetes */
#undef NETSTACK_CONF_RDC
#define NETSTACK_CONF_RDC nullrdc_driver 

/* ================== RPL (Enrutamiento) ================== */
#undef RPL_CONF_WITH_STORING
#define RPL_CONF_WITH_STORING 0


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

/* ================== LOGS ================== */
#define LOG_CONF_LEVEL_RPL    LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_TCPIP  LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_COAP   LOG_LEVEL_INFO
#define LOG_LEVEL_APP         LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_6LOWPAN LOG_LEVEL_INFO

#endif /* PROJECT_CONF_H_ */