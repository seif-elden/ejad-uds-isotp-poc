#include "ejad_server.h"

#ifdef EJAD_SERVER_STANDALONE
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        (void)puts("usage: ejad_server <SocketCAN interface>");
        return 0;
    }
    if (argc != 2) {
        (void)fprintf(stderr, "usage: ejad_server <SocketCAN interface>\n");
        return 2;
    }
    return ejad_server_run(argv[1]) == 0 ? 0 : 1;
}
#else
typedef int ejad_host_runner_supplies_main_t;
#endif
