#include "contiki.h"

#if PLATFORM_HAS_TEMPERATURE

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "coap-engine.h"
#include "coap-callback-api.h"
#include "arch/dev/sensor/hdc1000-sensor.h"
#include "sys/log.h"

#define LOG_MODULE "TEMP"
#define LOG_LEVEL LOG_LEVEL_APP

/* =========================
   UMBRAL 0.5°C = 50 centésimas
========================= */
#define TEMP_THRESHOLD 50

/* =========================
   ESTADO GLOBAL DEL RECURSO
========================= */
static int cached_temp = INT_MIN;
static int last_sent_temp = INT_MIN;
static uint32_t seq = 0;

/* =========================
   BORDER ROUTER
========================= */
static coap_endpoint_t server_ep;
static coap_callback_request_state_t request_state;

static void init_endpoint(void)
{
  const char *br_url = "coap://[bbbb::1]:5683"; 
  coap_endpoint_parse(br_url, strlen(br_url), &server_ep);
}

/* =========================
   ENVIAR COAP POST
========================= */
static void send_to_br(int temp)
{
  static coap_message_t request[1];
  static char payload[64];

  snprintf(payload, sizeof(payload),
           "{\"seq\":%lu,\"temp\":%d.%02d}",
           (unsigned long)seq,
           temp / 100,
           abs(temp % 100));

  coap_init_message(request, COAP_TYPE_NON, COAP_POST, 0);
  coap_set_header_uri_path(request, "temp");
  coap_set_payload(request, payload, strlen(payload));

  coap_send_request(&request_state,
                    &server_ep,
                    request,
                    NULL);
}

/* =========================
   FUNCIÓN LLAMADA DESDE APP
========================= */
void temperature_update_from_app(int temp)
{
  if(temp == -1) return; 

  if(server_ep.port == 0) init_endpoint();

  cached_temp = temp;

  /* primera lectura */
  if(last_sent_temp == INT_MIN) {
    last_sent_temp = temp;
    seq++;
    send_to_br(temp);
    return;
  }

  int diff = abs(temp - last_sent_temp);

  /* SOLO si cambia ≥ 0.5°C */
  if(diff >= TEMP_THRESHOLD) {
    LOG_INFO("Umbral superado (%d). Enviando POST...\n", diff);
    last_sent_temp = temp;
    seq++;
    send_to_br(temp);
  }
}

/* =========================
   GET COAP (Node-RED / debug)
========================= */
static void res_get_handler(coap_message_t *request,
                            coap_message_t *response,
                            uint8_t *buffer,
                            uint16_t preferred_size,
                            int32_t *offset)
{
  if(cached_temp == INT_MIN) {
    coap_set_status_code(response, SERVICE_UNAVAILABLE_5_03);
    return;
  }

  coap_set_header_content_format(response, TEXT_PLAIN);

  int len = snprintf((char *)buffer, preferred_size,
                     "%lu,%d.%02d",
                     (unsigned long)seq,
                     cached_temp / 100,
                     abs(cached_temp % 100));

  coap_set_payload(response, buffer, len);
}

/* =========================
   RECURSO COAP
========================= */
RESOURCE(res_temperature,
         "title=\"Temperature\";rt=\"temp\"",
         res_get_handler,
         NULL,
         NULL,
         NULL);

#endif