#include "utils.h"
#include "libft.h"

size_t arrLen(const void **arr) {
  size_t i = 0;
  if (!arr)
    return 0;
  while (arr[i] != NULL)
    i++;
  return i;
}

bool isNum(const char *str) {
  for (size_t i = 0; str[i]; i++) {
    if (!ft_isdigit(str[i]))
      return false;
  }
  return true;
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
