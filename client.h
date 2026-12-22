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

bool sendInputToServer(PlayerInput input, int socket, PlayerState* newPlayerState);
PlayerInput processInput();

#endif