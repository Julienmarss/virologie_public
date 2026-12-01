#include "../../includes/commands.h"
#include "../../includes/protocol.h"

void cmd_syscall(sock_t fd, const char *args)
{
#ifdef _WIN32
    if (!args || !*args) {
        send_error(fd, "usage: syscall <name>");
        send_result(fd, "Supported: getpid, gettick");
        return;
    }

    if (!strcmp(args, "getpid"))
        send_fmt(fd, "RES|pid: %lu\n", GetCurrentProcessId());
    else if (!strcmp(args, "gettick"))
        send_fmt(fd, "RES|tick: %lu\n", GetTickCount());
    else
        send_error(fd, "Unsupported syscall name");
#else
    (void)args;
    send_error(fd, "syscall only on Windows");
#endif
}