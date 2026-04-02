#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* ================== Configuración de Radio Sub-1 GHz ================== */
/* PAN ID idéntico en toda la red */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0x81a5

/* Canal 0 es el estándar para Sub-1 GHz */
#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL 0

/* Forzar el driver de radio de baja frecuencia (Sub-1GHz) */
#undef NETSTACK_CONF_RADIO
#define NETSTACK_CONF_RADIO prop_mode_driver

/* ================== Configuración SLIP (Necesaria) ================== */
#define UIP_CONF_ROUTER                 0
#define CMD_CONF_OUTPUT slip_write

#ifndef CMD_CONF_HANDLERS
#define CMD_CONF_HANDLERS slip_radio_cmd_handler
#endif

/* Driver de red específico para actuar como antena USB */
#define NETSTACK_CONF_NETWORK slipnet_driver
#define NETSTACK_CONF_FRAMER no_framer

#endif /* PROJECT_CONF_H_ */
