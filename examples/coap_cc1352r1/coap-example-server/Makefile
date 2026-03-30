CONTIKI_PROJECT = coap-example-server
all: $(CONTIKI_PROJECT)

# Seguridad global
MAKE_WITH_SECURITY = 1

# Módulos de la aplicación
MODULES_REL += ./resources
MODULES += os/net/app-layer/coap

# Modulos de seguridad
MODULES += os/net/llsec
MODULES += os/net/llsec/nonreplaying-6lo-web-driver

# Configuracion del sistema
CONTIKI=../../..
include $(CONTIKI)/Makefile.include