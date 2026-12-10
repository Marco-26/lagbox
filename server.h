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
#include "structures.h"
#include <string.h>

typedef struct {
    char address[INET_ADDRSTRLEN];
    PlayerPosition pos;
} Player;

#define MAX_PLAYERS 2

PlayerPosition calculatePositionBasedOnInput(struct PlayerInput input);

#endif