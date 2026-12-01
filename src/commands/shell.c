#define _POSIX_C_SOURCE 200809L

#include "../../includes/commands.h"
#include "../../includes/protocol.h"

void cmd_shell(sock_t fd, const char *args)
{
    FILE *fp;
    char buf[512];

    if (!args || !*args) {
        send_error(fd, "usage: shell <command>");
        return;
    }

#ifdef _WIN32
    fp = _popen(args, "r");
#else
    fp = popen(args, "r");
#endif

    if (!fp) {
        send_error(fd, "Execution failed");
        return;
    }

    while (fgets(buf, sizeof(buf), fp)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
        send_result(fd, buf);
    }

#ifdef _WIN32
    _pclose(fp);
#else
    pclose(fp);
#endif
}