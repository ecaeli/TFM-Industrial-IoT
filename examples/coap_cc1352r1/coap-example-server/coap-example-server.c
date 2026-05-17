#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "contiki.h"
#include "coap-engine.h"
#include "sys/log.h"
#include "coap-keystore-simple.h"

#define LOG_MODULE "App"
#define LOG_LEVEL LOG_LEVEL_APP

/* Button */
#if PLATFORM_SUPPORTS_BUTTON_HAL
#include "dev/button-hal.h"
#else
#include "dev/button-sensor.h"
#endif

/* Sensors */
#if PLATFORM_HAS_LIGHT
#include "dev/light-sensor.h"
#endif

#if PLATFORM_HAS_BATTERY
#include "dev/battery-sensor.h"
#endif

#if PLATFORM_HAS_TEMPERATURE
#include "arch/dev/sensor/hdc1000-sensor.h"
extern const struct sensors_sensor hdc_1000_sensor;
#define temperature_sensor hdc_1000_sensor
#endif

/* Funciones auxiliares de temperature */
extern void temperature_update_from_app(int temp, int hum);


/*
 * Resources to be activated need to be imported through the extern keyword.
 * The build system automatically compiles the resources in the corresponding sub-directory.
 */
extern coap_resource_t
  res_hello,
  res_mirror,
  res_chunks,
  res_separate,
  res_push,
  res_event,
  res_sub,
  res_b1_sep_b2;

#if PLATFORM_HAS_LEDS
extern coap_resource_t res_leds, res_toggle;
#endif

#if PLATFORM_HAS_LIGHT
extern coap_resource_t res_light;
#endif

#if PLATFORM_HAS_BATTERY
extern coap_resource_t res_battery;
#endif


#if PLATFORM_HAS_TEMPERATURE
extern coap_resource_t res_temperature;
#endif

PROCESS(er_example_server, "Erbium Example Server");
AUTOSTART_PROCESSES(&er_example_server);

PROCESS_THREAD(er_example_server, ev, data)
{
  /* 1. Declaración de variables (siempre antes del BEGIN) */
  //static struct etimer et;

  PROCESS_BEGIN();
  /* 1. IDENTIFICACIÓN ÚNICA (Para saber que es el LPSTK) */
  printf("\n******************************************\n");
  printf("   INICIANDO NODO LPSTK - TFM SEGURIDAD   \n");
  printf("   TX: DIO13 | Baud: 115200               \n");
  printf("******************************************\n");
  

  PROCESS_PAUSE();

  LOG_INFO("Starting Erbium Example Server\n");
  coap_engine_init();
  coap_keystore_simple_init();

  /* 2. ACTIVACIÓN DE RECURSOS (Se hace una sola vez) */
  coap_activate_resource(&res_hello, "test/hello");
  coap_activate_resource(&res_mirror, "debug/mirror");
  coap_activate_resource(&res_chunks, "test/chunks");
  coap_activate_resource(&res_separate, "test/separate");
  coap_activate_resource(&res_push, "test/push");
  coap_activate_resource(&res_sub, "test/sub");
  coap_activate_resource(&res_b1_sep_b2, "test/b1sepb2");

#if PLATFORM_HAS_BUTTON
  coap_activate_resource(&res_event, "sensors/button");
#endif

#if PLATFORM_HAS_LEDS
  coap_activate_resource(&res_toggle, "actuators/toggle");
#endif

#if PLATFORM_HAS_LIGHT
  coap_activate_resource(&res_light, "sensors/light");
  SENSORS_ACTIVATE(light_sensor);
#endif

#if PLATFORM_HAS_BATTERY
  coap_activate_resource(&res_battery, "sensors/battery");
  SENSORS_ACTIVATE(battery_sensor);
#endif

#if PLATFORM_HAS_TEMPERATURE
  coap_activate_resource(&res_temperature, "sensors/temperature");
  SENSORS_ACTIVATE(temperature_sensor);
#endif

  /* 3. INICIO DEL TEMPORIZADOR DE REFRESCADO (5 segundos) */
  //etimer_set(&et, CLOCK_SECOND * 5);

  /* 4. UN SOLO BUCLE PRINCIPAL */
  while(1) {
    PROCESS_WAIT_EVENT();

    //--- GESTIÓN DEL TEMPORIZADOR: Refresco del sensor 
    /*if(ev == PROCESS_EVENT_TIMER && data == &et) {
      #if PLATFORM_HAS_TEMPERATURE
      
        // Obligamos al hardware a realizar una conversión I2C
        SENSORS_ACTIVATE(temperature_sensor);
        static struct etimer wt;
        etimer_set(&wt, CLOCK_SECOND / 10); // 100ms de espera
        PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&wt));

        int temp = hdc_1000_sensor.value(HDC1000_SENSOR_TYPE_TEMP);
        int hum  = hdc_1000_sensor.value(HDC1000_SENSOR_TYPE_HUM);

        temperature_update_from_app(temp, hum);
        
        // Desactivamos para ahorrar batería
        SENSORS_DEACTIVATE(hdc_1000_sensor);
      #endif
      // Reinicia el temporizador para que vuelva a dispararse en 5 seg
      etimer_reset(&et);
    }*/
  }
  PROCESS_END();
}