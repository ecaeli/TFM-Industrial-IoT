#include "nac.h"
#include "sys/log.h"
#include "net/linkaddr.h"
#include "net/ipv6/uip.h"
#include <string.h>
#include <stdio.h>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define LOG_MODULE "NAC"
#define LOG_LEVEL LOG_LEVEL_INFO

#define MAX_WHITELIST 20
#define MAX_TRACKED   20
#define MAX_ATTEMPTS  3

#define DIS_RATE_LIMIT_SEC 10
#define DIS_SILENCE_AFTER  5

/* --- CONFIGURACIÓN UDP --- */
#define UDP_PORT 5678

/*---------------------------------------------------------------------------*/
/* Estado interno */
/*---------------------------------------------------------------------------*/
typedef struct {
  uint8_t mac[8];
  nac_state_t state;
  uint8_t attempts;
  clock_time_t last_dis_time;
  nac_state_t last_state;
  uint8_t dis_spam_count;
  clock_time_t last_dis_seen;
  bool token_failed;
} nac_entry_t;

static nac_entry_t tracked_nodes[MAX_TRACKED];
static uint8_t whitelist_ram[MAX_WHITELIST][8];
static int nodes_count = 0;
bool need_reload = false;

/*---------------------------------------------------------------------------*/
/* JSON LOG */
/*---------------------------------------------------------------------------*/
void
log_nac_json(const uint8_t *mac, int st)
{
  char buf[64];

  int len = snprintf(buf, sizeof(buf),
    "{\"m\":\"%02x%02x%02x%02x%02x%02x%02x%02x\",\"s\":%d}",
    mac[0], mac[1], mac[2], mac[3],
    mac[4], mac[5], mac[6], mac[7],
    st);

  if(len <= 0 || len >= sizeof(buf)) {
    LOG_ERR("NAC: Error construyendo JSON UDP\n");
    return;
  }

  /* --- LOG DEBUG --- */
  LOG_INFO("NAC: Enviando estado %d para nodo %02x%02x por UDP: %s\n",
           st, mac[6], mac[7], buf);

  /* --- SOCKET UDP IPv6 --- */
  int sockfd = socket(AF_INET6, SOCK_DGRAM, 0);

  if(sockfd < 0) {
    LOG_ERR("NAC: Error creando socket UDP\n");
    return;
  }

  struct sockaddr_in6 dest_addr;

  memset(&dest_addr, 0, sizeof(dest_addr));

  dest_addr.sin6_family = AF_INET6;
  dest_addr.sin6_port = htons(UDP_PORT);

  /* localhost IPv6 ::1 */
  if(inet_pton(AF_INET6, "::1", &dest_addr.sin6_addr) != 1) {
    close(sockfd);
    return;
  }

  int sent = sendto(sockfd,
                    buf,
                    len,
                    0,
                    (struct sockaddr *)&dest_addr,
                    sizeof(dest_addr));

  if(sent < 0) {
    LOG_ERR("NAC: Error enviando UDP\n");
  } else {
    LOG_INFO("NAC: UDP enviado correctamente (%d bytes)\n", sent);
  }

  close(sockfd);
}
/*---------------------------------------------------------------------------*/
bool
mac_en_whitelist(const uint8_t *mac)
{
  for(int i = 0; i < nodes_count; i++) {
    if(memcmp(whitelist_ram[i], mac, 8) == 0) {
      return true;
    }
  }
  return false;
}

/*---------------------------------------------------------------------------*/
void
cargar_desde_txt(void)
{
  FILE *f = fopen("/home/elizabeth/whitelist.txt", "r");
  char line[32];

  if(!f) {
    LOG_ERR("NAC: error abriendo whitelist\n");
    return;
  }

  nodes_count = 0;

  while(fgets(line, sizeof(line), f) && nodes_count < MAX_WHITELIST) {

    unsigned int m[8];

    if(sscanf(line,
              "%2x%2x%2x%2x%2x%2x%2x%2x",
              &m[0], &m[1], &m[2], &m[3],
              &m[4], &m[5], &m[6], &m[7]) == 8) {

      for(int i = 0; i < 8; i++) {
        whitelist_ram[nodes_count][i] = (uint8_t)m[i];
      }
      nodes_count++;
    }
  }

  fclose(f);

  LOG_INFO("NAC: whitelist cargada (%d nodos)\n", nodes_count);
}

/*---------------------------------------------------------------------------*/
bool
nac_get_mac_from_ip(const uip_ipaddr_t *ip, uint8_t *mac)
{
  if(!ip || !mac) return false;

  memcpy(mac, ((const uint8_t *)ip) + 8, 8);
  mac[0] ^= 0x02;
  return true;
}

