CC       = gcc
CFLAGS   = -Wall -Wextra -std=c11 -Iinclude -MMD -MP
LDFLAGS  =
LDLIBS   =
TARGET   = hoolius

# Optional local secrets (.env is gitignored). GEMINI_API_KEY is exported to
# the binary and also baked in as a compile-time default so the built binary
# works even without a shell env var. Nothing is committed to the repo.
-include .env
ifdef GEMINI_API_KEY
export GEMINI_API_KEY
CFLAGS += -DHOOLIUS_GEMINI_API_KEY=\"$(GEMINI_API_KEY)\"
endif

# Derive every object file from its source file automatically so that new
# files (e.g. src/commands/ai/format.c) are always compiled and linked.
SRCS     = main.c \
           $(wildcard src/commands/*.c) \
           $(wildcard src/commands/ai/*.c) \
           $(wildcard src/commands/doctor/*.c) \
           $(wildcard src/platform/*.c)
OBJS     = $(SRCS:.c=.o)

ifeq ($(OS),Windows_NT)
LDLIBS += -lwininet
RM = del /Q /S
else
RM = rm -f
endif

.PHONY: all clean doctor ask

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ \
	  $(filter-out src/commands/ai/format.o,$(OBJS)) \
	  src/commands/ai/format.o \
	  $(LDLIBS)

# Generic rule for any source under the project tree, with automatic
# dependency files (-MMD) so the binary relinks when a header changes.
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Pull in the generated dependency files from the implicit rules above.
-include $(OBJS:.o=.d)

clean:
	$(RM) *.o *.d src\commands\*.o src\commands\*.d \
          src\commands\ai\*.o src\commands\ai\*.d \
          src\commands\doctor\*.o src\commands\doctor\*.d \
          src\platform\*.o src\platform\*.d \
          $(TARGET) $(TARGET).exe

doctor: $(TARGET)
	./$(TARGET) doctor

ask: $(TARGET)
	./$(TARGET) ask

explain: $(TARGET)
	./$(TARGET) explain