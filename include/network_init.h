#ifndef NETWORK_INIT_H
#define NETWORK_INIT_H

#ifdef _WIN32

#include <WinSock2.h>
#include <Windows.h>
#include <ws2tcpip.h>

#elif __linux__

#include <arpa/inet.h>
#include <netdb.h>

#endif

int platform_init();
void platform_cleanup();

#endif
