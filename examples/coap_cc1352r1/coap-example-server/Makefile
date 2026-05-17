CONTIKI_PROJECT = coap-example-server
all: $(CONTIKI_PROJECT)

PLATFORMS_EXCLUDE = sky z1

# Recursos locales de CoAP
MODULES_REL += ./resources
MODULES += os/net/security


# Variable oficial para compilar CoAP con soporte MbedTLS nativo
MAKE_WITH_DTLS ?= 1
MAKE_COAP_DTLS_KEYSTORE = MAKE_COAP_DTLS_KEYSTORE_LWM2M

CONTIKI=../../..

# Incluir la implementación de CoAP nativa
include $(CONTIKI)/Makefile.dir-variables
MODULES += $(CONTIKI_NG_APP_LAYER_DIR)/coap
MODULES += os/lib/heapmem
# Banderas para mitigar advertencias estrictas en compilaciones de desarrollo
CFLAGS += -Wno-error=unused-function
CFLAGS += -Wno-unused-function
CFLAGS += -Wno-error=unused-variable
CFLAGS += -Wno-error=unused-but-set-variable
CFLAGS += -Wno-unused-but-set-variable

MAKE_ROUTING = MAKE_ROUTING_RPL_LITE

include $(CONTIKI)/Makefile.include