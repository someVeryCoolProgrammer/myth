# MIT license Only.
# Copyright someVeryCoolProgrammer 2026 - present.

TARGET := x86_64-elf

CC := $(TARGET)-gcc
LD := $(TARGET)-ld

CPPFLAGS := -Iinclude
CFLAGS := -std=gnu23 -nostdlib
WARNINGS := -Wall -Wextra -Wpedantic -Wconversion -Wshadow -ffreestanding

KERNEL := kernel 
KERNEL_SRC := $(shell find $(KERNEL) -type f -name "*.c")

# TODO: Find a better solution to finding *.c files and generating them into
# object files.

.PHONY: all clean run iso format 

all: $(SRC) 
	@mkdir -p bin/obj
	@$(CC) $(CPPFLAGS) $(CFLAGS) $(WARNINGS) -c $(KERNEL_SRC) -o bin/obj/kmain.o 
	@$(CC) $(CPPFLAGS) $(CFLAGS) $(WARNINGS) -c drivers/fb.c -o bin/obj/fb.o 
	@$(CC) $(CPPFLAGS) $(CFLAGS) $(WARNINGS) -c lib/logging/print.c -o bin/obj/print.o
	@$(LD) -T linker.lds -o bin/myth bin/obj/kmain.o bin/obj/fb.o bin/obj/print.o 	

run:
	@qemu-system-x86_64 -drive file=myth.iso,format=raw
	
clean:
	@rm -rf limine-binary/ iso_root/ *.gz *.iso bin/*

iso:
	@curl -fL -o limine-binary.tar.gz https://github.com/Limine-Bootloader/Limine/releases/latest/download/limine-binary.tar.gz
	@gunzip < limine-binary.tar.gz | tar -xf -
	@make -C limine-binary
	@mkdir -p iso_root
	@mkdir -p iso_root/boot
	@cp -v bin/myth iso_root/boot/
	@mkdir -p iso_root/boot/limine
	@cp -v limine.conf limine-binary/limine-bios.sys limine-binary/limine-bios-cd.bin \
		limine-binary/limine-uefi-cd.bin iso_root/boot/limine/
	@mkdir -p iso_root/EFI/BOOT
	@cp -v limine-binary/BOOTX64.EFI iso_root/EFI/BOOT/
	@cp -v limine-binary/BOOTIA32.EFI iso_root/EFI/BOOT/
	@xorriso -as mkisofs -R -r -J -b boot/limine/limine-bios-cd.bin \
        	-no-emul-boot -boot-load-size 4 -boot-info-table -hfsplus \
        	-apm-block-size 2048 --efi-boot boot/limine/limine-uefi-cd.bin \
        	-efi-boot-part --efi-boot-image --protective-msdos-label \
        	iso_root -o myth.iso
	@./limine-binary/limine bios-install myth.iso

format:
	@find . -type f -name "*.c" -exec clang-format -i {} +

help:
	@echo "all:      Compile myth's kernel.		Usage: make"
	@echo "run:      Run myth.				Usage: make run"
	@echo "clean:    Remove build files.			Usage: make clean"
	@echo "iso:      Create myth iso image.		Usage: make iso" 
	@echo "format:	 Format myth's C code.			Usage: make format"
