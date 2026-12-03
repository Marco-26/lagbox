#include <stdio.h> //common C utils
#include <stdlib.h> //other common C utils
#include <sys/types.h> // common types
#include <sys/socket.h> // socket utils
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char* argv[]){
    int serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if(serverSocket == -1){
        perror("Cant create socket");
        return 1;
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    
    // converts text adresses to binary so network understands it
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if(bind(serverSocket, (const struct sockaddr*) &addr, sizeof(addr)) == -1){
        perror("Error binding socket");
        close(serverSocket);
        return 1;
    }

    char buffer[255] = "";

    ssize_t n = recvfrom(serverSocket, buffer, sizeof(buffer), 0, NULL, NULL);
    if(n < 0){
        perror("Error receiving data");
        close(serverSocket);
        return 1;
    }

    printf("String from socket: %s\n", buffer);
    
    return 0;
}