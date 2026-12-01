#include "../../includes/commands.h"
#include "../../includes/protocol.h"

void cmd_download(sock_t fd, const char *args)
{
    FILE *f;
    char buf[1024];
    size_t n;
    long size;

    if (!args || !*args) {
        send_error(fd, "usage: download <file>");
        return;
    }

    f = fopen(args, "rb");
    if (!f) {
        send_error(fd, "Cannot open file");
        return;
    }

    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);

    send_fmt(fd, "RES|FILE %s %ld\n", args, size);

    while ((n = fread(buf, 1, sizeof(buf), f)) > 0)
        send(fd, buf, (int)n, 0);

    send_str(fd, "\nRES|ENDFILE\n");
    fclose(f);
}

void cmd_upload(sock_t fd, const char *args)
{
    FILE *f;
    char buf[1024];
    int n;

    if (!args || !*args) {
        send_error(fd, "usage: upload <file>");
        return;
    }

    f = fopen(args, "wb");
    if (!f) {
        send_error(fd, "Cannot create file");
        return;
    }

    send_result(fd, "Ready to receive (end with ENDFILE)");

    while ((n = recv(fd, buf, sizeof(buf), 0)) > 0) {
        if (n >= 7 && strstr(buf, "ENDFILE"))
            break;
        fwrite(buf, 1, n, f);
    }

    fclose(f);
    send_result(fd, "Upload finished");
}