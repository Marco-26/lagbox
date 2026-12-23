#include <_stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "config.h"
#include "raylib.h"
#include "client.h"

#define FPS 60

int main(int argc, char* argv[]){

  InitWindow(800, 450, "LAGBOX");
  SetTargetFPS(FPS);
  
  int clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
  if(clientSocket == -1){
      perror("Can't create socket");
      return 1;
  }
  
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(SERVER_PORT);

  // converts text addresses to binary so network understands it
  inet_pton(AF_INET, SERVER_ADDRESS, &addr.sin_addr);
  
  if(connect(clientSocket, (const struct sockaddr*) &addr, sizeof(addr)) == -1){
      perror("Error connecting to server socket");
      close(clientSocket);
      return 1;
  }

  PlayerState playerStates[MAX_PLAYERS] = {0};
  
  Player player = {
    .color = RED,
    .size = {
      .x = 30,
      .y = 30
    },
    .position = {
      .x = 0,
      .y = 0
    },
    .speed = 5
  };

  SocketInfo socketInfo = {0};
  int res = getSocketInfo(clientSocket, &socketInfo);

  if(res != 0){
    perror("Failed to get the information about the socket.\n");
    close(clientSocket);
    return 1;
  }

  while (!WindowShouldClose())
  {
    PlayerInput input = processInput();
    if(!sendInputToServer(input, clientSocket, playerStates)){
      printf("An error occurred sending input to the server. Is the server running?\n.");
      break;
    }

    for(int i = 0; i < MAX_PLAYERS; i++){
      printf("Pos (%f, %f) from player on port %d\n", playerStates[i].pos.x, playerStates[i].pos.y, playerStates[i].port);
    }

    player.position = playerStates[0].pos;

    BeginDrawing();

      ClearBackground(RAYWHITE);

      DrawRectangle(player.position.x, player.position.y, player.size.x, player.size.y, player.color);

    EndDrawing();
  }

  CloseWindow();

  return 0;
}

int getSocketInfo(int sockfd, SocketInfo* info){
  struct sockaddr_in socketInfo;
  socklen_t len = sizeof(socketInfo);
  int r = getsockname(sockfd, (struct sockaddr*) &socketInfo, &len);

  if(r != 0){
    perror("getsockname");
    close(sockfd);
    return 1;
  }

  info->address = inet_ntoa(socketInfo.sin_addr);
  info->port = socketInfo.sin_port;

  return 0;
}

bool sendInputToServer(PlayerInput input, int socket, PlayerState* newPlayersState){
  ssize_t n = send(socket, &input, sizeof(input), 0);
  
  if(n < 0){
      perror("Error sending data");
      close(socket);
      return false;
  }

  ssize_t r = recv(socket, (void *) newPlayersState, sizeof(PlayerState) * MAX_PLAYERS, 0);

  if(r < 0){
      perror("Error receiving data");
      close(socket);
      return false;
  }

  return true;
}

PlayerInput processInput(){
  PlayerInput input = {0};
  
  input.isRightKeyPressed = IsKeyDown(KEY_RIGHT);
  input.isLeftKeyPressed = IsKeyDown(KEY_LEFT);
  input.isUpKeyPressed = IsKeyDown(KEY_UP);
  input.isDownKeyPressed = IsKeyDown(KEY_DOWN);

  return input;
}