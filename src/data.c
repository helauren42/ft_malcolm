#include "data.h"
#include "libft.h"
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>

bool wrongParameter(char *param_name) {
  fprintf(stderr, "Error (wrong parameter): %s\n", param_name);
  return false;
}

bool isValidIp(const char *str, struct in_addr *addr) {
  return inet_pton(AF_INET, str, addr) == 1;
}

int toHex(const char c) {
  int retract = 0;
  bool isDigit = false;
  if (ft_isdigit(c)) {
    retract = 48;
    isDigit = true;
  } else if (c >= 'a' && c <= 'f')
    retract = 'a';
  else if (c >= 'A' && c <= 'F')
    retract = 'A';
  else
    return -1;
  return c - retract + (isDigit ? 0 : 10);
}

bool isValidMac(const char *str, uint8_t mac[6]) {
  if (ft_strlen(str) != 17)
    return false;
  for (unsigned short i = 0; i < 17; i += 3) {
    const int high = toHex(str[i]);
    const int low = toHex(str[i + 1]);
    if (high < 0 || low < 0)
      return false;
    if (i < 15 && str[i + 2] != ':')
      return false;
    mac[i / 3] = (high * 16 + low);
  }
  return true;
}

bool parseAddresses(t_addresses *addr) {
  if (!isValidIp(addr->source_ip_str, &addr->source_ip))
    return wrongParameter("source_ip");
  if (!isValidIp(addr->target_ip_str, &addr->target_ip))
    return wrongParameter("target_ip");
  if (!isValidMac(addr->source_mac_str, addr->source_mac))
    return wrongParameter("source_mac");
  if (!isValidMac(addr->target_mac_str, addr->target_mac))
    return wrongParameter("target_mac");
  return true;
}
