CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS =
OBJS    = main.o src/commands/version.o src/commands/init.o src/commands/doctor.o
TARGET  = hoolius

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

main.o: main.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/version.o: src/commands/version.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/init.o: src/commands/init.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor.o: src/commands/doctor.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o src/commands/*.o $(TARGET)

hoolius:
	.\main

