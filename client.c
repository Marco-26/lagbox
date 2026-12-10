#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "structures.h"

int main(int argc, char* argv[]){
    int clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if(clientSocket == -1){
        perror("Cant create socket");
        return 1;
    }
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);

    // converts text adresses to binary so network understands it
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
    
    if(connect(clientSocket, (const struct sockaddr*) &addr, sizeof(addr)) == -1){
        perror("Error connecting to server socket");
        close(clientSocket);
        return 1;
    }
    
    struct PlayerInput input = {
        .isDownKeyPressed = true,
        .isTopKeyPressed = false,
        .isLeftKeyPressed = false,
        .isRightKeyPressed = false
    };

    ssize_t n = sendto(clientSocket, &input, sizeof(input), 0, NULL, 0);
    
    if(n < 0){
        perror("Error sending data");
        close(clientSocket);
        return 1;
    }
}