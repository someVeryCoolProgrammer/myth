# GPL-3.0 license only. Copyright (c) 2026 someVeryCoolProgrammer.

ASM = nasm

SRC_DIR = src
BIN_DIR = bin

.PHONY: all floppy_image kernel bootloader clean 

floppy_image: $(BIN_DIR)/main_floppy.img

$(BIN_DIR)/main_floppy.img: bootloader kernel
	dd if=/dev/zero of=$(BIN_DIR)/main_floppy.img bs=512 count=2880
	mkfs.fat -F 12 -n "NBOS" $(BIN_DIR)/main_floppy.img
	dd if=$(BIN_DIR)/bootloader.bin of=$(BIN_DIR)/main_floppy.img conv=notrunc
	mcopy -i $(BIN_DIR)/main_floppy.img $(BIN_DIR)/kernel.bin "::kernel.bin"

bootloader: $(BIN_DIR)/bootloader.bin
kernel: $(BIN_DIR)/kernel.bin

$(BIN_DIR)/bootloader.bin: bootloader/boot.asm
	$(ASM) bootloader/boot.asm -f bin -o $(BIN_DIR)/bootloader.bin

<<<<<<< HEAD
$(BIN_DIR)/kernel.bin: $(SRC_DIR)/kernel.asm
	$(ASM) $(SRC_DIR)/main.asm -f bin -o $(BIN_DIR)/kernel.bin
=======
$(BIN_DIR)/kernel.bin: $(SRC_DIR)/main.asm
	$(ASM) $(SRC_DIR)/main.asm -f bin -o $(BIN_DIR)/kernel.bin

clean:
	rm -rf bin/*.img bin/*.bin
>>>>>>> d94538b (Added better hard disk booting)
