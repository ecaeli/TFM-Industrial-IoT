CONTIKI_PROJECT = border-router
all: $(CONTIKI_PROJECT)
CONTIKI = ../..

# Exclusión de plataformas no compatibles
PLATFORMS_EXCLUDE = z1

# --- CONFIGURACIÓN DE RED Y SEGURIDAD ---
# Habilitación de seguridad IEEE 802.15.4
MAKE_WITH_SECURITY = 1

# Módulos de la capa de seguridad (LLSEC) 
# IMPORTANTE: Usamos el driver que requiere el webserver con seguridad
MODULES += os/net/llsec
MODULES += os/net/llsec/nonreplaying

# Inclusión de las variables de directorio
include $(CONTIKI)/Makefile.dir-variables

# Módulo de enrutamiento RPL
MODULES += $(CONTIKI_NG_SERVICES_DIR)/rpl-border-router

# Servidor web (Esto es lo que pedía TCP)
MODULES_REL += webserver

# Inclusión de la lógica principal
include $(CONTIKI)/Makefile.include