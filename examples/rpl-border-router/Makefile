CONTIKI_PROJECT = border-router
all: $(CONTIKI_PROJECT)
CONTIKI = ../..

# Exclusión de plataformas no compatibles con este despliegue
PLATFORMS_EXCLUDE = z1

# Habilitación del soporte de seguridad IEEE 802.15.4 en la compilación
MAKE_WITH_SECURITY = 1

# Módulos de la capa de seguridad (LLSEC) para autenticación y cifrado
MODULES += os/net/llsec
MODULES += os/net/llsec/nonreplaying-6lo-web-driver

# Inclusión de las variables de directorio para localizar los servicios de red
include $(CONTIKI)/Makefile.dir-variables

# Módulo encargado de gestionar las funciones de enrutamiento del Border Router
MODULES += $(CONTIKI_NG_SERVICES_DIR)/rpl-border-router

# Activación del servidor web integrado para visualización de la tabla de rutas
MODULES_REL += webserver

# Inclusión de la lógica principal de compilación de Contiki-NG
include $(CONTIKI)/Makefile.include