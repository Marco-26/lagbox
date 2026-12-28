# Lagbox

A tiny multiplayer game written in C, using raw UDP sockets and [raylib](https://www.raylib.com/). Each player is a red square, and the server decides where everyone is.

I'm a web developer learning systems programming, and this is one of the projects that taught me a lot in 2026. It is a learning project, not production code, so expect rough edges. The ones I know about are listed below.

![Two red squares, one per player, moving around the game window](demo.gif)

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
- If the server is full, it replies with a shutdown message instead, and the client closes.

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
git clone https://github.com/Marco-26/lagbox.git
cd lagbox
```

```bash
make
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

## What I learned

- **UDP has no connection.** Nothing tells you that a player left or that the server is full, so I had to add my own message type for that.
- **C doesn't check array limits.** A third player used to be written past the end of a two-player list and broke the server. In JavaScript, the array would just have grown.
- **`recv` writes as many bytes as you allow.** I was allowing more than my struct could hold, so a large packet could have overwritten other memory.
- **The server should decide.** Clients only send which keys are held, so they can't just tell the server where they are.

## Known limitations

- **Two players per server run.** Players are never removed, so a restarted client counts as a new player. When both slots are used, the server tells new clients to close. Restart the server to free the slots.
- **One computer only.** The address is fixed to `127.0.0.1`.
- **A lost packet freezes the client**, because it waits for a reply every frame.
- **Speed depends on the client's frame rate**, because the server moves a player once per packet.
- **Packets are barely checked.** The client only checks the size of a reply and the server checks nothing, so don't expose the server to the internet.
- **C structs are sent as they are in memory**, so the client and server must be built for compatible systems.
