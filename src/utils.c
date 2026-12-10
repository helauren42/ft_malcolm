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
