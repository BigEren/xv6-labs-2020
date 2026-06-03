#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"


int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(2, "Usage: xargs [arg]\n");
        exit(1);
    }
    char buf[1024];     // 用于getline读取标准输入
    char *new_argv[MAXARG]; // 合成新的命令

    int i;
    for (i = 1; i < argc; i++)
    {
        new_argv[i - 1] = argv[i];
    }

    while (gets(buf, sizeof buf) != 0)
    {
        if (buf[0] == '\0')
            continue;

        new_argv[argc - 1] = buf;
        new_argv[argc] = 0;

        if (fork() == 0)
        {
            exec(new_argv[0], new_argv);
            fprintf(2, "exec failed\n");
            exit(1);
        }
        wait(0);
    }
    exit(0);
}