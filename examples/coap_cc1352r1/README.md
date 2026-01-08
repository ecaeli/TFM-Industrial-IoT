# COAP

Este proyecto implementa una red IoT basada en el protocolo CoAP (Constrained Application Protocol) utilizando el sistema operativo Contiki-NG. La implementación se basa en los ejemplos oficiales de la librería Erbium de Contiki-NG, adaptados para funcionar en hardware específico de Texas Instruments con soporte de sensores personalizado.

---
## Descripcion del ejemplo
El proyecto utiliza dos aplicaciones base de la librería Erbium:

- coap-example-server: Un servidor que expone recursos (sensores y actuadores) para ser consultados o manipulados de forma remota. En este proyecto, el servidor se aloja en el nodo con sensores físicos.
- coap-example-client: Un cliente que realiza peticiones automáticas cada 10 segundos al recurso /actuators/toggle y permite rotar entre diferentes recursos del servidor al presionar los botones físicos del dispositivo

## Compilación y carga en hardware real
Para el despliegue de la red se utilizaron dos microcontroladores de Texas Instruments con diferentes roles:

- LPSTK-CC1352R (Servidor): Se eligió como servidor debido a que integra sensores ambientales en placa. En este nodo se integró el driver personalizado para dar soporte al sensor de temperatura. Para compilar el firmware específico se utiliza:

      make TARGET=simplelink BOARD=sensortag/cc1352r1 coap-example-server
  
- LAUNCHXL-CC1352R1 (Cliente): Se configuró como nodo cliente al no disponer de sensores integrados. El comando de compilación es

      make TARGET=simplelink BOARD=launchpad/cc1352r1 coap-example-client
  

Una vez compilado, los binarios generados se cargan en la placa correspondiente utilizando herramientas de TI como UniFlash o Code Composer Studio (CCS).

## Descripción del funcionamiento
El funcionamiento principal se basa en la comunicación cliente-servidor sobre IPv6 y 6LoWPAN. 
Flujo de comunicación:
1. Inicialización de Contiki-NG: Al alimentar los nodos, se inicia el sistema operativo Contiki-NG v4.9, configurando el hardware base (UART, I2C y temporizadores).
2. Los nodos inicializan la capa física IEEE 802.15.4 en el canal 26, establecen su dirección IPv6 link-local y generan un PAN ID (0xacd) para identificarse en la red inalámbrica.
3. Arranque del Motor CoAP (Servidor): En el nodo LPSTK, el motor CoAP se activa y registra los recursos disponibles, incluyendo el recurso de temperatura gestionado por el driver personalizado creado para el sensor HDC2080.
4. Formación de la red RPL: El nodo servidor actúa como raíz de la red (o se une a una), utilizando el protocolo RPL Lite para establecer las rutas de comunicación entre el cliente y el servidor.
5. Service Discovery: El nodo cliente envía una petición CoAP al recurso /.well-known/core del servidor para obtener la lista de sensores y actuadores disponibles (como /sensors/temperature y /actuators/toggle).
6. Polling: El cliente comienza a enviar peticiones cada 10 segundos al recurso /actuators/toggle para interactuar con los LEDs del servidor.
7. Consulta del sensor de temperatura tras la pulsación de un botón botón de la placa launchxl.
8. El servidor recibe la petición, utiliza el driver que creaste para comunicarse vía I2C con el sensor físico y obtiene el valor crudo de la temperatura.
9. El servidor envía un paquete de respuesta al cliente con el valor obtenido (ej. 12232), completando el ciclo de comunicación IoT.

El mayor obstáculo técnico fue la falta del driver nativo para el sensor de temperatura en la definición de la placa LPSTK dentro de Contiki-NG. Para solucionarlo:
- Se creó una carpeta de driver específica en la librería del sistema.
- Se adaptó el código de un sensor existente en Contiki-NG, portando la lógica de lectura I2C compatible con el sensor de la placa LPSTK actual.
- Se integró el driver en el archivo de recursos del servidor para habilitar el endpoint (`sensors/temperature`).

## Ejemplo de salida por consola
Captura de consola UART: Proceso de arranque de contiki, reigstro de recursos en CoAP y respuesta exitosa del servidor con el valor crudo del sensor de temperatura tras consulta del nodo cliente usando el botón de la placa. 
![Consola Putty ejemplo CoAP](images/coap.png)
