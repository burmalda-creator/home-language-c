CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic
TARGET = editorial
ifeq ($(OS),Windows_NT)
TARGET = editorial.exe
endif

OBJECTS = main.o menu.o input.o database.o articles.o

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS)

%.o: %.c editorial.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

.PHONY: run
run: $(TARGET)
	./$(TARGET)
