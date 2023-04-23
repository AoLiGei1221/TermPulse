CC = gcc
CFLAGS = -Wall

all: main

main: main.o stats_functions.o print_helper.o signal_functions.o
	$(CC) $(CFLAGS) $^ -o $@

main.o: main.c main.h
	$(CC) $(CFLAGS) -c $< -o $@

stats_functions.o: stats_functions.c main.h
	$(CC) $(CFLAGS) -c $< -o $@

print_helper.o: print_helper.c main.h
	$(CC) $(CFLAGS) -c $< -o $@

signal_functions.o: signal_functions.c main.h
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: help
help:
	@echo "Usage: make [target]"
	@echo ""
	@echo "Targets:"
	@echo "  all    - Build the main executable (default target)"
	@echo "  clean  - Remove all generated files"
	@echo "  help   - Display this help message"
	@echo ""
	@echo "Variables:"
	@echo "  CC      - The C compiler to use (default: gcc)"
	@echo "  CFLAGS  - Compiler flags to use (default: -Wall -Werror)"

.PHONY: clean
clean:
	rm -f main.o stats_functions.o print_helper.o signal_functions.o main
