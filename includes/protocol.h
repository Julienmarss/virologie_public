#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "tunnel.h"

#define MAX_LINE 4096

int  recv_line(sock_t fd, char *buf, int size);
int  send_str(sock_t fd, const char *str);
int  send_fmt(sock_t fd, const char *fmt, ...);
int  send_result(sock_t fd, const char *msg);
int  send_error(sock_t fd, const char *msg);

#endif