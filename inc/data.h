#ifndef MALCOLM_DATA

#include <arpa/inet.h>
#include <stdbool.h>

typedef struct s_adresses {
  char *source_ip;
  char *source_mac;
  char *target_ip;
  char *target_mac;
} t_addresses;

bool validParamAdresses(t_addresses addr);

#endif
