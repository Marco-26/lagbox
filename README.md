# Lagbox

A tiny multiplayer game written in C, using raw UDP sockets and [raylib](https://www.raylib.com/). Each player is a red square, and the server decides where everyone is.

I'm a web developer learning systems programming, and this is one of the projects that taught me a lot in 2026. It is a learning project, not production code, so expect rough edges. The ones I know about are listed below.

## How it works

```
client                              server
  | -- PlayerInput (keys held) ----> |  moves that player
  | <-- GameState (all positions) -- |
  draws every player
```

- Every frame, the client sends which arrow keys are held down. It never sends a position.
- The server recognises each player by IP address and port, and updates their position.
- The server replies with the positions of all players, and the client draws them.

| File                    | What's in it                                              |
| ----------------------- | --------------------------------------------------------- |
| `server.c` / `server.h` | Receives input, tracks players, sends back the game state |
| `client.c` / `client.h` | Opens the window, reads the keyboard, draws the players   |
| `structures.h`          | The structs sent over the network                         |
| `config.h`              | Port, address, player speed and player limit              |

## Build and run

Only macOS is supported for now. You need a C compiler (`xcode-select --install`) and [Homebrew](https://brew.sh/).

```bash
brew install raylib pkgconf
```

```bash
clang -std=c17 server.c -o server
```

```bash
clang -std=c17 client.c $(pkg-config --cflags --libs raylib) -o client
```

Start the server first:

```bash
./server
```

Then start a client in a second terminal, and another in a third:

```bash
./client
```

Move with the arrow keys. Both players start in the top-left corner, so move one to see the other. Close the window or press Esc to quit.

## Known limitations

- **Two players per server run.** Players are never removed, so a restarted client counts as a new player. A third one writes past the end of the player list and breaks the server. Restart the server to start over.
- **One computer only.** The address is fixed to `127.0.0.1`.
- **A lost packet freezes the client**, because it waits for a reply every frame.
- **Speed depends on the client's frame rate**, because the server moves a player once per packet.
- **Packets are not checked.** Both sides trust the data they receive, so don't expose the server to the internet.
- **C structs are sent as they are in memory**, so the client and server must be built for compatible systems.
