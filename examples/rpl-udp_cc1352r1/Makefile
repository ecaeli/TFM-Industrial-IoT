CONTIKI_PROJECT = udp-client udp-server
all: $(CONTIKI_PROJECT)

# Ruta absoluta a tu Contiki-NG
CONTIKI=/home/elizabeth/contiki-ng_TFM

# Plataforma
TARGET = simplelink
#la placa se define manualmente desde la consola

# Añadir la shell y el backend serial
APPS += shell serial-shell

# MODIFICACIÓN CLAVE: Fuerza la inclusión del módulo en el enlazado
# Esto asegura que los archivos .c del serial-shell se compilen y enlacen.
MODULES += os/services/shell 

# Incluir el Makefile principal de Contiki
include $(CONTIKI)/Makefile.include