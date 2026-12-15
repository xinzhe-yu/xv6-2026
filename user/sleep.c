#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int 
main(int argc, char *argv[]) // sleep 10 
{
    if (argc == 1) {
        printf("usage: sleep 10\n");
    }
    int tick = atoi(argv[1]);
    pause(tick);

    return 0;
}