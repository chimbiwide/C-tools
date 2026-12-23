CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I./include
TARGET = list
SRC = $(wildcard src/*.c)

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)
