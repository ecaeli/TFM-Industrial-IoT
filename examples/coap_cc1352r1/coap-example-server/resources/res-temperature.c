#include "contiki.h"

#if PLATFORM_HAS_TEMPERATURE

#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "coap-engine.h"
#include "arch/dev/sensor/hdc1000-sensor.h"
#include "dev/leds.h"

/* --- NUEVA VARIABLE PARA QoS --- */
static int sequence_counter = 0; 
/* ------------------------------- */

static void res_get_handler(coap_message_t *request, coap_message_t *response, uint8_t *buffer, uint16_t preferred_size, int32_t *offset);
static void res_periodic_handler(void);

#define MAX_AGE      60
#define INTERVAL_MIN 5
#define INTERVAL_MAX (MAX_AGE - 1)
#define CHANGE       1 

static int32_t interval_counter = INTERVAL_MIN;
static int temperature_old = INT_MIN;

PERIODIC_RESOURCE(res_temperature,
         "title=\"Temperature\";rt=\"Temperature\";obs",
         res_get_handler,
         NULL,
         NULL,
         NULL,
         1000,
         res_periodic_handler); 

static void
res_get_handler(coap_message_t *request, coap_message_t *response, uint8_t *buffer, uint16_t preferred_size, int32_t *offset)
{
  /* 1. Incrementar contador de secuencia en cada respuesta enviada */
  sequence_counter++;

  /* 2. Leer temperatura del sensor HDC1000 */
  int temperature = hdc_1000_sensor.value(0);

  /* 3. Forzar formato JSON para facilitar la lectura en Node-RED */
  coap_set_header_content_format(response, APPLICATION_JSON);

  /* 4. Construir el JSON con el contador de secuencia (seq) */
  /* Nota: Usamos comillas dobles (") para un JSON estándar compatible con Node-RED */
  snprintf((char *)buffer, COAP_MAX_CHUNK_SIZE, 
           "{\"id\":\"LPSTK-01\",\"seq\":%d,\"temp\":%d.%02d}", 
           sequence_counter, (temperature / 100), (temperature % 100));

  coap_set_payload(response, buffer, strlen((char *)buffer));
  coap_set_header_max_age(response, MAX_AGE);
  
  /* Log para depuración por consola serie del nodo */
  printf("Respuesta CoAP enviada. Seq: %d\n", sequence_counter);
}

static void
res_periodic_handler()
{
  int temperature = hdc_1000_sensor.value(0);
  ++interval_counter;

  if((abs(temperature - temperature_old) >= CHANGE && interval_counter >= INTERVAL_MIN) || 
     interval_counter >= INTERVAL_MAX) {
     interval_counter = 0;
     temperature_old = temperature;
    
    /* Esto disparará automáticamente res_get_handler y aumentará el seq */
    coap_notify_observers(&res_temperature);
  }
}
#endif /* PLATFORM_HAS_TEMPERATURE */