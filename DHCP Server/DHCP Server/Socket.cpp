#include "Socket.h"
#include <sstream>

void Socket::create_socket(string& web_address, string& port, addrinfo& hints)
{
    int info_result = getaddrinfo(web_address.c_str(), port.c_str(), &hints, &server_info);
    if (info_result != 0)
    {
        cout << "Get addrinfo failed!" << endl;
    }
    else
    {
        m_socket = socket(
            server_info->ai_family,
            server_info->ai_socktype,
            server_info->ai_protocol);

        if (m_socket == -1)
        {
            cout << "Socket creation failed!" << endl;
        }
    }
}

Socket::Socket(string& port)
{
#ifndef  NDEBUG
    stringstream port_stream{ port };
    int port_value{};
    port_stream >> port_value;

    assert(port_value > 1024);
#endif  // ! NDEBUG
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    string address{ "0.0.0.0" };
    create_socket(address, port, hints);
}

Socket::Socket(string& web_address, string& port)
{
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    create_socket(web_address, port, hints);
}

Socket::Socket(string& web_address, string& port, addrinfo& hints)
{
    create_socket(web_address, port, hints);
}

Socket::~Socket()
{
    Close();
}

bool Socket::is_valid() const
{
    return m_socket != -1;
}

int Socket::Connect()
{
    int connection_result{ connect(m_socket, server_info->ai_addr, server_info->ai_addrlen) };
#ifndef NDEBUG
    if (connection_result == -1)
    {
        cout << "Connection failed!" << endl;
    }
    else
    {
        cout << "Connection successful!" << endl;
    }
#endif  // !NDEBUG
    return connection_result;
}

int Socket::Bind()
{
    int bind_result{ ::bind(m_socket, server_info->ai_addr, server_info->ai_addrlen) };
#ifndef NDEBUG
    if (bind_result == -1)
    {
        cout << "Bind failed!" << endl;
    }
    else
    {
        cout << "Bind successful!" << endl;
    }
#endif  // !NDEBUG
    return bind_result;
}

int Socket::Listen(int queue_size)
{
    int listen_result{ listen(m_socket, queue_size) };
#ifndef NDEBUG
    if (listen_result == -1)
    {
        cout << "Listen failed!" << endl;
    }
    else
    {
        cout << "Listen succeeded!" << endl;
    }
#endif  // !NDEBUG
    return listen_result;
}

Socket Socket::Accept()
{
    SOCKET new_socket{ accept(m_socket, reinterpret_cast<sockaddr*>(&accepted_socket_storage),&accepted_socket_size) };
#ifndef NDEBUG
    if (new_socket == -1)
    {
        cout << "Accept failed!" << endl;
    }
    else
    {
        cout << "Accept succeeded!" << endl;
    }
#endif  // !NDEBUG
    accepted_socket_size = sizeof(accepted_socket_storage);
    return Socket(new_socket, move(accepted_socket_storage));
}

void Socket::Close()
{
#ifdef _MSC_VER
    closesocket(m_socket);
#else
    close(m_socket);
#endif // _MSC_VER
    m_socket = -1;
    freeaddrinfo(server_info);
}

ssize_t Socket::Send(stringstream data)
{
    string packet_data{ data.str() };
    ssize_t send_result{ send(m_socket, packet_data.c_str(), packet_data.length(), 0) };
#ifndef NDEBUG
    if (send_result == -1)
    {
        cout << "Send failed!" << endl;
    }
    else
    {
        cout << "Send succeeded!" << endl;
    }
#endif  // !NDEBUG
    return send_result;
}

stringstream Socket::Receive()
{
    const int size{ 1024 };
    char data_received[size];

    ssize_t receive_result{ recv(m_socket, data_received, size, 0) };
#ifndef NDEBUG
    if (receive_result == -1)
    {
        cout << "Receive failed!" << endl;
    }
    else if (receive_result == 0)
    {
        cout << "Receive detected closed connection!" << endl;
        Close();
    }
    else
    {
        data_received[receive_result] = '\0';
        cout << "Receive succeeded!" << endl;
    }
#endif  // !NDEBUG
    stringstream data{ data_received };
    return move(data);
}

namespace
{
    const int NUM_QUESTIONS{ 2 };
    const array<string, NUM_QUESTIONS> QUESTIONS
    {
        "What is the capital of China?",
        "What is the capital of USA?"
    };
    const array<string, NUM_QUESTIONS> ANSWERS{ "Beijing", "Washington DC" };
}

bool protocol_thread(reference_wrapper<Socket> connection_socket_ref)
{
    Socket socket{ move(connection_socket_ref.get()) };
    int current_question{ 0 };

    string message{};
    while (message != "QUIT")
    {
        stringstream sstream{ socket.Receive() };
        if (sstream.rdbuf()->in_avail() == 0)
        {
            break;
        }
        sstream >> message;

        stringstream output;
        if (message=="QUESTION")
        {
            if (current_question>=NUM_QUESTIONS)
            {
                output << "FINISHED";
                socket.Send(move(output));
                cout << "Quiz Complete!" << endl;
                break;
            }
            output << QUESTIONS[current_question];
        }
        else if (message == "ANSWER")
        {
            string answer;
            sstream >> answer;

            if (answer==ANSWERS[current_question])
            {
                output << "You're correct!";
            }
            else
            {
                output << "You're uncorrect, the answer is: " << ANSWERS[current_question];
            }
            ++current_question;
        }
        socket.Send(move(output));
    }
    return true;
}