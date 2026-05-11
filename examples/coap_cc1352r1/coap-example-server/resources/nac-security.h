#ifndef NAC_SECURITY_H_
#define NAC_SECURITY_H_

#include "net/routing/rpl-lite/rpl.h"

#define ICMP6_NAC_ALERT 150
#define NAC_REASON_TOKEN_FAIL 4

/* Estados de retorno internos (opcionales pero útiles) */
#define NAC_OK         1
#define NAC_FAIL       0
#define NAC_BAD_TOKEN  2

/**
 * Valida el token NAC dentro de un DIO.
 * @return 1 OK, 0 FAIL, 2 TOKEN INVALIDO
 */
int my_security_validate_dio(rpl_dio_t *dio);

#endif /* NAC_SECURITY_H_ */