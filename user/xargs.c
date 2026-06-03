#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

#define BUFLEN 1024

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(2, "usage: xargs cmd [args]\n");
        exit(1);
    }
    char *new_argv[MAXARG]; // 合成新的命令

    int i, pos = 0;
    for (i = 1; i < argc; i++)
    {
        new_argv[pos++] = argv[i];
    }
    char buf[BUFLEN];     // 用于读取标准输入
    int idx = 0;
    char ch;
    int rd;
    while ((rd = read(0, &ch, 1)) > 0)
    {
        if (ch == '\n')
        {
            buf[idx] = '\0';
            new_argv[pos] = buf;
            new_argv[pos + 1] = 0;

            int pid = fork();
            if (pid == 0)
            {
                exec(new_argv[0], new_argv);
                exit(1);
            }
            else
            {
                wait(0);
            }
            idx = 0;
        }
        else
        {
            buf[idx++] = ch;
        }
    }
    // 处理最后一行没有换行的数据
    if (idx > 0)
    {
        buf[idx] = '\0';
        new_argv[pos] = buf;
        new_argv[pos + 1] = 0;
        int pid = fork();
        if (pid == 0)
        {
            exec(new_argv[0], new_argv);
            exit(1);
        }
        else
        {
            wait(0);
        }
    }
    exit(0);
}