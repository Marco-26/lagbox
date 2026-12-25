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
#include "structures.h"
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

  GameState gameState = {0};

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

  while (!WindowShouldClose())
  {
    PlayerInput input = processInput();
    if(!sendInputToServer(input, clientSocket, &gameState)){
      printf("An error occurred sending input to the server. Is the server running?\n.");
      break;
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);

    for(int i = 0; i < gameState.playerCount; i++){
      DrawRectangle(gameState.playerPositionList[i].x, gameState.playerPositionList[i].y, 30, 30, RED);
    }

    EndDrawing();
  }

  CloseWindow();

  return 0;
}

bool sendInputToServer(PlayerInput input, int socket, GameState* gameState){
  ssize_t n = send(socket, &input, sizeof(input), 0);
  
  if(n < 0){
      perror("Error sending data");
      close(socket);
      return false;
  }

  ssize_t r = recv(socket, (void *) gameState, sizeof(GameState) * MAX_PLAYERS, 0);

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