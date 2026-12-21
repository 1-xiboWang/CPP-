#ifndef HOMEWORK_SOCKET_PLATFORM_HPP
#define HOMEWORK_SOCKET_PLATFORM_HPP
#if defined(_WIN32) || defined(WIN32)
#include <winsock2.h>
using SocketHandle=SOCKET;
inline int closeSocket(SocketHandle s){ return closesocket(s); }
#elif defined(__linux__)
#include <sys/socket.h>
#include <unistd.h>
using SocketHandle=int;
inline int closeSocket(SocketHandle s){ return close(s); }
#else
#error Unsupported platform
#endif
#endif
