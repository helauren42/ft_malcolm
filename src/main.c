#include "network.h"
#include <stdio.h>
#include <stdlib.h>
#include <sysexits.h>
#include <unistd.h>

t_data glob;

int main(int ac, char **av) {
  (void)av;
  if (getuid() != 0) {
    fprintf(stderr, "Error (missing privileges): run with sudo");
    return EX_NOPERM;
  }
  if (ac != 5) {
    fprintf(
        stderr,
        "Error (missing arguments) expected: source_ip source_mac target_ip "
        "target_mac");
    return EX_USAGE;
  }
  t_addresses addresses = {av[1], av[2], av[3], av[4], {}, {}, {}, {}};
  if (!parseAddresses(&addresses))
    return EX_DATAERR;
  glob.addresses = addresses;
  glob.running = true;
  return EXIT_SUCCESS;
}
