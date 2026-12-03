CC = gcc
TARGET = main
SRC = $(wildcard *.c)
OBJ = $(patsubst %.c, %.o, $(SRC))

CCFLAGS = -c -Wall -Wextra -pedantic -std=c23
LDFLAGS = -lncurses

$(TARGET): $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CCFLAGS) $< -o $@

.PHONY: clean run
clean:
	rm -f *.o main out.ppm

run: $(TARGET)
	./$(TARGET)
