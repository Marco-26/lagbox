#ifndef CLIENT_H
#define CLIENT_H

#include "raylib.h"
#include "structures.h"

typedef struct {
  Color color;
  Vector2 size;
  Vector2 position;
  int speed;
} Player;

bool sendInputToServer(PlayerInput input, int socket, Vector2* newPosition);
PlayerInput processInput();

#endif