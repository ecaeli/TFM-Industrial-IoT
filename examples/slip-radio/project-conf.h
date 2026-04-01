#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* 1. Selección del Stack de Red: TSCH */
/* Esto sustituye a nullrdc y demas macros antiguas */
#undef NETSTACK_CONF_MAC
#define NETSTACK_CONF_MAC     tsch_mac_driver

#undef NETSTACK_CONF_LLSEC
#define NETSTACK_CONF_LLSEC   tsch_llsec_driver

/* 2. Configuración de Radio Sub-1 GHz para CC1352R1 */
/* Asegúrate de que el PAN ID y el Canal coincidan en TODOS los nodos */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0xABCD

/* En Sub-GHz de TI, el canal 0 suele ser la frecuencia base configurada en el prop_mode_driver */
#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL 0

/* 3. CONFIGURACIÓN CRÍTICA PARA EL SNIFFER */
/* Forzamos a TSCH a no saltar de canal para que Wireshark no pierda la señal */
#undef TSCH_CONF_DEFAULT_HOPPING_SEQUENCE
#define TSCH_CONF_DEFAULT_HOPPING_SEQUENCE (uint8_t[]){ 0 }

/* 4. Seguridad (LLSEC) */
/* Usamos las macros modernas de Contiki-NG */
#undef LLSEC802154_CONF_ENABLED
#define LLSEC802154_CONF_ENABLED          1

#undef CSMA_CONF_LLSEC_DEFAULT_KEY0
#define CSMA_CONF_LLSEC_DEFAULT_KEY0 { 0x00, 0x01, 0x02, 0x03, \
                                       0x04, 0x05, 0x06, 0x07, \
                                       0x08, 0x09, 0x0a, 0x0b, \
                                       0x0c, 0x0d, 0x0e, 0x0f }

/* 5. Configuración específica de SLIP-RADIO */
/* Estas líneas permiten que la placa se comunique con el script tunslip6 del PC */
#undef NETSTACK_CONF_NETWORK
#define NETSTACK_CONF_NETWORK slipnet_driver

#define SLIP_ARCH_CONF_USB          1
#define BOARD_CONF_DEBUGGER_DEVPK   1

#endif /* PROJECT_CONF_H_ */