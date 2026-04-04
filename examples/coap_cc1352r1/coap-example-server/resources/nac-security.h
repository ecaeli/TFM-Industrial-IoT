#ifndef NAC_SECURITY_H_
#define NAC_SECURITY_H_

/* Incluimos rpl.h para que reconozca la estructura rpl_dio_t */
#include "net/routing/rpl-lite/rpl.h"

/**
 * @brief Valida el token de seguridad NAC dentro de un mensaje DIO.
 * @param dio Puntero a la estructura del DIO ya parseada por el sistema.
 * @return 1 si el token es correcto, 0 si es incorrecto o no existe.
 */
int my_security_validate_dio(rpl_dio_t *dio);

#endif /* NAC_SECURITY_H_ */