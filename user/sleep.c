#include "user/user.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(2, "usage: %s <ticks>\n", argv[0]);
        exit(1);
    }
    int ticks = atoi(argv[1]);
    if (ticks <= 0) {
        fprintf(2, "ticks must be greater than 0\n");
        exit(1);
    }
    sleep(ticks);
    exit(0);
}
