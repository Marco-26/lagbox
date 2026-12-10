#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdbool.h>

struct PlayerInput {
    bool isRightKeyPressed;
    bool isLeftKeyPressed;
    bool isTopKeyPressed;
    bool isDownKeyPressed;
};

typedef struct {
    int x;
    int y;
}PlayerPosition;

#endif