CONTIKI_PROJECT = udp-client udp-server
all: $(CONTIKI_PROJECT)

CONTIKI=/home/elizabeth/contiki-ng_TFM

# Activar mDNS en el binario
MODULES += os/services/mdns

# FORZADO ABSOLUTO
CFLAGS += -DIEEE802154_CONF_DEFAULT_CHANNEL=0
CFLAGS += -DNETSTACK_CONF_RADIO=prop_mode_driver
MAKE_NET_COMMON_IEEE802154 = 0

APPS += shell serial-shell
MODULES += os/services/shell 

include $(CONTIKI)/Makefile.include