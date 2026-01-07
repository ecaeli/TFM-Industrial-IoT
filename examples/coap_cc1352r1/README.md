# COAP

Este proyecto implementa una red IoT basada en el protocolo CoAP (Constrained Application Protocol) utilizando el sistema operativo Contiki-NG. La implementación se basa en los ejemplos oficiales de la librería Erbium de Contiki-NG, adaptados para funcionar en hardware específico de Texas Instruments con soporte de sensores personalizado.

---
## Descripcion del ejemplo
El proyecto utiliza dos aplicaciones base de la librería Erbium:

- coap-example-server: Un servidor que expone recursos (sensores y actuadores) para ser consultados o manipulados de forma remota. En este proyecto, el servidor se aloja en el nodo con sensores físicos.
- coap-example-client: Un cliente que realiza peticiones automáticas cada 10 segundos al recurso /actuators/toggle y permite rotar entre diferentes recursos del servidor al presionar los botones físicos del dispositivo

## Compilación y carga en hardware real
Para el despliegue de la red se utilizaron dos microcontroladores de Texas Instruments con diferentes roles:

- LPSTK-CC1352R (Servidor): Se eligió como servidor debido a que integra sensores ambientales en placa.
- LAUNCHXL-CC1352R1 (Cliente): Se configuró como nodo cliente al no disponer de sensores integrados.
Una vez compilado, los binarios generados se cargan en la placa correspondiente utilizando herramientas de TI como UniFlash o Code Composer Studio (CCS).

## Descripción del funcionamiento
El funcionamiento principal se basa en la comunicación cliente-servidor sobre IPv6 y 6LoWPAN.
El mayor obstáculo técnico fue la falta del driver nativo para el sensor de temperatura en la definición de la placa LPSTK dentro de Contiki-NG. Para solucionarlo:
- Se creó una carpeta de driver específica en la librería del sistema.
- Se adaptó el código de un sensor existente en Contiki-NG, portando la lógica de lectura I2C compatible con el sensor de la placa LPSTK actual.
- Se integró el driver en el archivo de recursos del servidor para habilitar el endpoint (`sensors/temperature`).

Flasheo de dispositivos con UniFlash: Se cargan los archivos binarios compilados en los microcontroladores; el programa de servidor en el LPSTK-CC1352R y el programa de cliente en el LAUNCHXL-CC1352R1.

Inicialización de Contiki-NG: Al alimentar los nodos, se inicia el sistema operativo Contiki-NG v4.9, configurando el hardware base (UART, I2C y temporizadores).

Configuración del Stack de Red: Los nodos inicializan la capa física IEEE 802.15.4 en el canal 26, establecen su dirección IPv6 link-local y generan un PAN ID (0xabcd) para identificarse en la red inalámbrica.

Arranque del Motor CoAP (Servidor): En el nodo LPSTK, el motor CoAP se activa y registra los recursos disponibles, incluyendo el recurso de temperatura gestionado por el driver personalizado creado para el sensor HDC2080.

Formación de la red RPL: El nodo servidor actúa como raíz de la red (o se une a una), utilizando el protocolo RPL Lite para establecer las rutas de comunicación entre el cliente y el servidor.

Service Discovery (Descubrimiento): El nodo cliente envía una petición CoAP al recurso /.well-known/core del servidor para obtener la lista de sensores y actuadores disponibles (como /sensors/temperature y /actuators/toggle).

Peticiones Automáticas (Polling): El cliente comienza a enviar peticiones cada 10 segundos al recurso /actuators/toggle para interactuar con los LEDs del servidor.

Consulta del Sensor de Temperatura: Tras la pulsación de un botón en el cliente o por ciclo programado, el cliente solicita el estado de sensors/temperature.

Ejecución del Driver Personalizado: El servidor recibe la petición, utiliza el driver que creaste para comunicarse vía I2C con el sensor físico y obtiene el valor crudo de la temperatura.

Respuesta CoAP: El servidor envía un paquete de respuesta al cliente con el valor obtenido (ej. 12232), completando el ciclo de comunicación IoT.

## Ejemplo de salida por consola
