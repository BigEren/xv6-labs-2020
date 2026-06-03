#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

char* baseName(char* path)
{
    char *p;
    for (p = path; *p; p++)
    {
        if (*p == '/')
        {
            path = p + 1;
        }
    }
    return path;
}

// dir：要搜索的目录
// target：要找的文件名
void find(char* dir, char* target)
{
    int fd;             // 文件描述符 打开的目录id用于read查找
    struct stat st;     // 文件信息（文件/目录）
    struct dirent de;   // 目录项，目录信息
    char buf[512];      // 拼接后的路径
    char *p;            // 用于拼接

    if ((fd = open(dir, 0)) < 0)
    {
        fprintf(2, "find: can't open %s\n", dir);
        return;
    }

    while (read(fd, &de, sizeof(de)) == sizeof(de))
    {
        if (de.inum == 0)
            continue;
        if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
            continue;

        // 拼接路径
        strcpy(buf, dir);
        p = buf + strlen(buf);
        *p++ = '/';
        strcpy(p, de.name);

        if (stat(buf, &st) < 0)
        {
            fprintf(2, "find: stat failed %s\n", buf);
            continue;
        }

        // 如果是目录，递归找文件
        if (st.type == T_DIR)
        {
            find(buf, target);
        }
        else if (st.type == T_FILE)
        {
            if (strcmp(baseName(buf), target) == 0)
            {
                printf("%s\n", buf);
            }
        }
    }
    close(fd);
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(2, "Usage: find <dir目录> <target文件名>\n");
        exit(1);
    }
    find(argv[1], argv[2]);
    exit(0);
}