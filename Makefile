CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -Iinclude
LDFLAGS =
OBJS    = main.o src/commands/version.o src/commands/init.o src/commands/doctor/doctor.o src/commands/doctor/detector.o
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

src/commands/doctor/doctor.o: src/commands/doctor/doctor.c src/commands/doctor/detector.h src/commands/doctor/doctor.h
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/detector.o: src/commands/doctor/detector.c src/commands/doctor/detector.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o src/commands/*.o src/commands/doctor/*.o $(TARGET)

hoolius:
	.\main

