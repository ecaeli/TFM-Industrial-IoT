/*
 * Copyright (c) 2010, Swedish Institute of Computer Science.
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
 */

 
#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* ================== Configuración de Radio Sub-1 GHz ================== */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0xabcd

#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL 0

/* Driver para Sub-1GHz en el CC1352R1 */
#undef NETSTACK_CONF_RADIO
#define NETSTACK_CONF_RADIO prop_mode_driver

/* ================== SEGURIDAD AES-128 (LLSEC) ================== */
/* ACTIVAR SIEMPRE PARA TU TFM */
#define LLSEC802154_CONF_ENABLED          1
#define NETSTACK_CONF_LLSEC               nonreplaying_6lo_web_driver
#define LLSEC802154_CONF_STRATEGY         adaptivesec_strategy
#define LLSEC802154_CONF_SECURITY_LEVEL   7

/* Llave Maestra (Debe ser idéntica al nodo y al border router) */
#define SHARED_MASTER_KEY { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, \
                             0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F }

#define LLSEC802154_CONF_DEFAULT_KEY0     SHARED_MASTER_KEY

/* ================== Configuración SLIP ================== */
#define UIP_CONF_ROUTER                 0
#define CMD_CONF_OUTPUT slip_write

#ifndef CMD_CONF_HANDLERS
#define CMD_CONF_HANDLERS slip_radio_cmd_handler
#endif

#define NETSTACK_CONF_NETWORK slipnet_driver

/* USAR EL FRAMER 802.15.4 (Obligatorio para leer cabeceras de seguridad) */
#undef NETSTACK_CONF_FRAMER
#define NETSTACK_CONF_FRAMER framer_802154

#endif /* PROJECT_CONF_H_ */