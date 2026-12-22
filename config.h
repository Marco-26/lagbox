#ifndef CONFIG_H
#define CONFIG_H

#include <netinet/in.h>

#define SERVER_PORT 8080
#define SERVER_ADDRESS "127.0.0.1"
#define PLAYER_SPEED 2
#define MAX_PLAYERS 2

typedef struct {
    float x;                // Vector x component
    float y;                // Vector y component
} Position;

typedef struct {
    char address[INET_ADDRSTRLEN];
    int port;
    Position pos;
} PlayerState;

typedef struct {
  PlayerState players[MAX_PLAYERS];
} GameState;

#endif