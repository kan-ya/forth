CC := gcc
CFLAGS := -std=c23 -pedantic -Wall -Wextra -Werror
TARGET := forth
SOURCES := main.c primitive.c dictionary.c util.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $@

clean:
	$(RM) $(TARGET)
