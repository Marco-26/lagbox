#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "config.h"
#include <stdbool.h>

typedef struct {
    bool isRightKeyPressed;
    bool isLeftKeyPressed;
    bool isUpKeyPressed;
    bool isDownKeyPressed;
} PlayerInput;

typedef struct {
    float x;                // Vector x component
    float y;                // Vector y component
} Position;

typedef enum{
  MSG_STATE = 0,
  MSG_SHUTDOWN
} MessageType;

typedef struct {
  Position playerPositionList[MAX_PLAYERS];
  int playerCount;
  MessageType messageType;
} GameState;


#endif