#ifndef SERVER_H
#define SERVER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include "structures.h"

typedef struct {
    float x;                // Vector x component
    float y;                // Vector y component
} Vector2;

typedef struct {
    char address[INET_ADDRSTRLEN];
    Vector2 pos;
} Player;

#define MAX_PLAYERS 2

Vector2 calculatePositionBasedOnInput(PlayerInput input, Vector2 playerCurrentPosition);

#endif