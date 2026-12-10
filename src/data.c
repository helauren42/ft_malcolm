#include "data.h"
#include "libft.h"
#include <stdio.h>

bool wrongParameter(char *param_name) {
  printf("Error (wrong parameter): %s\n", param_name);
  return false;
}

bool isValidIp(const char *str) {
  struct in_addr addr;
  return inet_pton(AF_INET, str, &addr) == 1;
}

bool isHex(const char c) {
  if (ft_isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))
    return true;
  return false;
}

bool isValidMac(const char *str) {
  if (ft_strlen(str) != 17)
    return false;
  for (unsigned short i = 0; i < 17; i += 3) {
    if (!isHex(str[i]) || !isHex(str[i + 1]))
      return false;
    if (i < 15 && str[i + 2] != ':')
      return false;
  }
  return true;
}

bool validParamAdresses(t_addresses addr) {
  if (!isValidIp(addr.source_ip))
    return wrongParameter("source_ip");
  if (!isValidIp(addr.target_ip))
    return wrongParameter("target_ip");
  if (!isValidMac(addr.source_mac))
    return wrongParameter("source_mac");
  if (!isValidMac(addr.target_mac))
    return wrongParameter("target_mac");
  return true;
}
