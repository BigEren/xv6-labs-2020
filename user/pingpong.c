#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    int parent_pipe[2];
    int child_pipe[2];

    pipe(parent_pipe);
    pipe(child_pipe);

    if (fork() == 0)
    {
        char buf = 'o';
        int pid = getpid();
        read(parent_pipe[0], &buf, 1);
        printf("%d: received ping\n", pid);
        write(child_pipe[1], &buf, 1);
        exit(0);
    } else{
        char buf = 'i';
        int pid = getpid();
        write(parent_pipe[1], &buf, 1);
        read(child_pipe[0], &buf, 1);
        printf("%d: received pong\n", pid);
        wait(0);
        exit(0);
    }
}
