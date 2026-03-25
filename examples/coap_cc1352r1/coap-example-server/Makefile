CONTIKI_PROJECT = coap-example-server
all: $(CONTIKI_PROJECT)

# 1. ACTIVA LA SEGURIDAD GLOBAL (Añade esta línea)
MAKE_WITH_SECURITY = 1

PLATFORMS_EXCLUDE = sky z1
MODULES_REL += ./resources
CONTIKI=../../..

# Include the CoAP implementation
include $(CONTIKI)/Makefile.dir-variables
MODULES += $(CONTIKI_NG_APP_LAYER_DIR)/coap

include $(CONTIKI)/Makefile.include