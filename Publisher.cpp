#include <iostream>
#include <mosquitto.h>

using namespace std;

int main(int argc, char **argv) {
    std::string ip = "localhost";
    int port = 1883;
    std::string topic;
    std::string message;
    int msg_len = 0;
    bool loop = false;

    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-ip" && i + 1 < argc) {
            if (argv[i + 1][0] != '-') {
                i++;
                ip = argv[i];
            }
        }
        else if (std::string(argv[i]) == "-p" && i + 1 < argc) {
            if (argv[i + 1][0] != '-') {
                i++;
                port = atoi(argv[i]);
            }
        }
        else if (std::string(argv[i]) == "-t" && i + 1 < argc) {
            if (argv[i + 1][0] != '-') {
                i++;
                topic = argv[i];
            }
        }
        else if (std::string(argv[i]) == "-m" && i + 1 < argc) {
            if (argv[i + 1][0] != '-') {
                i++;
                message = argv[i];
            }
        }
        else if (std::string(argv[i]) == "-l") loop = true;
        else if(std::string(argv[i]) == "-h") {
            std::cout << "-ip <client ip>       // leave blank for localhost or set ip to \"localhost\"" << std::endl;
            std::cout << "-p <port>             // leave blank for 1883" << std::endl;
            std::cout << "-t <topic>" << std::endl;
            std::cout << "-m <Message>          // if Loop-Mode is set, this Message will be ignored!" << std::endl;
            std::cout << "-l                    // set Loop-Mode" << std::endl;
            return 0;
        }
        else {
            std::cout << "Argument \"" << argv[i] << "\" not found" << std::endl;
            return 0;
        }
    }

    //// Error Msg ////
    if (topic.empty()) {
        std::cout << "\033[31mNo Topic defined!\033[0m" << std::endl;
        return 0;
    }

    if (message.empty() && !loop) {
        std::cout << "\033[31mNo Message defined!\033[0m" << std::endl;
        return 0;
    }

    else if (!message.empty() && loop) std::cout << "\033[38;5;208mWarning: The set Message will no be published!\033[0m" << std::endl;

    //// MQTT Publish ////
    mosquitto_lib_init();
    struct mosquitto *mosq = mosquitto_new("test", true, NULL);
    if (mosquitto_connect(mosq, ip.c_str(), port, 60) != MOSQ_ERR_SUCCESS) std::cout << "\033[31mCan't connect to the broker!\033[0m" << std::endl;
    else {
        if (loop) {
            while (loop) {
                std::cout << "> ";
                std::getline(std::cin, message);
                if (message == "/exit") break;
                if (mosquitto_publish(mosq, NULL, topic.c_str(), message.size(), message.c_str(), 0, false) != MOSQ_ERR_SUCCESS)
                    std::cout << "\n\033[31mMessage can not be published!\033[0m" << std::endl;
            }
        }
        else {
            if (mosquitto_publish(mosq, NULL, topic.c_str(), message.size(), message.c_str(), 0, false) == MOSQ_ERR_SUCCESS)
                std::cout << "\033[32mMessage published Succesfully!\033[0m" << std::endl;
            else std::cout << "\033[31mMessage can not be Published!\033[0m\n" << std::endl;
        }
    }

    mosquitto_disconnect(mosq);
    mosquitto_destroy(mosq);
    mosquitto_lib_cleanup();
}