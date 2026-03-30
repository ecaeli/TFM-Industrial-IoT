CONTIKI_PROJECT = coap-example-server
all: $(CONTIKI_PROJECT)

# Seguridad global
MAKE_WITH_SECURITY = 1

PLATFORMS_EXCLUDE = sky z1

MODULES_REL += ./resources
MODULES += os/net/app-layer/coap
MODULES += os/net/llsec
CONTIKI=../../..

# Include the CoAP implementation
include $(CONTIKI)/Makefile.dir-variables
MODULES += $(CONTIKI_NG_APP_LAYER_DIR)/coap

include $(CONTIKI)/Makefile.include