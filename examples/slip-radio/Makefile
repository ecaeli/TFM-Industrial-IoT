CONTIKI_PROJECT=slip-radio
all: $(CONTIKI_PROJECT)

# slip-radio is only intended for platforms with SLIP support
PLATFORMS_EXCLUDE = native

PUTCHAR_FUN = slip_arch_writeb
MAKE_MAC = MAKE_MAC_TSCH
MAKE_WITH_SECURITY = 1
MODULES += os/services/shell

CONTIKI=../..
include $(CONTIKI)/Makefile.dir-variables
MODULES += $(CONTIKI_NG_SERVICES_DIR)/slip-cmd

# --- ESTA ES LA LÍNEA QUE FALTA PARA ARREGLAR EL ERROR ---
PROJECT_SOURCEFILES += slip-net.c

# Configuraciones de red para Slip-Radio
MAKE_NET = MAKE_NET_IPV6
MAKE_ROUTING = MAKE_ROUTING_NULLROUTING

include $(CONTIKI)/Makefile.include