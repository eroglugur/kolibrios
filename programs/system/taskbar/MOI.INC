
load_ini:
; startlng is read first: it may hold one or two digits at offset
; 0x16. A two-digit value (10 and up) makes the startlng line one
; byte longer, so every later field shifts by one byte - keep that
; delta in ini_shift and add it to the fixed offsets below.
	mov	[point2],16h
	mcall	70,get_ini
	mov	al,[inicont]
	mov	[startlng_h],al
	mov	[point2],17h
	mcall	70,get_ini
	mov	al,[inicont]
	mov	[startlng_l],al

	mov	al,[startlng_h]
	sub	al,'0'
	jc	.no_startlng		; not a digit: keep the kernel layout
	cmp	al,9
	ja	.no_startlng
	mov	[startlng_h],al		; high digit, 0..9
	mov	al,[startlng_l]
	sub	al,'0'
	jc	.one_digit		; stock single-digit startlng
	cmp	al,9
	ja	.one_digit
	mov	[startlng_l],al		; low digit, 0..9
	movzx	eax,byte [startlng_h]
	imul	eax,10
	add	al,[startlng_l]		; eax = layout number, 10..99
	mov	byte [ini_shift],1	; the value field grew by one byte
	jmp	.have_number
.one_digit:
	movzx	eax,byte [startlng_h]	; single digit value
.have_number:
	test	al,al
	jz	.no_startlng		; layout 0 does not exist
	dec	al			; al = 0-based layout index
	mov	[startlng_index],al
	mov	[startlng_found],1
.no_startlng:

	mov	[point2],32h
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[lngcrc1],al

	mov	[point2],42h
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[lngcrc2],al

	mov	[point2],52h ;3d language in Ctrl+Shift
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall  70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[lngcrc3],al

	mov	[point2],06eh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng1],al

	mov	[point2],07eh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng2],al

	mov	[point2],08eh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng3],al

	mov	[point2],09eh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng4],al

	mov	[point2],0aeh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng5],al

	mov	[point2],0beh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng6],al

	mov	[point2],0ceh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng7],al

	mov	[point2],0deh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng8],al

	mov	[point2],0eeh
	mov	eax,[ini_shift]
	add	[point2],eax
	mcall	70,get_ini
	mov	al,[inicont]
	sub	al,30h
	mov	[altlng9],al

	cmp	byte [startlng_found],0
	je	@f
	mov	al,[startlng_index]
	call	applyKeymap		; sets the keymap tables + country code
	mov	[draw_flag_certainly],1
	call	draw_flag		; the first tray draw happens before
	ret				; load_ini, refresh the flag label
@@:
	ret
;-------------------------------
karu:
	mov	[draw_flag_certainly],1
	dec	[key_r2]
	jns	@f
	mov	[key_r2],1 ; Languages count - 1
@@:
	xor	eax,eax
	mov	al, [key_r2]
	mov	al, [lngcrc1+eax]
	dec	eax
	js	karu
	jmp	applyKeymap
;-------------------------------
alter:
	mov	[draw_flag_certainly],1
	xor	eax,eax
	mov	al, [key_r]
	mov	al, [altlng1+eax]
	dec	eax
	js	@f
applyKeymap:
	cmp	al, 99			; real bound is the keymap_size check below
	jnc	@f
	push	eax
	push	esi edi
	shl	eax,7
	lea	edi,[eax*2+eax]	; offset of the layout = index*384
	cmp	[keymap_file],0
	jnz	.loaded
	mcall	68,27,keymap_path
	test	eax,eax
	jz	.fail
	mov	[keymap_file],eax
	mov	[keymap_size],edx
.loaded:
	lea	eax,[edi+384]
	cmp	eax,[keymap_size]
	ja	.fail
	mov	esi,[keymap_file]
	add	esi,edi
	mov	edi,current_keymap
	mov	ecx,384/4
	rep movsd
	pop	edi esi
	mcall	21,2,1,current_keymap
	inc	ecx
	mcall	21,,,current_keymap_shift
	inc	ecx
	mcall	21,,,current_keymap_alt
	pop	edx
	inc	edx
	mcall	21,,9
@@:
	ret
.fail:
	pop	edi esi eax
	ret
;---------------------------------------------------------------
align 4
current_keymap		rb 128
current_keymap_shift	rb 128
current_keymap_alt	rb 128

get_ini:
	dd 0
point2	dd 0
	dd 0
	dd 1
	dd inicont
	db '/sys/settings/lang.ini',0

keymap_path	db '/sys/settings/keymap.key',0
keymap_file	dd 0
keymap_size	dd 0

key_r		db 0
key_r2		db 0
inicont		db 0
startlng_h	db 0
startlng_l	db 0
startlng_index	db 0
startlng_found	db 0
ini_shift	dd 0
lngcrc1		db 0
lngcrc2		db 0
lngcrc3		db 0
altlng1		db 0
altlng2		db 0
altlng3		db 0
altlng4		db 0
altlng5		db 0
altlng6		db 0
altlng7		db 0
altlng8		db 0
altlng9		db 0
