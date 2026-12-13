CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic-errors
CPPFLAGS = -I. -Isrc -DEJAD_SERVER_STANDALONE
TARGET = build/ejad_server
SOURCES = src/ejad_server.c src/ejad_main.c

.PHONY: all smoke clean
all: $(TARGET)

$(TARGET): $(SOURCES) src/ejad_server.h ejad_approved_contracts.h
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -Wl,--no-undefined -o $@

smoke: $(TARGET)
	./$(TARGET) --help

clean:
	rm -f $(TARGET)
