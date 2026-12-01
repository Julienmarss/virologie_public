#include "../../includes/commands.h"
#include "../../includes/protocol.h"

void cmd_rdp(sock_t fd, const char *args)
{
#ifdef _WIN32
    int ret = -1;

    if (!strcmp(args, "on")) {
        ret = system("reg add \"HKLM\\SYSTEM\\CurrentControlSet\\Control\\Terminal Server\" /v fDenyTSConnections /t REG_DWORD /d 0 /f >nul 2>&1");
        system("netsh advfirewall firewall set rule group=\"remote desktop\" new enable=Yes >nul 2>&1");
    } else if (!strcmp(args, "off")) {
        ret = system("reg add \"HKLM\\SYSTEM\\CurrentControlSet\\Control\\Terminal Server\" /v fDenyTSConnections /t REG_DWORD /d 1 /f >nul 2>&1");
        system("netsh advfirewall firewall set rule group=\"remote desktop\" new enable=No >nul 2>&1");
    } else {
        send_error(fd, "usage: rdp on|off");
        return;
    }

    if (ret == 0)
        send_fmt(fd, "RES|RDP turned %s\n", args);
    else
        send_error(fd, "Failed (admin rights needed?)");
#else
    (void)args;
    send_error(fd, "RDP only available on Windows");
#endif
}