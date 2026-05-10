#ifndef NAC_H
#define NAC_H

#include "contiki.h"
#include "net/linkaddr.h"
#include "net/ipv6/uip.h"
#include <stdbool.h>

/* --- Estados del NAC --- */
typedef enum {
  NAC_EMPTY = 0,
  NAC_PENDING,
  NAC_AUTHORIZED,
  NAC_BANNED,
  NAC_OPERATIVE
} nac_state_t;

/* --- Variables globales --- */
extern bool need_reload;

/* --- API NAC --- */
void cargar_desde_txt(void);

/* identidad del nodo */
bool nac_get_mac_from_ip(const uip_ipaddr_t *ip, uint8_t *mac);

/* control NAC */
bool border_router_on_dis(const uip_ipaddr_t *src);
bool nac_validate_dao(const uip_ipaddr_t *prefix);
void nac_confirm_connection(const linkaddr_t *lladdr);

#endif /* NAC_H */