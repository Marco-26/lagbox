#ifndef CLIENT_H
#define CLIENT_H

#include "raylib.h"
#include "structures.h"

typedef struct {
  Color color;
  Vector2 size;
  Position position;
  int speed;
} Player;

bool sendInputToServer(PlayerInput input, int socket, GameState* gameState);
PlayerInput processInput();
void drawPlayer(Position pos);

#endif