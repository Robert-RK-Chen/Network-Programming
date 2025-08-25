#include "Socket.h"
#include <sstream>

int main()
{
    WinsockWrapper winsock_wrapper;

    string address{ "127.0.0.1" };
    string port{ "3000" };
    Socket my_socket(address, port);
    int connection_result{ my_socket.Connect() };
    if (connection_result != -1)
    {
        stringstream output{ "QUESTION" };
        my_socket.Send(move(output));

        stringstream input{ my_socket.Receive() };
        if (input.rdbuf()->in_avail() > 0)
        {
            string question{};
            getline(input, question, '\0');
            input.clear();

            while (question != "FINISHED")
            {
                cout << question << endl;
                string answer{};
                cin >> answer;

                output << "ANSWER ";
                output << answer;
                my_socket.Send(move(output));

                input = my_socket.Receive();
                if (input.rdbuf()->in_avail() == 0)
                {
                    break;
                }

                string result{};
                getline(input, result, '\0');
                cout << result << endl;
                output << "QUESTION";
                my_socket.Send(move(output));

                input = my_socket.Receive();
                getline(input, question, '\0');
                input.clear();
            }
        }
    }
    return 0;
}