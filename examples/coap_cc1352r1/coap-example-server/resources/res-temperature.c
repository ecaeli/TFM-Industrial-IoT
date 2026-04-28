#include "contiki.h"

#if PLATFORM_HAS_TEMPERATURE

#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "coap-engine.h"
#include "arch/dev/sensor/hdc1000-sensor.h"
#include "dev/leds.h"
#include "sys/clock.h"  

/* --- Variables QoS --- */
static uint32_t sequence_counter = 0;
/* --------------------- */

static void res_get_handler(coap_message_t *request, coap_message_t *response,
                            uint8_t *buffer, uint16_t preferred_size,
                            int32_t *offset);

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

/* ------------------------------ */

static void
res_get_handler(coap_message_t *request, coap_message_t *response,
                uint8_t *buffer, uint16_t preferred_size,
                int32_t *offset)
{
  /* 1. Incremento seguro del contador */
  if(sequence_counter == UINT32_MAX) {
    sequence_counter = 0;
  } else {
    sequence_counter++;
  }

  /* 2. Leer temperatura */
  int temperature = hdc_1000_sensor.value(0);

  /* 3. Timestamp consistente */
  uint32_t ticks = clock_time();
  uint32_t timestamp_ms = (ticks * 1000) / CLOCK_SECOND;

  /* 4. Leer formato solicitado */
  unsigned int accept = TEXT_PLAIN;
  coap_get_header_accept(request, &accept);

  /* --- TEXTO PLANO (ULTRA LIGERO) --- */
  if(accept == TEXT_PLAIN || accept == 0) {

    coap_set_header_content_format(response, TEXT_PLAIN);

    /* Formato: seq,temp,timestamp */
    int len = snprintf((char *)buffer, preferred_size,
            "%lu,%d.%02d,%lu",
            (unsigned long)sequence_counter,
            (temperature / 100),
            (temperature % 100),
            (unsigned long)timestamp_ms);

    coap_set_payload(response, buffer, len);
  }

  /* --- JSON (CLIENTES GENÉRICOS) --- */
  else if(accept == APPLICATION_JSON) {

    coap_set_header_content_format(response, APPLICATION_JSON);

    int len = snprintf((char *)buffer, preferred_size,
             "{\"seq\":%lu,\"temp\":%d.%02d,\"ts\":%lu}",
             (unsigned long)sequence_counter,
             (temperature / 100),
             (temperature % 100),
             (unsigned long)timestamp_ms);

    coap_set_payload(response, buffer, len);
  }

  /* --- FORMATO NO SOPORTADO --- */
  else {
    coap_set_status_code(response, NOT_ACCEPTABLE_4_06);
    const char *msg = "Supported: text/plain, application/json";
    coap_set_payload(response, msg, strlen(msg));
  }

  coap_set_header_max_age(response, MAX_AGE);

  /* Debug opcional (desactivado)
  printf("CoAP -> Seq:%lu Temp:%d TS:%lu\n",
         (unsigned long)sequence_counter,
         temperature,
         (unsigned long)timestamp_ms);
  */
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