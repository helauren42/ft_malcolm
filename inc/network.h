#ifndef MALCOLM_NETWORK
#define MALCOLM_NETWORK

#include <arpa/inet.h>
#include <signal.h>
#include <stdbool.h>

typedef struct s_addresses {
  const char *source_ip_str;
  const char *source_mac_str;
  const char *target_ip_str;
  const char *target_mac_str;
  struct in_addr source_ip;
  struct in_addr target_ip;
  uint8_t source_mac[6];
  uint8_t target_mac[6];
} t_addresses;

typedef struct s_data {
  t_addresses addresses;
  volatile sig_atomic_t running;
} t_data;

extern t_data glob;

bool parseAddresses(t_addresses *addr);

#endif
