#include "nac-security.h"
#include "net/ipv6/uip.h"
#include "net/ipv6/uip-icmp6.h"
#include "sys/log.h"
#include <string.h>

#define LOG_MODULE "NAC"
#define LOG_LEVEL LOG_LEVEL_INFO

#define RPL_OPTION_NAC_TOKEN 0x1E

static void
nac_send_alert(uint8_t reason)
{
  uip_ipaddr_t dest;
  uip_create_linklocal_allnodes_mcast(&dest);

  uint8_t buffer[9]; /* 8 mac + 1 reason */

  memcpy(buffer, linkaddr_node_addr.u8, 8);
  buffer[8] = reason;

  memcpy(uip_appdata, buffer, sizeof(buffer));

  uip_icmp6_send(&dest,
                 ICMP6_NAC_ALERT,
                 0,
                 sizeof(buffer));

  LOG_WARN("NAC: Alert enviada (reason=%u)\n", reason);
}


int my_security_validate_dio(rpl_dio_t *dio) {
  const uint8_t llave_maestra[8] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x00, 0x11};
  
  /* Usamos la macro oficial que el compilador nos sugirió */
  /* UIP_IP_PAYLOAD nos da el inicio de los datos ICMP después de la cabecera IP */
  uint8_t *buffer = (uint8_t *)UIP_IP_PAYLOAD(0); 
  
  /* Calculamos el tamaño del payload restando la cabecera IP */
  int payload_len = uip_len - UIP_IPH_LEN;

  if(payload_len <= 0) {
    return NAC_FAIL;
  }

  /* Buscamos el Type 0x1E y Length 0x08 */
  for(int i = 0; i < payload_len - 9; i++) {
    if(buffer[i] == RPL_OPTION_NAC_TOKEN) {
      /* Si encontramos el tipo, verificamos que el siguiente byte sea la longitud (8) */
      if(buffer[i+1] == 8) {
        LOG_INFO("NAC: Token encontrado en posicion %d. Verificando...\n", i);
        if(memcmp(&buffer[i+2], llave_maestra, 8) == 0) {
          LOG_INFO("NAC: Token VALIDADO [OK].\n");
          return 1;
        } else {
              /* TOKEN INCORRECTO -> ESTADO 4 */
          LOG_ERR("NAC: Token INVALIDO\n");
          nac_send_alert(NAC_REASON_TOKEN_FAIL);
          return NAC_BAD_TOKEN;
        }
      }
    }
  }

  LOG_ERR("NAC: DIO rechazado (Token no encontrado en el paquete).\n");
  return 0;
}