/*
 * Copyright (c) 2017, RISE SICS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the Institute nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE INSTITUTE AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE INSTITUTE OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * This file is part of the Contiki operating system.
 *
 */

#include "contiki.h"
#include "net/routing/rpl-lite/rpl.h"
#include "net/ipv6/simple-udp.h"
#include "sys/log.h"
#include <string.h>

/* Log configuration */
#define LOG_MODULE "RPL BR"
#define LOG_LEVEL LOG_LEVEL_INFO

/* --- MEMORIA DINÁMICA NAC --- */
#define MAX_NODES 20
static uint8_t whitelist_ram[MAX_NODES][8];
static int nodes_count = 0;

/* Estructuras de conexión UDP */
static struct simple_udp_connection nodered_conn;
static struct simple_udp_connection broadcast_conn;
/* --- FUNCIÓN DE PROPAGACIÓN HACIA LOS NODOS --- */
void broadcast_new_mac(const uint8_t *new_mac) {
  uip_ipaddr_t addr;
  // Dirección Multicast: enviar a todos los nodos de la red local
  uip_create_linklocal_allnodes_mcast(&addr);
  
  LOG_INFO("NAC: Propagando nueva MAC a la red por puerto 5678...\n");
  simple_udp_sendto(&broadcast_conn, new_mac, 8, &addr);
}

/* Función para verificar si la MAC está en la lista de RAM */
int check_mac_in_ram(const uint8_t *iid) {
    for(int i = 0; i < nodes_count; i++) {
        if(memcmp(whitelist_ram[i], iid, 8) == 0) return 1;
    }
    return 0;
}

/* --- RECEPCIÓN DESDE NODE-RED --- */
static void
receiver_from_nodered(struct simple_udp_connection *c,
         const uip_ipaddr_t *sender_addr,
         uint16_t sender_port,
         const uip_ipaddr_t *receiver_addr,
         uint16_t receiver_port,
         const uint8_t *data,
         uint16_t datalen)
{
  if(datalen == 8 && nodes_count < MAX_NODES) {
    memcpy(whitelist_ram[nodes_count], data, 8);
    nodes_count++;
    LOG_INFO("NAC: MAC recibida de Node-RED y guardada en RAM (Total: %d)\n", nodes_count);
    
    /* Disparamos la propagación automática a toda la red */
    broadcast_new_mac(data);
  } else {
    LOG_ERR("NAC: Error en tamaño de datos o lista llena\n");
  }
}


/* Declare and auto-start this file's process */
PROCESS(contiki_ng_br, "Contiki-NG Border Router");
AUTOSTART_PROCESSES(&contiki_ng_br);

/*---------------------------------------------------------------------------*/
PROCESS_THREAD(contiki_ng_br, ev, data)
{
  PROCESS_BEGIN();

  /* 1. Registrar puerto 6000 para escuchar a Node-RED */
  simple_udp_register(&nodered_conn, 6000, NULL, 6000, receiver_from_nodered);

  /* 2. Registrar puerto 5678 para enviar la propagación (Multicast) */
  simple_udp_register(&broadcast_conn, 5678, NULL, 5678, NULL);
  
#if BORDER_ROUTER_CONF_WEBSERVER
  PROCESS_NAME(webserver_nogui_process);
  process_start(&webserver_nogui_process, NULL);
#endif /* BORDER_ROUTER_CONF_WEBSERVER */

  LOG_INFO("Contiki-NG Border Router started\n");
  while(1) {
      PROCESS_YIELD(); // Se queda esperando actualizaciones de la Whitelist
    }
  PROCESS_END();
}
