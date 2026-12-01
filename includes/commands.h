#ifndef COMMANDS_H
#define COMMANDS_H

#include "tunnel.h"

void handle_command(sock_t fd, const char *line);

void cmd_shell(sock_t fd, const char *args);
void cmd_rdp(sock_t fd, const char *args);
void cmd_sysinfo(sock_t fd);
void cmd_pwd(sock_t fd);
void cmd_cd(sock_t fd, const char *args);
void cmd_ls(sock_t fd, const char *args);
void cmd_download(sock_t fd, const char *args);
void cmd_upload(sock_t fd, const char *args);
void cmd_syscall(sock_t fd, const char *args);
void cmd_help(sock_t fd);

#endif