/*
 * Copyright (c) 2013, Institute for Pervasive Computing, ETH Zurich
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
 */
#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* ================== 802.15.4 ================== */
#undef IEEE802154_CONF_PANID
#define IEEE802154_CONF_PANID 0xabcd

#undef IEEE802154_CONF_DEFAULT_CHANNEL
#define IEEE802154_CONF_DEFAULT_CHANNEL 0

/* Esto cambia el driver de radio de Sub-1GHz*/
#undef NETSTACK_CONF_RADIO
#define NETSTACK_CONF_RADIO   prop_mode_driver

/* Desactivar configuraciones de Sub-1GHz que puedan entrar en conflicto */
#undef DOT_15_4G_CONF_FREQ_BAND_ID

/* ================== RPL ================== */
/* STORING MODE obligatorio */
#undef RPL_CONF_WITH_STORING
#define RPL_CONF_WITH_STORING 0

/* ================== MAC / RDC ================== */
#undef NETSTACK_CONF_MAC
#define NETSTACK_CONF_MAC     csma_driver  

#undef NETSTACK_CONF_RDC
#define NETSTACK_CONF_RDC     nullrdc_driver

/* ================== LOGS ================== */
#define LOG_LEVEL_APP LOG_LEVEL_INFO
#define SHELL_CONF_WITH_SERIAL_INPUT 1 //Habilita que la Shell lea lo que escribes en el teclado 

/* ================== CoAP ================== */
#define COAP_OBSERVE_CLIENT 1

#endif /* PROJECT_CONF_H_ */
