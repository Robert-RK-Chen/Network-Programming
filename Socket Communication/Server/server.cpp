#include "Socket.h"
#include <cassert>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>

int main()
{
    WinsockWrapper win_wrapper;

    string port{ "3000" };
    Socket server_socket(port);
    server_socket.Bind();

    int listen_result{ server_socket.Listen(5) };
    assert(listen_result != -1);

    Socket accept_result{ server_socket.Accept() };
    assert(accept_result.is_valid());

    stringstream data{ accept_result.Receive() };
    string message{};
    getline(data, message, '\0');
    cout << "Received message: " << message << endl;
    return 0;
}