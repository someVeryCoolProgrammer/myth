# MIT license Only.
# Copyright someVeryCoolProgrammer 2026 - present.

CC := gcc
CPPFLAGS := -Iinclude
CFLAGS := -std=gnu23 -Iinclude -Wall -Wextra -Wpedantic -Wconversion -Wshadow -ffreestanding

SRC := kernel/kmain.c

.PHONY: all clean run iso 

all: 
	@mkdir -p bin/obj
	@$(CC) $(CPPFLAGS) $(CFLAGS) -c $(SRC) -o bin/obj/myth.o 
	@ld -T linker.lds -o bin/myth bin/obj/myth.o 	

run:
	@qemu-system-x86_64 -drive file=myth.iso,format=raw
	
clean:
	@rm -rf limine-binary/ iso_root/ *.iso bin/*

iso:
	@bash scripts/create_iso.sh

help:
	@echo Available Rules:
	@echo all:      Compile myths kernel.   Usage: make
	@echo run:      Run myth.               Usage: make run
	@echo clean:    Remove build files.     Usage: make clean
	@echo iso:      Create myth iso image.  Usage: make iso 
