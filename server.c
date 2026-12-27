#include "server.h"
#include "config.h"
#include "structures.h"
#include <stdbool.h>
#include <sys/socket.h>

int main(){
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

    ServerPlayerState players[MAX_PLAYERS] = {0};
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

      int port = ntohs(senderAddr.sin_port);

      int playerIndex = getPlayerIndex(players, playerAddress, port);

      if(playerIndex != -1){
        players[playerIndex].playerPosition = calculatePositionBasedOnInput(playerInput, players[playerIndex].playerPosition);
      } else {
        if(playerCount >= MAX_PLAYERS){
          GameState gameStateSnapshot = createGameStateSnapshot(players, playerCount, MSG_SHUTDOWN);
          sendto(serverSocket, (const void *)&gameStateSnapshot, sizeof(GameState), 0, (const struct sockaddr*) &senderAddr, senderLen);
          continue;
        }
        
        players[playerCount] = (ServerPlayerState){
            .playerPosition = (Position){
                .x = 0,
                .y = 0,
            }
        };
    
        strcpy(players[playerCount].playerAddress, playerAddress);
        players[playerCount].port = port;
        playerCount ++;

        printf("Received player from %s, from port %d\n", playerAddress, port);
      }

      GameState gameStateSnapshot = createGameStateSnapshot(players, playerCount, MSG_STATE);
      sendto(serverSocket, (const void *)&gameStateSnapshot, sizeof(GameState), 0, (const struct sockaddr*) &senderAddr, senderLen);
    }
    
    return 0;
}

int getPlayerIndex(ServerPlayerState players[MAX_PLAYERS], char* address, int port){
  for(int i = 0; i < MAX_PLAYERS; i++){
    if(strcmp(address, players[i].playerAddress) == 0 && port == players[i].port){
      return i;
    }
  }
  return -1;
}

GameState createGameStateSnapshot(ServerPlayerState playerStates[MAX_PLAYERS], int playerCount, MessageType msgType){
  GameState newShapshot = {0};

  newShapshot.playerCount = playerCount;
  newShapshot.messageType = msgType;

  for(int i = 0; i < playerCount; i++){
    newShapshot.playerPositionList[i] = playerStates[i].playerPosition;
  }
  
  return newShapshot;
}

Position calculatePositionBasedOnInput(PlayerInput input, Position playerCurrentPosition){
  Position playerNewPosition = playerCurrentPosition;
  
  if(input.isUpKeyPressed) playerNewPosition.y = playerCurrentPosition.y - PLAYER_SPEED;
  if(input.isDownKeyPressed) playerNewPosition.y = playerCurrentPosition.y + PLAYER_SPEED;
  if(input.isLeftKeyPressed) playerNewPosition.x = playerCurrentPosition.x - PLAYER_SPEED;
  if(input.isRightKeyPressed) playerNewPosition.x = playerCurrentPosition.x + PLAYER_SPEED;

  return playerNewPosition;
}