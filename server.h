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

typedef struct {
  Position playerPosition;
  char playerAddress[INET_ADDRSTRLEN];
  int port;
} ServerPlayerState;

Position calculatePositionBasedOnInput(PlayerInput input, Position playerCurrentPosition);
int getPlayerIndex(ServerPlayerState players[MAX_PLAYERS], char* address, int port);
GameState createGameStateSnapshot(ServerPlayerState playerStates[MAX_PLAYERS], int playerCount, MessageType msgType);

#endif