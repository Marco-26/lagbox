#ifndef CLIENT_H
#define CLIENT_H

#include "config.h"
#include "raylib.h"
#include "structures.h"

typedef struct {
  Color color;
  Vector2 size;
  Position position;
  int speed;
} Player;

typedef struct {
  char* address; // readable string of address, example: 127.0.0.1
  int port;
} SocketInfo;

bool sendInputToServer(PlayerInput input, int socket, PlayerState* newPlayerState);
PlayerInput processInput();
int getSocketInfo(int sockfd, SocketInfo* info);
void drawPlayer(Position pos);

#endif