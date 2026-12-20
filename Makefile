# MIT license Only.
# Copyright someVeryCoolProgrammer 2026 - present.

CC := gcc
CPPFLAGS := -Iinclude
CFLAGS := -std=gnu23 -Iinclude -Wall -Wextra -Wpedantic -Wconversion -Wshadow -ffreestanding

SRC := kernel/kmain.c

.PHONY: all clean run

all: 
	@mkdir -p bin
	@mkdir -p bin/obj
	@$(CC) $(CPPFLAGS) $(CFLAGS) -c $(SRC) -o bin/obj/myth.o 
	@ld -T linker.lds -o bin/myth bin/obj/myth.o 	

run:
	@qemu-system-x86_64 -drive file=myth.iso,format=raw
	
clean:
	@rm -rf bin/*
	@rm -rf *.iso
