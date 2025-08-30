TARGET = flappy

SRC = main.c

CC = gcc

CFLAGS = -Wall -g

LIBS = `sdl2-config --cflags --libs` -lSDL2_image -lSDL2_mixer

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET)
