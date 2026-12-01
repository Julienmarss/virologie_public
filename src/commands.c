#include "../includes/commands.h"
#include "../includes/protocol.h"

void cmd_help(sock_t fd)
{
    send_result(fd, "Commands:");
    send_result(fd, "  shell <cmd>       Execute command");
    send_result(fd, "  rdp on|off        Enable/Disable RDP");
    send_result(fd, "  sysinfo           System info");
    send_result(fd, "  pwd               Print working directory");
    send_result(fd, "  cd <path>         Change directory");
    send_result(fd, "  ls [path]         List directory");
    send_result(fd, "  download <file>   Download file");
    send_result(fd, "  upload <file>     Upload file");
    send_result(fd, "  syscall <name>    Basic syscall test");
    send_result(fd, "  help              Show help");
    send_result(fd, "  exit              Close connection");
}

void handle_command(sock_t fd, const char *line)
{
    char cmd[64];
    const char *args = "";

    if (sscanf(line, "%63s", cmd) != 1)
        return;

    args = line + strlen(cmd);
    while (*args == ' ')
        args++;

    if (!strcmp(cmd, "shell"))
        cmd_shell(fd, args);
    else if (!strcmp(cmd, "rdp"))
        cmd_rdp(fd, args);
    else if (!strcmp(cmd, "sysinfo"))
        cmd_sysinfo(fd);
    else if (!strcmp(cmd, "pwd"))
        cmd_pwd(fd);
    else if (!strcmp(cmd, "cd"))
        cmd_cd(fd, args);
    else if (!strcmp(cmd, "ls") || !strcmp(cmd, "dir"))
        cmd_ls(fd, args);
    else if (!strcmp(cmd, "download"))
        cmd_download(fd, args);
    else if (!strcmp(cmd, "upload"))
        cmd_upload(fd, args);
    else if (!strcmp(cmd, "syscall"))
        cmd_syscall(fd, args);
    else if (!strcmp(cmd, "help"))
        cmd_help(fd);
    else if (!strcmp(cmd, "exit"))
        send_result(fd, "Bye");
    else
        send_error(fd, "Unknown command");
}