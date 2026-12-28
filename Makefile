TARGET := x86_64-elf

CC := $(TARGET)-gcc
LD := $(TARGET)-ld

NASM := nasm
NASMFLAGS := -f elf64

CPPFLAGS := -Iinclude
CFLAGS := -std=gnu23 -nostdlib -mcmodel=kernel
WARNINGS := -Wall -Wextra -Wpedantic -Wconversion -Wshadow -ffreestanding

BIN_DIR := bin

SRC_C := $(shell find . -type f -name "*.c" -not -path "./$(BIN_DIR)/*" -not -path "./limine-binary/*") 
OBJ_C := $(patsubst ./%.c,$(BIN_DIR)/obj/%.o,$(SRC_C))

SRC_ASM := $(shell find . -type f -name "*.asm" -not -path "./$(BIN_DIR)/*" -not -path "./limine-binary/*") 
OBJ_ASM := $(patsubst ./%.asm,$(BIN_DIR)/obj/%.o,$(SRC_ASM))

OBJ := $(OBJ_C) $(OBJ_ASM)

MYTH := bin/myth.elf

.PHONY: all kernel clean run iso format help

all: clean format kernel iso run 

kernel: $(KERNEL)
$(BIN_DIR)/obj/%.o: %.c
	@mkdir -p $(@D)
	@$(CC) $(CPPFLAGS) $(CFLAGS) $(WARNINGS) -c $< -o $@

$(BIN_DIR)/obj/%.o: %.asm
	@mkdir -p $(@D)
	@$(NASM) $(NASMFLAGS) $< -o $@

$(MYTH): $(OBJ) linker.lds
	@$(LD) -T linker.lds $(OBJ) -o $@

run:
	@qemu-system-x86_64 -drive file=myth.iso,format=raw
	
clean:
	@rm -rf limine-binary/ iso_root/ *.gz *.iso $(BIN_DIR)/*

iso:
	@curl -fL -o limine-binary.tar.gz https://github.com/Limine-Bootloader/Limine/releases/latest/download/limine-binary.tar.gz
	@gunzip < limine-binary.tar.gz | tar -xf -
	@make -C limine-binary
	@mkdir -p iso_root
	@mkdir -p iso_root/boot
	@cp -v bin/myth.elf iso_root/boot/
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
	@find . -type f -name "*.c" -name "*.h" -exec clang-format -i {} +

help:
	@echo "all:      Combine all commands into one.	Usage: make"
	@echo "kernel:	  Compile myth's kernel			Usage: make kernel"	
	@echo "run:      Run myth.				Usage: make run"
	@echo "clean:    Remove build files.			Usage: make clean"
	@echo "iso:      Create myth iso image.		Usage: make iso" 
	@echo "format:	  Format myth's code.			Usage: make format"
