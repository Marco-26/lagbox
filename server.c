#include "server.h"
#include "config.h"
#include "structures.h"

int main(int argc, char* argv[]){
    int serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if(serverSocket == -1){
        perror("Cant create socket");
        return 1;
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SERVER_PORT);
    
    // converts text adresses to binary so network understands it
    inet_pton(AF_INET, SERVER_ADDRESS, &addr.sin_addr);

    if(bind(serverSocket, (const struct sockaddr*) &addr, sizeof(addr)) == -1){
        perror("Error binding socket");
        close(serverSocket);
        return 1;
    }
    
    PlayerInput playerInput;

    struct sockaddr_in senderAddr;
    socklen_t senderLen = sizeof senderAddr;

    Player players[MAX_PLAYERS];

    // This needs to increment if we receive an address thats not in the array already, meaning a new player joined
    int playerCount = 0;

    while(true){
      ssize_t n = recvfrom(serverSocket, &playerInput, sizeof(playerInput), 0, (struct sockaddr *) &senderAddr, &senderLen);
  
      if(n < 0){
          perror("Error receiving data");
          close(serverSocket);
          return 1;
      }
  
      char playerAddress[INET_ADDRSTRLEN] = "";
      inet_ntop(AF_INET, (const void*) &senderAddr.sin_addr, playerAddress, INET_ADDRSTRLEN);

      Vector2 newPos;
      
      for(int i = 0; i < MAX_PLAYERS; i ++){
        if(strcmp(playerAddress, players[i].address) == 0){
          printf("[PLAYER INPUT]: Player address: %s, Key down: %d, Key top: %d, Key right: %d, Key left: %d\n", playerAddress, playerInput.isDownKeyPressed, playerInput.isUpKeyPressed, playerInput.isRightKeyPressed, playerInput.isLeftKeyPressed);
          newPos = calculatePositionBasedOnInput(playerInput, players[i].pos);
          players[i].pos = newPos;
        }else{
          players[playerCount] = (Player){
              .pos = {
                  .x = 0,
                  .y = 0
              } 
          };
      
          strcpy(players[playerCount].address, playerAddress);
          playerCount ++;
        }
      }
      
      sendto(serverSocket, (const void *)&newPos, sizeof(Vector2), 0, (const struct sockaddr*) &senderAddr, senderLen);
    }
    
    return 0;
}

Vector2 calculatePositionBasedOnInput(PlayerInput input, Vector2 playerCurrentPosition){
  Vector2 playerNewPosition = playerCurrentPosition;
  
  if(input.isUpKeyPressed) playerNewPosition.y = playerCurrentPosition.y - PLAYER_SPEED;
  if(input.isDownKeyPressed) playerNewPosition.y = playerCurrentPosition.y + PLAYER_SPEED;
  if(input.isLeftKeyPressed) playerNewPosition.x = playerCurrentPosition.x - PLAYER_SPEED;
  if(input.isRightKeyPressed) playerNewPosition.x = playerCurrentPosition.x + PLAYER_SPEED;

  return playerNewPosition;
}