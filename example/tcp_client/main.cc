#include "client/client.h"
#include "tcp.h"

int main() {
    std::string host = "127.0.0.1:8080";
    std::string path = "config.txt";

    tcp::Client::Instance()->Init(host);
    tcp::Client::Instance()->Start(path);
}