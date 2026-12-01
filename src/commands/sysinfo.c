#define _POSIX_C_SOURCE 200809L

#include "../../includes/commands.h"
#include "../../includes/protocol.h"

void cmd_sysinfo(sock_t fd)
{
#ifdef _WIN32
    char computer[256] = {0};
    char user[256] = {0};
    DWORD size;

    size = sizeof(computer);
    GetComputerNameA(computer, &size);

    size = sizeof(user);
    GetUserNameA(user, &size);

    send_fmt(fd, "RES|Computer : %s\n", computer);
    send_fmt(fd, "RES|User     : %s\n", user);
    send_fmt(fd, "RES|Arch     : %s\n", sizeof(void*) == 8 ? "x64" : "x86");
#else
    FILE *fp = popen("uname -a && whoami && hostname", "r");
    char buf[512];

    if (!fp) {
        send_error(fd, "Failed");
        return;
    }
    while (fgets(buf, sizeof(buf), fp)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
        send_result(fd, buf);
    }
    pclose(fp);
#endif
}