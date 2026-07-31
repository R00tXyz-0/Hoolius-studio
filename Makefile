CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -Iinclude
LDFLAGS =
OBJS    = main.o src/commands/version.o src/commands/init.c \
          src/commands/help.c \
          src/commands/doctor/doctor.c \
          src/commands/doctor/detector.c \
          src/commands/doctor/detector_web.c \
          src/commands/doctor/checkers.c \
          src/commands/doctor/checkers_web.c \
          src/commands/doctor/helpers.c \
          src/commands/doctor/json.c \
          src/commands/doctor/report.c
TARGET  = build

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

main.o: main.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/version.o: src/commands/version.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/init.o: src/commands/init.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/help.o: src/commands/help.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/doctor.o: src/commands/doctor/doctor.c \
  src/commands/doctor/detector.h src/commands/doctor/checkers.h \
  src/commands/doctor/report.h
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/detector.o: src/commands/doctor/detector.c \
  src/commands/doctor/detector.h src/commands/doctor/helpers.h
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/detector_web.o: src/commands/doctor/detector_web.c \
  src/commands/doctor/detector.h src/commands/doctor/helpers.h \
  src/commands/doctor/json.h
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/checkers.o: src/commands/doctor/checkers.c \
  src/commands/doctor/checkers.h src/commands/doctor/helpers.h
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/checkers_web.o: src/commands/doctor/checkers_web.c \
  src/commands/doctor/checkers.h src/commands/doctor/helpers.h
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/helpers.o: src/commands/doctor/helpers.c \
  src/commands/doctor/helpers.h
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/json.o: src/commands/doctor/json.c \
  src/commands/doctor/json.h
	$(CC) $(CFLAGS) -c -o $@ $<

src/commands/doctor/report.o: src/commands/doctor/report.c \
  src/commands/doctor/report.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	-del /f /q *.o src\commands\*.o src\commands\doctor\*.o $(TARGET) 2>nul
	-del /f /q $(TARGET).exe 2>nul

run: $(TARGET)
	.\$(TARGET) doctor
