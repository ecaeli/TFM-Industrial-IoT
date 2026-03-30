 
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
/* ACTIVAR SIEMPRE PARA TU TFM */
#define LLSEC802154_CONF_ENABLED          1
#define NETSTACK_CONF_LLSEC               nonreplaying_6lo_web_driver
#undef LLSEC802154_CONF_STRATEGY
#define LLSEC802154_CONF_STRATEGY llsec802154_std_strategy
#define LLSEC802154_CONF_SECURITY_LEVEL   7

/* Llave Maestra (Debe ser idéntica al nodo y al border router) */
#define SHARED_MASTER_KEY { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, \
                             0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F }

#define LLSEC802154_CONF_DEFAULT_KEY0     SHARED_MASTER_KEY

/* ================== Configuración SLIP ================== */
#define UIP_CONF_ROUTER                 0
#define CMD_CONF_OUTPUT slip_write

#ifndef CMD_CONF_HANDLERS
#define CMD_CONF_HANDLERS slip_radio_cmd_handler
#endif

#define NETSTACK_CONF_NETWORK slipnet_driver

/* USAR EL FRAMER 802.15.4 (Obligatorio para leer cabeceras de seguridad) */
#undef NETSTACK_CONF_FRAMER
#define NETSTACK_CONF_FRAMER framer_802154

#endif /* PROJECT_CONF_H_ */