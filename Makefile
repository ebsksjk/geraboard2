CC=gcc
CFLAGS=-Wall -lxml2 -lcurl -fsanitize=address -g3

hellomake: main.c util/request.c util/stopfinder.c
	$(CC) -o bin/geraboard2 main.c util/request.c util/stopfinder.c $(CFLAGS)
