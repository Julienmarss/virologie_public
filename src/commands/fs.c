#include "../../includes/commands.h"
#include "../../includes/protocol.h"
#include <errno.h>

#ifdef _WIN32
#include <direct.h>
#define CHDIR _chdir
#define GETCWD _getcwd
#else
#include <unistd.h>
#define CHDIR chdir
#define GETCWD getcwd
#endif

void cmd_pwd(sock_t fd)
{
    char cwd[512];

    if (GETCWD(cwd, sizeof(cwd)))
        send_result(fd, cwd);
    else
        send_error(fd, "Failed to get cwd");
}

void cmd_cd(sock_t fd, const char *args)
{
    if (!args || !*args) {
        send_error(fd, "usage: cd <path>");
        return;
    }

    if (CHDIR(args) == 0)
        cmd_pwd(fd);
    else
        send_error(fd, strerror(errno));
}

void cmd_ls(sock_t fd, const char *args)
{
    char cmd[512];

#ifdef _WIN32
    if (args && *args)
        snprintf(cmd, sizeof(cmd), "dir \"%s\"", args);
    else
        snprintf(cmd, sizeof(cmd), "dir");
#else
    if (args && *args)
        snprintf(cmd, sizeof(cmd), "ls -la \"%s\"", args);
    else
        snprintf(cmd, sizeof(cmd), "ls -la");
#endif

    cmd_shell(fd, cmd);
}