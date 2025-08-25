#include "Socket.h"
#include <cassert>

int main()
{
    WinsockWrapper winsock_wrapper;

    string port{ "3000" };
    Socket my_socket(port);

    int bind_result{ my_socket.Bind() };
    assert(bind_result != -1);
    if (bind_result != -1)
    {
        int listen_result{ my_socket.Listen(5) };
        assert(listen_result != -1);
        if (listen_result != -1)
        {
            while (true)
            {
                Socket accept_socket{ my_socket.Accept() };
                async(launch::async, protocol_thread, ref(accept_socket));
            }
        }
    }
    return 0;
}