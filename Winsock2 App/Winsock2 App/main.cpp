// API 文档
// Winsock
// https://learn.microsoft.com/zh-cn/windows/win32/api/winsock2/nf-winsock2-wsastartup
// ADDRINFOA
// https://learn.microsoft.com/zh-cn/windows/win32/api/ws2def/ns-ws2def-addrinfoa

#include <iostream>
#include <WinSock2.h>
#include <WS2tcpip.h>

using namespace std;

int main()
{
    WSADATA wsa_data{};                                        // 含有关 Windows 套接字实现的信息
    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0)            // 套接字版本, WSAData 指针
    {
        return 1;
    }

    addrinfo hints{};                                          // 保存主机地址信息
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    addrinfo* service_info{};
    getaddrinfo("www4.bing.com", "80", &hints, &service_info);

    auto sockfd{ socket(service_info->ai_family, service_info->ai_socktype, service_info->ai_protocol) };
    auto connection_result{ connect(sockfd, service_info->ai_addr, static_cast<int>(service_info->ai_addrlen)) };
    if (connection_result == -1)
    {
        cout << "Connection failed!" << endl;
    }
    else
    {
        cout << "Connection successful!" << endl;
    }
    
    freeaddrinfo(service_info);
    WSACleanup();
    return 0;
}