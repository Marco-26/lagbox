#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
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

    struct sockaddr_in senderAddr;
    socklen_t senderLen = sizeof senderAddr;

    ssize_t n = recvfrom(serverSocket, buffer, sizeof(buffer), 0, (struct sockaddr *) &senderAddr, & senderLen);

    if(n < 0){
        perror("Error receiving data");
        close(serverSocket);
        return 1;
    }
    char address[INET_ADDRSTRLEN] = "";
    inet_ntop(AF_INET, (const void*) &senderAddr.sin_addr, address, INET_ADDRSTRLEN);
    
    printf("String from socket: %s\n", buffer);
    printf("Sender information: %s\n", address);
    
    return 0;
}