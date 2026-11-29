CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -Isrc
TARGET = raid5

all: $(TARGET)

$(TARGET): $(wildcard src/*.c)
	$(CC) $(CFLAGS) -o $(TARGET) $^

clean:
ifeq ($(OS),Windows_NT)
	-del /Q /F $(TARGET).exe 2>nul || exit 0
else
	rm -f $(TARGET)
endif

.PHONY: all clean
