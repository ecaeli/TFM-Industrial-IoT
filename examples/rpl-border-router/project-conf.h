#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID             0xabcd

#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL    0

#define LLSEC802154_CONF_ENABLED          1
#define NETSTACK_CONF_LLSEC                nonreplaying_6lo_web_driver
#define LLSEC802154_CONF_STRATEGY          llsec802154_std_strategy
#define LLSEC802154_CONF_SECURITY_LEVEL    3

#define SHARED_MASTER_KEY { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, \
                            0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F }

#define LLSEC802154_CONF_DEFAULT_KEY0      SHARED_MASTER_KEY

#ifndef BORDER_ROUTER_CONF_WEBSERVER
#define BORDER_ROUTER_CONF_WEBSERVER 1
#endif
#define UIP_CONF_TCP 1

#undef PACKETBUF_CONF_SIZE
#define PACKETBUF_CONF_SIZE               128

#undef RPL_CONF_WITH_STORING
#define RPL_CONF_WITH_STORING             0

#define LOG_CONF_LEVEL_RPL                LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_TCPIP              LOG_LEVEL_INFO

#endif /* PROJECT_CONF_H_ */