/*---------------------------------------------------------------------------*/
static nac_entry_t *
get_entry(const uint8_t *mac)
{
  for(int i = 0; i < MAX_TRACKED; i++) {
    if(tracked_nodes[i].state != NAC_EMPTY &&
       memcmp(tracked_nodes[i].mac, mac, 8) == 0) {
      return &tracked_nodes[i];
    }
  }

  for(int i = 0; i < MAX_TRACKED; i++) {
    if(tracked_nodes[i].state == NAC_EMPTY) {
      memset(&tracked_nodes[i], 0, sizeof(nac_entry_t));
      memcpy(tracked_nodes[i].mac, mac, 8);
      return &tracked_nodes[i];
    }
  }

  return NULL;
}

/*---------------------------------------------------------------------------*/
void
nac_confirm_connection(const linkaddr_t *lladdr)
{
  nac_entry_t *e = get_entry(lladdr->u8);

  if(!e) return;

  if(mac_en_whitelist(lladdr->u8)) {
    e->state = NAC_OPERATIVE;

    LOG_INFO("NAC: nodo operativo vía DAO %02x%02x\n",
             lladdr->u8[6], lladdr->u8[7]);

    log_nac_json(lladdr->u8, 5);
  }
}

/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
bool
nac_validate_dis_input(const uip_ipaddr_t *src)
{
  uint8_t mac[8];
  nac_entry_t *e;

  if(!src) return false;

  if(!nac_get_mac_from_ip(src, mac)) return false;

  e = get_entry(mac);
  if(!e) return false;

  /* --- BLOQUEO CRÍTICO: Persistencia de Alerta --- */
  if(e->token_failed) {
      /* Si el nodo ya falló el token, no dejamos que pase a ningún otro estado */
      if(e->last_state != 4) {
        e->state = 4;
        e->last_state = 4;
        log_nac_json(mac, 4);
      LOG_ERR("NAC: Nodo %02x%02x bloqueado por token inválido.\n", mac[6], mac[7]);
    }
    return false; 
  }

  clock_time_t now = clock_time();

  if(e->last_dis_seen &&
     (now - e->last_dis_seen) < CLOCK_SECOND * DIS_RATE_LIMIT_SEC) {

    e->dis_spam_count++;

    if(e->dis_spam_count > DIS_SILENCE_AFTER) {
      return false; 
    }

    return false;
  }

  e->last_dis_seen = now;
  e->dis_spam_count = 0;

  if(e->state == NAC_BANNED) return false;
  if(e->state == NAC_OPERATIVE) return true;
  if(e->state == NAC_AUTHORIZED) {
    if(e->last_state != NAC_AUTHORIZED) {
      log_nac_json(mac, 2);
      e->last_state = NAC_AUTHORIZED;
    }
    return true;
  }

  if(e->state == NAC_EMPTY || e->state == NAC_PENDING) {
    if(e->state == NAC_EMPTY) {
      e->state = NAC_PENDING;
      if(e->last_state != NAC_PENDING) {
        log_nac_json(mac, 1);
        e->last_state = NAC_PENDING;
      }
    } else if(mac_en_whitelist(mac)) {
      e->state = NAC_AUTHORIZED;
      if(e->last_state != NAC_AUTHORIZED) {
        log_nac_json(mac, 2);
        e->last_state = NAC_AUTHORIZED;
      }
      return true;
    } else {
      if(++e->attempts >= MAX_ATTEMPTS) {
        e->state = NAC_BANNED;
        log_nac_json(mac, 3);
      }
    }
  }

  need_reload = true;
  return false;
}

/*---------------------------------------------------------------------------*/
bool
nac_validate_dao_input(const uip_ipaddr_t *prefix)
{
  uint8_t mac[8];

  if(!nac_get_mac_from_ip(prefix, mac)) return false;

  nac_entry_t *e = get_entry(mac);
  if(!e) return false;

  if(e->state == NAC_BANNED) return false;

  if(!mac_en_whitelist(mac)) {
    e->state = NAC_BANNED;
    log_nac_json(mac, 3);
    return false;
  }

  if(e->state != NAC_OPERATIVE) {
    e->state = NAC_OPERATIVE;
    e->last_state = NAC_OPERATIVE;
    log_nac_json(mac, 5);
  }

  need_reload = true;
  return true;
}

void nac_handle_security_alert(const uint8_t *mac) {
  if(!mac_en_whitelist(mac)) return;

  nac_entry_t *e = get_entry(mac);
  
  if(e != NULL) {
    /* Si el estado cambia a fallido, notificamos una sola vez */
    if(!e->token_failed) {
      e->token_failed = true;
      e->state = 4;
      e->last_state = 4; // Marcamos que el último estado enviado fue el 4
      log_nac_json(mac, 4);
      printf("NAC: Alerta token inválido. Nodo no se procesa. \n");
    }
  }
}