#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* ================== Configuración de Radio Sub-1 GHz ================== */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0xabcd

#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL 0

/* Driver para Sub-1GHz en el CC1352R1 */
#undef NETSTACK_CONF_RADIO
#define NETSTACK_CONF_RADIO prop_mode_driver

/* ================== SEGURIDAD AES-128 (LLSEC) ================== */
#undef LLSEC802154_CONF_ENABLED
#define LLSEC802154_CONF_ENABLED          0

#undef FRAME802154_CONF_VERSION
#define FRAME802154_CONF_VERSION          FRAME802154_IEEE802154_2006

#undef NETSTACK_CONF_FRAMER
#define NETSTACK_CONF_FRAMER              framer_802154


/* ================== Configuración SLIP ================== */
#define UIP_CONF_ROUTER                 0
#define CMD_CONF_OUTPUT slip_write

#ifndef CMD_CONF_HANDLERS
#define CMD_CONF_HANDLERS slip_radio_cmd_handler
#endif

/* Driver de red específico para Slip-Radio */

#define NETSTACK_CONF_NETWORK slipnet_driver

/* Mantener la radio siempre encendida para no perder paquetes del nodo */
#undef NETSTACK_CONF_RDC
#define NETSTACK_CONF_RDC                 nullrdc_driver

#endif /* PROJECT_CONF_H_ */