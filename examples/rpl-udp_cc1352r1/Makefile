CONTIKI_PROJECT = udp-client udp-server
all: $(CONTIKI_PROJECT)

# Ruta absoluta a tu Contiki-NG
CONTIKI=/home/elizabeth/contiki-ng_TFM

# Plataforma y placa
TARGET = simplelink
BOARD = launchpad/cc1352r1

# Añadir la shell y el backend serial
APPS += shell serial-shell

# MODIFICACIÓN CLAVE: Fuerza la inclusión del módulo en el enlazado
# Esto asegura que los archivos .c del serial-shell se compilen y enlacen.
MODULES += os/services/shell 

# Incluir el Makefile principal de Contiki
include $(CONTIKI)/Makefile.include