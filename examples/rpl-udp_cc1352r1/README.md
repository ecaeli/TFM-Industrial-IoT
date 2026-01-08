# RPL - UDP

Este repositorio documenta el uso y despliegue del ejemplo **rpl-udp** de Contiki-NG, adaptado y probado en hardware real con las placas **TI LaunchPad CC1352R1** y ** TI LaunchPad SensorTag**.

El objetivo principal es demostrar el funcionamiento de una red **RPL** autónoma con comunicación **UDP**, sin necesidad de un *border router*, por lo que toda la comunicación se realiza dentro de la red RPL local.

---

## Descripción del ejemplo

El ejemplo **rpl-udp** implementa una red RPL sencilla, en la que un nodo actúa como raíz del DAG (*DODAG root*) y, al mismo tiempo, como servidor UDP (`udp-server.c`). El resto de nodos funcionan como clientes UDP (`udp-client.c`).

Los clientes envían periódicamente mensajes UDP al servidor, incluyendo un contador como carga útil (*payload*). Al recibir una petición, el servidor responde devolviendo el mismo contador al nodo cliente que originó la solicitud.

Esta topología permite observar:

- La formación del DAG RPL.
- El enrutamiento multisalto, soportado de forma nativa por RPL cuando la topología o la calidad del enlace lo requieren.
- La comunicación UDP sobre IPv6 en redes IEEE 802.15.4.

## Compilación y carga en hardware real

Para compilar el ejemplo para la placa **LaunchPad CC1352R1**:

    make TARGET=simplelink BOARD=launchpad/cc1352r1 udp-server

Para los nodos cliente:

    make TARGET=simplelink BOARD=sensortag/cc1352r1 udp-client
    
Una vez compilado, los binarios generados se cargan en la placa correspondiente utilizando herramientas de TI como UniFlash o Code Composer Studio (CCS).

Se recomienda:

- Cargar udp-server en un nodo que actuará como raíz RPL.
- Cargar udp-client en uno o más nodos cliente.

## Descripción del funcionamiento

Al arrancar los nodos, la salida por consola muestra:

1. Inicialización del sistema operativo Contiki-NG.
2. Configuración de la interfaz IEEE 802.15.4.
3. Arranque de la pila IPv6 y del protocolo RPL.
4. Anuncio del nodo servidor como raíz del DAG.
5. Asociación automática de los nodos cliente al DAG RPL.
6. Envío periódico de mensajes UDP por parte de los clientes.
7. Respuesta del servidor confirmando la correcta comunicación extremo a extremo.
8. Este comportamiento puede verificarse observando la salida por consola mediante una herramienta de terminal serie como PuTTY.

## Ejemplo de salida por consola

La siguiente figura muestra un ejemplo de la salida por consola del nodo servidor, donde se observa la inicialización de la pila de red, la formación del DAG RPL y el intercambio de mensajes UDP con los nodos cliente. Además, de la interacción con la shell de contiki.
![Consola Putty ejemplo RPL/UDP](images/consolaputty_rpludpejemplo.png)
