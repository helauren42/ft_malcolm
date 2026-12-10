#include "data.h"
#include <stdio.h>
#include <stdlib.h>

int main(int ac, char **av) {
  (void)av;
  if (ac != 5) {
    printf("Error (missing arguments) expected: source_ip source_mac target_ip "
           "target_mac");
    return EXIT_FAILURE;
  }
  t_addresses addresses = {av[1], av[2], av[3], av[4], {}, {}, {}, {}};
  parseAddresses(&addresses);

  return EXIT_SUCCESS;
}
