#pragma once

#include <array>
#include <cassert>
#include <future>
#include <iostream>
#include <thread>
#include <type_traits>
#include <vector>

#ifdef NDEBUG
    #include <sstream>
#endif  // NDEBUG

using namespace std;

#ifdef _MSC_VER
    #pragma comment(lib, "Ws2_32.lib")
    #include <WinSock2.h>
    #include <WS2tcpip.h>
    #define UsingWinsock 1
    using ssize_t = SSIZE_T;
#else
    #include <netdb.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <unistd.h>
    #define UsingWinsock 0
#endif

class WinsockWrapper
{
public:
    WinsockWrapper()
    {
#if UsingWinsock
        WSADATA wsa_data;
        if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0)
        {
            exit(1);
        }
#ifndef NDEBUG
        cout << "Winsock started!" << endl;
#endif  // !NDEBUG
#endif  // UsingWinsock
    }
    ~WinsockWrapper()
    {
#if UsingWinsock
        WSACleanup();
#ifndef NDEBUG
        cout << "Winsock shutdown!" << endl;
#endif  // !NDEBUG
#endif  // UsingWinsock
    }
};

class Socket
{
private:
#if !UsingWinsock
    using SOCKET = int;
#endif  // !UsingWinsock

    addrinfo* server_info{ nullptr };
    SOCKET m_socket{ static_cast<SOCKET>(0xFFFFFFFF) };
    sockaddr_storage accepted_socket_storage{};
    socklen_t accepted_socket_size{ sizeof(accepted_socket_storage) };

    Socket(unsigned int new_socket, sockaddr_storage&& socket_storage) : m_socket{ new_socket }, accepted_socket_storage{ move(socket_storage) }
    {
    }
    void create_socket(string& web_address, string& port, addrinfo& hints);

public:
    Socket(string& port);
    Socket(string& web_address, string& port);
    Socket(string& web_address, string& port, addrinfo& hints);
    ~Socket();

    bool is_valid() const;                // Socket 是否用适当的描述符初始化
    int Connect();                        // 与远程计算机进行连接, C-S
    int Bind();                           // 接受传入的连接
    int Listen(int queue_size);           // 对来自远程的连接排队
    Socket Accept();                      // 从排队队列提取连接
    void Close();
    ssize_t Send(stringstream data);
    stringstream Receive();
};

bool protocol_thread(reference_wrapper<Socket> connection_socket_ref);