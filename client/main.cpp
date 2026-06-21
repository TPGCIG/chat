#include <netinet/in.h>
#include <sys/socket.h>
#include <cstring>
#include <unistd.h>
#include <iostream>

using namespace std;

int main (int argc, char *argv[]) {
  
  int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

  sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(8080);
  serverAddress.sin_addr.s_addr = INADDR_ANY;

  if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) != 0) {
    return -1;
  }


  string message;

  while (cin >> message) {
    send(clientSocket, message.data(), message.size(), 0);
  }
  close(clientSocket);
  return 0;
}


