#include <netinet/in.h>
#include <sys/socket.h>

#include <cstring>
#include <iostream>
#include <unistd.h>

#include <thread>
#include <vector>

using namespace std;

void connection(int clientSocket) {

    while (true) {
        char buffer[1024] = {0};
        int ret = recv(clientSocket, buffer, sizeof(buffer), 0);
        
        if (ret == 0) {
          close(clientSocket);
          break;
        }

        std::cout << "Message from client: " << buffer << std::endl;
    }

    cout << "outty" << endl;

}



int main(int argc, char** argv) {
  int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

  sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(8080);
  serverAddress.sin_addr.s_addr = INADDR_ANY;

  bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

  listen(serverSocket, 10);

  std::vector<thread> threads = {};


  while (true) {
    int clientSocket = accept(serverSocket, nullptr, nullptr);
    
    threads.emplace_back(connection, clientSocket);
    cout << "new one" << endl;

  }

  return 0;

}
