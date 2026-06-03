#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void sieve(int left_fd)
{
    int prime;
    int num;

    if (read(left_fd, &prime, sizeof(int)) == 0)
    {
        close(left_fd);
        exit(0);
    }
    printf("prime %d\n", prime);

    int fd_p[2];
    pipe(fd_p);

    if (fork() == 0)
    {
        close(fd_p[1]);
        close(left_fd);
        sieve(fd_p[0]);
    }
    else
    {
        close(fd_p[0]);

        while (read(left_fd, &num, sizeof(int)) > 0)
        {
            if (num % prime != 0)
            {
                write(fd_p[1], &num, sizeof(int));
            }
        }
        close(left_fd);
        close(fd_p[1]);
        wait(0);
        exit(0);
    }
}

int main(int argc, char *argv[]) {
    int fd[2];
    pipe(fd);

    if (fork() == 0)
    {
        close(fd[1]);
        sieve(fd[0]);
    }
    else
    {
        close(fd[0]);
        for (int i = 2; i <= 35; ++i)
        {
            write(fd[1], &i, sizeof(int));
        }
        close(fd[1]);
        wait(0);
    }

    exit(0);
}