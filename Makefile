CC := gcc
CFLAGS := -std=c23 -pedantic -Wall -Wextra -Werror
TARGET := forth
SOURCES := main.c dictionary.c error.c interpreter.c input.c mem.c primitive.c slice.c stack.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $@

clean:
	$(RM) $(TARGET)
