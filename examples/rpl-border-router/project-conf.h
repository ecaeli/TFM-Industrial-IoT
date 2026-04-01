#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* IDENTIDAD DE RED */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID             0x0001

#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL    0

/* ================== SEGURIDAD ================== */
#undef LLSEC802154_CONF_ENABLED
#define LLSEC802154_CONF_ENABLED          1

#undef NETSTACK_CONF_LLSEC
#define NETSTACK_CONF_LLSEC               nonreplaying_set_llsec_driver

#undef NETSTACK_CONF_FRAMER
#define NETSTACK_CONF_FRAMER              framer_802154

#undef FRAME802154_CONF_VERSION
#define FRAME802154_CONF_VERSION           FRAME802154_IEEE802154_2006

#undef LLSEC802154_CONF_STRATEGY
#define LLSEC802154_CONF_STRATEGY         nonreplaying_strategy

#undef LLSEC802154_CONF_SECURITY_LEVEL
#define LLSEC802154_CONF_SECURITY_LEVEL   3

#define SHARED_MASTER_KEY { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, \
                            0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F }

#define LLSEC802154_CONF_DEFAULT_KEY0      SHARED_MASTER_KEY

#undef CSMA_CONF_ACK_WAIT_TIME
#define CSMA_CONF_ACK_WAIT_TIME (RTIMER_SECOND / 20)

/* ================== RED Y MEMORIA ================== */
#ifndef BORDER_ROUTER_CONF_WEBSERVER
#define BORDER_ROUTER_CONF_WEBSERVER 1
#endif
#define UIP_CONF_TCP 1

#undef PACKETBUF_CONF_SIZE
#define PACKETBUF_CONF_SIZE               128

#undef RPL_CONF_WITH_STORING
#define RPL_CONF_WITH_STORING             0

#undef SICLOWPAN_CONF_FRAG
#define SICLOWPAN_CONF_FRAG            1

/* ================== SUPER LOGS (DEBUG TOTAL) ================== */
/* Al poner DBG, verás también los INFO */
#define LOG_CONF_LEVEL_RPL                LOG_LEVEL_DBG
#define LOG_CONF_LEVEL_TCPIP              LOG_LEVEL_DBG
#define LOG_CONF_LEVEL_LLSEC              LOG_LEVEL_DBG
#define LOG_CONF_LEVEL_MAC                LOG_LEVEL_DBGa
#define LOG_CONF_LEVEL_FRAMER             LOG_LEVEL_DBG
#define LOG_CONF_LEVEL_6LOWPAN            LOG_LEVEL_DBG
#define LOG_CONF_LEVEL_SLIP               LOG_LEVEL_DBG 
#define LOG_CONF_LEVEL_MAIN               LOG_LEVEL_DBG

/* Ajustes de CSMA para evitar pérdida de ACKs */
#undef CSMA_CONF_SEND_SOFT_ACK
#define CSMA_CONF_SEND_SOFT_ACK           1


#endif /* PROJECT_CONF_H_ */

