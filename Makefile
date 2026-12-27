CFLAGS = -std=c17 -Wall -Wextra

all: server client

server: server.c server.h structures.h config.h
	$(CC) $(CFLAGS) server.c -o server

client: client.c client.h structures.h config.h
	$(CC) $(CFLAGS) client.c $(shell pkg-config --cflags --libs raylib) -o client

clean:
	rm -f server client

.PHONY: all clean