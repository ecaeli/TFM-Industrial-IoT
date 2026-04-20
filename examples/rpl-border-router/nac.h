#ifndef NAC_H
#define NAC_H

#include "contiki.h"
#include "net/linkaddr.h"
#include "net/ipv6/uip.h"
#include "sys/stimer.h"
#include <stdbool.h>

/* --- Estados del NAC --- */
typedef enum {
  NAC_EMPTY = 0,
  NAC_PENDING,
  NAC_AUTHORIZED,
  NAC_BANNED,
  NAC_OPERATIVE
} nac_state_t;

/* --- Variables que border-router.c necesita ver --- */
extern bool need_reload;
extern struct process contiki_ng_br;

/* --- Funciones que border-router.c llamará --- */
void cargar_desde_txt(void);
void nac_confirm_connection(const linkaddr_t *lladdr);
bool border_router_on_dis(const uip_ipaddr_t *src, const linkaddr_t *lladdr);

/* --- Proceso CoAP para el AUTOSTART --- */
PROCESS_NAME(nac_coap_process);

#endif /* NAC_H */