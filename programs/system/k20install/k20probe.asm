; K20PROBE - SF.81 probe with on-disk stage markers.
; Writes one byte per stage to /HD0/1/K20P.LOG (persists in the
; QEMU disk image, read back by the test), and mirrors the last
; state in the window. Stage chars:
;   w = window created      c = count ok, i = info returned
;   r = read returned       W = write returned
; If the log stops at a char, the NEXT call is the one that died.
use32
org 0

db 'MENUET01'
dd 1
dd START
dd I_END
dd MEM
dd STACKTOP
dd params
dd cur_dir

include '../../macros.inc'

RAWDISK_WRITE_MAGIC = 0x4E49324B

START:
        mcall   40, 7
        mcall   12, 1
        mcall   0, 60 shl 16 + 420, 60 shl 16 + 480, 0x34FFFFFF
        mcall   71, 1, wtitle
        mov     esi, s_t0
        call    logline
        mov     al, 'w'
        call    mark
        mov     esi, s_t1
        call    logline
        ; count
        mcall   81, 0
        mov     [probe_count], eax
        mov     edi, numbuf
        call    itoa
        xor     al, al
        stosb
        mov     esi, s1
        call    logline
        mov     esi, numbuf
        call    logline
        mov     al, 'c'
        call    mark
        ; info loop
        xor     esi, esi
.info_loop:
        cmp     esi, [probe_count]
        jae     .info_done
        push    esi
        mov     ecx, esi
        mov     edx, info24
        mcall   81, 1, esi, edx
        pop     esi
        push    esi
        mov     esi, info24
        call    logline
        mov     edi, numbuf
        mov     eax, dword [info24+12]
        call    itoa
        xor     al, al
        stosb
        mov     esi, numbuf
        call    logline
        pop     esi
        inc     esi
        jmp     .info_loop
.info_done:
        mov     al, 'i'
        call    mark
        ; read sector 0 of the LAST disk
        mcall   5, 40
        mov     esi, s_pre_r
        call    logline
        mcall   5, 40
        mov     dword [io_lba_lo], 0
        mov     dword [io_lba_hi], 0
        mov     dword [io_count], 1
        mov     dword [io_buffer], secbuf
        mov     eax, [probe_count]
        dec     eax
        mov     [io_disk], eax
        mov     edx, io_params
        mcall   81, 2, 0, edx
        mov     edi, numbuf
        call    itoa
        xor     al, al
        stosb
        mov     esi, s3
        call    logline
        mov     esi, numbuf
        call    logline
        mov     al, 'r'
        call    mark
        mcall   5, 40
        ; write back
        mov     esi, s_pre_w
        call    logline
        mcall   5, 40
        mov     edx, io_params
        mcall   81, 3, 0, edx, RAWDISK_WRITE_MAGIC
        mov     edi, numbuf
        call    itoa
        xor     al, al
        stosb
        mov     esi, s4
        call    logline
        mov     esi, numbuf
        call    logline
        mov     al, 'W'
        call    mark
        mcall   12, 2
        call    repaint_all
still:
        mcall   10
        cmp     eax, 1
        je      .redraw
        cmp     eax, 3
        jne     still
        mcall   17
        cmp     ah, 1
        je      exit
        jmp     still
.redraw:
        mcall   12, 1
        mcall   0, 60 shl 16 + 420, 60 shl 16 + 480, 0x34FFFFFF
        mcall   71, 1, wtitle
        call    repaint_all
        mcall   12, 2
        jmp     still
exit:
        mcall   -1

; repaint_all: redraw the accumulated stage lines
repaint_all:
        pusha
        xor     esi, esi
        mov     ebx, 16 shl 16 + 24
.l:
        cmp     esi, [loglines]
        jae     .done
        mov     ecx, esi
        imul    ecx, ecx, 32
        add     ecx, logbuf
        push    esi ebx
        mcall   4, , 0x90000000, ecx
        pop     ebx esi
        add     ebx, 14 shl 16
        inc     esi
        jmp     .l
.done:
        popa
        ret

; logline: record asciiz esi into logbuf AND draw it right away
logline:
        pusha
        mov     eax, [loglines]
        cmp     eax, 18
        jae     .skip
        imul    eax, eax, 32
        add     eax, logbuf
        mov     edi, eax
        mov     ecx, 31
@@:
        lodsb
        test    al, al
        jz      @f
        stosb
        loop    @b
@@:
        xor     al, al
        stosb
        ; immediate draw below the previous line
        mov     ecx, [loglines]
        imul    ecx, ecx, 14
        add     ecx, 24
        mov     ebx, 16 shl 16
        mov     bx, cx
        mov     ecx, [loglines]
        imul    ecx, ecx, 32
        add     ecx, logbuf
        mcall   4, , 0x90000000, ecx
        inc     dword [loglines]
.skip:
        popa
        ret

; mark: write one char (al) to /HD0/1/K20P.LOG via SF.70.2
mark:
        pusha
        mov     [markbuf], al
        mov     dword [sf70], 2
        mov     dword [sf70+4], 0
        mov     dword [sf70+8], 0
        mov     dword [sf70+12], 1
        mov     dword [sf70+16], markbuf
        mcall   70, sf70
        ; also try the second possible mount name
        mov     dword [sf70.path2], 0
        mov     esi, sf70.path
        cmp     byte [sf70.path+3], '0'
        jne     @f
        mov     byte [sf70.path+3], '1'
        jmp     .go2
@@:
        mov     byte [sf70.path+3], '0'
.go2:
        mcall   70, sf70
        ; restore path to HD0 for the next call
        mov     byte [sf70.path+3], '0'
        popa
        ret

itoa:
        push    eax ebx ecx edx
        mov     ebx, 10
        xor     ecx, ecx
.div:
        xor     edx, edx
        div     ebx
        push    edx
        inc     ecx
        test    eax, eax
        jnz     .div
.pop:
        pop     eax
        add     al, '0'
        stosb
        loop    .pop
        pop     edx ecx ebx eax
        ret

wtitle db 'K20PROBE', 0
s1 db 'S1 count=', 0
s_t0 db 'T0 win', 0
s_t1 db 'T1 mark-done', 0
s2 db 'idx', 0
s3 db 'S3 read ret=', 0
s4 db 'S4 write ret=', 0
s_pre_r db 'pre-READ...', 0
s_pre_w db 'pre-WRITE...', 0

align 4
yline        dd 56
probe_count  dd 0
io_params:
io_disk    dd 0
io_lba_lo  dd 0
io_lba_hi  dd 0
io_count   dd 0
io_buffer  dd 0
sf70:
           dd 2, 0, 0, 1, markbuf
.path      db '/HD0/1/K20P.LOG', 0
.path2     db 0
markbuf    db 0
align 4
loglines   dd 0

I_END:
params   rb 256
logbuf   rb 18*32
cur_dir  rb 4096
info24   rb 24
secbuf   rb 512
numbuf   rb 32
         rb 0x4000
STACKTOP:
MEM = STACKTOP
