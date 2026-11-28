# GPL-3.0 license only. Copyright (c) 2026 someVeryCoolProgrammer.

ASM = nasm

BIN_DIR = bin

.PHONY: all floppy_image bootloader clean 

floppy_image: $(BIN_DIR)/main_floppy.img

$(BIN_DIR)/main_floppy.img: bootloader 
	dd if=/dev/zero of=$(BIN_DIR)/main_floppy.img bs=512 count=2880
	mkfs.fat -F 12 -n "NBOS" $(BIN_DIR)/main_floppy.img
	dd if=$(BIN_DIR)/bootloader.bin of=$(BIN_DIR)/main_floppy.img conv=notrunc

bootloader: $(BIN_DIR)/bootloader.bin

$(BIN_DIR)/bootloader.bin: bootloader/boot.asm
	$(ASM) bootloader/boot.asm -f bin -o $(BIN_DIR)/bootloader.bin

clean:
	rm -rf bin/*.img bin/*.bin
