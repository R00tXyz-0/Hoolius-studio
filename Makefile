CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS =
OBJS    = main.o src/commands/version.o
TARGET  = hoolius

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

main.o: main.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/version.o: src/commands/version.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o src/commands/*.o $(TARGET)
