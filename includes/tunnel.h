#ifndef TUNNEL_H
#define TUNNEL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #include <windows.h>
  typedef SOCKET sock_t;
  #define CLOSESOCK closesocket
  #define SOCK_ERR SOCKET_ERROR
#else
  #include <unistd.h>
  #include <arpa/inet.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  typedef int sock_t;
  #define INVALID_SOCKET (-1)
  #define CLOSESOCK close
  #define SOCK_ERR (-1)
#endif

void    net_init(void);
void    net_cleanup(void);
sock_t  make_server(int port);
sock_t  make_client(const char *ip, int port);
int     tunnel(int ac, char **av);

#endif