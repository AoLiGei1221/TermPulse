CC = gcc
CFLAGS ?= -Wall
LDLIBS = -lm

TARGET := build/termpulse
SOURCES := $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES))

.PHONY: all clean help

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

build/%.o: src/%.c Makefile | build
	$(CC) -Iinclude $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p $@

clean:
	rm -rf build

help:
	@echo "make        Build $(TARGET) on Linux"
	@echo "make clean  Remove the build directory"
	@echo "make help   Show this help"

-include $(OBJECTS:.o=.d)
