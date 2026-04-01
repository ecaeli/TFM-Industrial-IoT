#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* ================== 802.15.4 (Radio) ================== */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0x0000

#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL 0

#undef NETSTACK_CONF_RADIO
#define NETSTACK_CONF_RADIO prop_mode_driver


/* ================== SEGURIDAD CAPA DE ENLACE (AES-128 CCM*) ================== */
/* Activamos el blindaje de capa 2 según el paper de 6TiSCH */

// 1. Habilitar seguridad IEEE 802.15.4
#define LLSEC802154_CONF_ENABLED          0

// 2. Driver para evitar ataques de Replay (Reutilización de paquetes)
#undef NETSTACK_CONF_LLSEC
#define NETSTACK_CONF_LLSEC nonreplaying_set_llsec_driver

#undef NETSTACK_CONF_FRAMER
#define NETSTACK_CONF_FRAMER framer_802154

#undef FRAME802154_CONF_VERSION
#define FRAME802154_CONF_VERSION          FRAME802154_IEEE802154_2006

// 3. Estrategia de seguridad adaptativa
#define LLSEC802154_CONF_STRATEGY         nonreplaying_strategy

// 4. Solo Autenticación MIC-32 
#define LLSEC802154_CONF_SECURITY_LEVEL   3

// 5. Llave Maestra (Semilla inicial del QR para las pruebas)
#define SHARED_MASTER_KEY { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, \
                             0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F }

#define LLSEC802154_CONF_DEFAULT_KEY0     SHARED_MASTER_KEY
#define NONCORESEC_CONF_KEY               SHARED_MASTER_KEY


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
/* Ajustar el buffer a 512 RAM del LPSTK  */
#undef UIP_CONF_BUFFER_SIZE
#define UIP_CONF_BUFFER_SIZE 160

/*  */
#define UIP_CONF_UDP_CHECKSUMS 1

#define COAP_OBSERVE_CLIENT 0

/* ================== Hardware ================== */
#define PLATFORM_HAS_LEDS 1
/* Prueba ahora con 1, si falla al compilar o al leer, vuelve a 0 */
#define PLATFORM_HAS_TEMPERATURE 1 

/* ================== LOGS ================== */

#define LOG_CONF_LEVEL_RPL                         LOG_LEVEL_WARN
#define LOG_CONF_LEVEL_TCPIP                       LOG_LEVEL_WARN
#define LOG_CONF_LEVEL_IPV6                        LOG_LEVEL_WARN
#define LOG_CONF_LEVEL_6LOWPAN                     LOG_LEVEL_WARN
#define LOG_CONF_LEVEL_MAC                         LOG_LEVEL_INFO

#ifndef CONTIKI_TARGET_SIMPLELINK
#define LOG_CONF_LEVEL_FRAMER                      LOG_LEVEL_WARN

#endif /* PROJECT_CONF_H_ */
