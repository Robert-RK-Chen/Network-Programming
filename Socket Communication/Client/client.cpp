#include "Socket.h"
#include <sstream>
#include <string>
#include <utility>

int main()
{
    WinsockWrapper win_wrapper;

    string address{ "127.0.0.1" };
    string port{ "3000" };
    Socket connecting_socket(address, port);
    connecting_socket.Connect();

    string message{ "Hello!" };
    stringstream data;

    data << message;
    connecting_socket.Send(move(data));

    getchar();
    return 0;
}