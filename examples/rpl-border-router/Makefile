CONTIKI_PROJECT = border-router
all: $(CONTIKI_PROJECT)

CONTIKI = ../..

# Módulos necesarios
MODULES += os/net/app-layer/coap
MODULES += os/net/ipv6/simple-udp
PROJECT_SOURCEFILES += nac.c
# Include RPL BR module
include $(CONTIKI)/Makefile.dir-variables
MODULES += $(CONTIKI_NG_SERVICES_DIR)/rpl-border-router

# Include webserver module
MODULES_REL += webserver
include $(CONTIKI)/Makefile.include