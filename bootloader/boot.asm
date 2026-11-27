; GPL-3.0 license only. Copyright (c) someVeryCoolProgrammer.
; Credit to https://www.youtube.com/watch?v=9t-SPC7Tczc&list=PLFjM7v6KGMpiH2G-kT781ByCNC_0pKpPN&index= for code.

org 0x7c00
bits 16

; nl stands for new line
%define nl 0x0D, 0x0A

jmp short start
nop

bdp_oem: db "MSWIN4.1"
bdp_bytes_per_sector: dw 512
bdp_sectors_per_cluster: db 1
bdp_reserved_sectors: dw 1
bdp_fat_count: db 2
bdp_dir_entries_count: dw 0E0h
bdp_total_sectors: dw 2880
bdp_media_descriptor_type: db 0F0h
bdp_sectors_per_fat: dw 9
bdp_sectors_per_track: dw 18
bdp_heads: dw 2
bdp_hidden_sectors: dd 0
dbp_large_sectors: dd 0

; ebr = Extended boot record
ebr_drive_number: db 0
                  db 0
ebr_signiture: db 29h
ebr_volume_id: db 12h, 34h, 56h, 76h
ebr_volume_label: db "myth os    "
ebr_system_id: db "FAT12    "

start:
    jmp main

puts:
    ;Prints chars to the screen
    ;Args:
    ;    - ds-si points to string
    push si
    push ax

.loop:
    lodsb
    or al, al
    jz .done

    mov ah, 0x0e
    int 0x10

    jmp .loop

.done:
    pop ax
    pop si
    ret

main:
    mov ax, 0
    mov ds, ax
    mov es, ax

    mov ss, ax
    mov sp, 0x7c00

	mov[ebr_drive_number], dl
	
	mov ax, 1
	mov cl, 1
	mov bx, 0x7E00
	call disk_read

    mov si, welcome_message
    call puts

        ; Disable inturrupts, so the CPU cannot get out of the hlt state.
	cli
    hlt

floppy_error:
        mov si, read_failed
        call puts
        jmp wait_key_and_reboot

wait_key_and_reboot:
        mov ah, 0
        ; Wait for a keypresss
        int 16h
.halt:
        cli
        hlt

lba_to_chs:
        ; Converts an LBA address to a CHS address
        ; Args:
        ;       ax: LBA address
        ; Returns:
        ;       - cx[bits 0-5]: sector numbers
        ;       - cs[bits 6-15]: cylinder numbers
        ;       - dh: head

        push ax
        push dx

        xor dx, dx
        div word [bdp_sectors_per_track]
        inc dx
        mov cx, dx

        xor dx, dx
        div word[bdp_heads]
        mov dh, dl
        mov ch, al
        shl ah, 6
        or cl, ah

        pop ax
        mov dl, al
        pop ax
        ret

disk_read:
        ; Reads from disk
        ; Args:
        ;       - ax: LBA adress
        ;       - cl: Number of sectors to read (up to)
        ;       - dl: Drive number
        ;       - es and bx: Memory address where to store read data

        push ax
        push bx
        push cx
        push dx
        push di

        push cx
        call lba_to_chs
        pop ax

        mov ah, 02h
        ; Retry count
        mov di, 3
.retry:
        pusha
        stc
        int 13h
        jnc .done

        popa
        call disk_reset

        dec di
        test di, di
        jnz .retry

.fail:
        ; All attempts have been exhausted
        jmp floppy_error

.done:
        popa

        pop di
        pop dx
        pop cx
        pop bx
        pop ax

        ret

disk_reset:
        ; Reset disk controller
        ; Args:
        ;       dl: Drive number

        pusha
        mov ah, 0
        stc
        int 13h
        jc floppy_error
        popa
        ret

welcome_message: db "Welcome to myth os!", nl, 0
read_failed: db "Read from disk failed.", nl, 0

times 510-($-$$) db 0
dw 0AA55h
