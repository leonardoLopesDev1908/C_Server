#include "network_init.h"

#ifdef _WIN32

int platform_init()
{
  WSADATA wsaData;
  return WSAStartup(MAKEWORD(2, 2), &wsaData);
}

void platform_cleanup() { WSACleanup(); }

#elif __linux__


int platform_init() { return 0; }
void platform_cleanup() {}

#endif

