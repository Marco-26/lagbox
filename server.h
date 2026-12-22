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

#define MAX_PLAYERS 2

#include "config.h"

Position calculatePositionBasedOnInput(PlayerInput input, Position playerCurrentPosition);
bool doesPlayerExists(PlayerState players[MAX_PLAYERS], char* address, int port);

#endif