.POSIX: 
.SUFFIXES:

CC       = clang
CFLAGS   = -Wall -std=c23
LDLIBS   = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
RAYLIB  ?= ./external/raylib-5.5/src/
CPPFLAGS = -I $(RAYLIB)
OBJ      = src/main.o src/camera.o

all: game

game: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ) -L $(RAYLIB) $(LDLIBS)

$(OBJ): Makefile
src/main.o: src/main.c $(RAYLIB)/raylib.h $(RAYLIB)/rcamera.h
src/camera.o: src/camera.c src/camera.h $(RAYLIB)/raylib.h $(RAYLIB)/rcamera.h

clean:
	rm -f game $(OBJ)

.PHONY: all clean

.SUFFIXES: .c .o
.c.o:
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<
