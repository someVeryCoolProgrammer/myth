global in_byte 
in_byte:
	mov dx, di
	in al, dx
	ret

global out_byte
out_byte:
	mov dx, di
	mov al, sil
	out dx, al
	ret
