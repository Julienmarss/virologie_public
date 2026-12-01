#include "../includes/protocol.h"
#include <stdarg.h>

int recv_line(sock_t fd, char *buf, int size)
{
    int i = 0;
    char c;

    while (i < size - 1) {
        if (recv(fd, &c, 1, 0) <= 0)
            return -1;
        if (c == '\n')
            break;
        if (c != '\r')
            buf[i++] = c;
    }
    buf[i] = '\0';
    return i;
}

int send_str(sock_t fd, const char *str)
{
    return send(fd, str, (int)strlen(str), 0);
}

int send_fmt(sock_t fd, const char *fmt, ...)
{
    char buf[MAX_LINE];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    return send_str(fd, buf);
}

int send_result(sock_t fd, const char *msg)
{
    return send_fmt(fd, "RES|%s\n", msg);
}

int send_error(sock_t fd, const char *msg)
{
    return send_fmt(fd, "ERR|%s\n", msg);
}