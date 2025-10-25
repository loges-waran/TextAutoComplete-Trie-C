# Simple Makefile for GCC (Windows MinGW)
CC = gcc
CFLAGS = -Wall -std=c11
TARGET = TextAutoComplete

all: $(TARGET)

$(TARGET): main.c trie.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c trie.c

clean:
	del $(TARGET).exe 2>nul || true
