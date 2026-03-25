#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* Configuración de consola*/
#define SHELL_CONF_WITH_SERIAL_INPUT 1 //Habilita que la Shell lea lo que escribes en el teclado 
#define UART0_CONF_BAUD_RATE 115200 //Velocidad estándar para PuTTY

/* Configuración de logs para ver qué pasa en la red */
#define LOG_CONF_LEVEL_IPV6          LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_RPL           LOG_LEVEL_INFO
#define LOG_CONF_LEVEL_TCPIP         LOG_LEVEL_INFO

/* Tamaño de buffer estándar para IPv6 */
#define UIP_CONF_BUFFER_SIZE         1280

/* --- Configuración Crítica de Radio y Canal --- */

#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0xabcd

/* Forzar el driver de 2.4 GHz (IEEE mode) */
#undef NETSTACK_CONF_RADIO
#define NETSTACK_CONF_RADIO ieee_mode_driver

/* --- Configuración RPL --- */
#undef RPL_CONF_WITH_STORING
#define RPL_CONF_WITH_STORING 1

#endif /* PROJECT_CONF_H_ */