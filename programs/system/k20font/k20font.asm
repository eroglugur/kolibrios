; k20font - Kolibri 2.0 font check for the tr_TR kernel build.
;
; Draws the Turkish alphabet through the three kernel text paths so a
; screenshot shows whether the glyphs came out right:
;   line 1 (6x9):  font1 = char_tr.mt            (CP857 bytes)
;   line 2 (8x16): ansi2uni CP857 table + fontUni (CP857 bytes)
;   line 3 (8x16): fontUni directly               (UTF-8 bytes)
; Text is drawn with the x2 font multiplier for readability.
;
; Intended to be started from AUTORUN.DAT and left on screen.
;
; Build: fasm k20font.asm k20font
; This file is part of Kolibri 2.0 (GPL-2.0, same as the repository).

use32
org 0x0

db 'MENUET01'               ; 8-byte signature
dd 0x01                     ; header version
dd _start                   ; entry point
dd _image_end               ; end of file image
dd _mem_end                 ; total memory to allocate
dd _mem_end                 ; stack top
dd 0x0                      ; program parameters
dd 0x0                      ; current directory path buffer

include '../../proc32.inc'
include '../../macros.inc'

_start:
        mcall   40, 7               ; redraw + key + button events

.redraw:
        mcall   12, 1
        mcall   0, <30, 780>, <30, 400>, 0x34FFFFFF, 0x00FFFFFF
        mcall   71, 1, title

        ; line 1: 6x9, CP857 bytes -> font1 (char_tr.mt)
        mcall   4, <20, 25>, 0x80000000, l1_hdr
        mcall   4, <20, 45>, 0x80000000, s_low
        mcall   4, <20, 60>, 0x80000000, s_up
        ; line 2: 8x16, CP857 bytes -> ansi2uni table -> fontUni
        mcall   4, <20, 110>, 0x80000000, l2_hdr
        mcall   4, <20, 130>, 0x90000000, s_low
        mcall   4, <20, 155>, 0x90000000, s_up
        ; line 3: 8x16, UTF-8 bytes -> fontUni directly
        mcall   4, <20, 210>, 0x80000000, l3_hdr
        mcall   4, <20, 230>, 0xB0000000, s_utf8

        mcall   12, 2

.still:
        mcall   10
        cmp     eax, 1
        je      .redraw
        cmp     eax, 3
        je      .exit
        jmp     .still

.exit:
        mcall   -1

; SF.4 text flags in ecx: bit31 = asciiz, bit28 = 8x16, bit29 with
; bit28 = UTF-8 (both clear = 6x9); bits24-26 = font multiplier - 1.
; (Same encoding as stock apps use: 0x90000000, 0xB0000000.)

title   db 'K20FONT - Turkish font check', 0
l1_hdr  db '1: 6x9 CP857 -> font1 (char_tr.mt)', 0
l2_hdr  db '2: 8x16 CP857 -> ansi2uni table + fontUni', 0
l3_hdr  db '3: 8x16 UTF-8 -> fontUni', 0

; Turkish alphabet, CP857 bytes:
;   c-ced 87  g-breve A7  i-dotless 8D  o-uml 94  s-ced 9F  u-uml 81
;   C-ced 80  G-breve A6  I-dotted 98  O-uml 99  S-ced 9E  U-uml 9A
s_low:
        db 'abc', 87h, 'defg', 0A7h, 'h', 8Dh, 'ijklmno', 94h, 'prst'
        db 9Fh, 'tu', 81h, 'vyz', 0
s_up:
        db 'ABC', 80h, 'DEFG', 0A6h, 'HI', 98h, 'JKLMNO', 99h, 'PRST'
        db 9Eh, 'TU', 9Ah, 'VYZ', 0

; "ğ ü ş ı ö ç Ğ Ü Ş İ Ö Ç" as UTF-8
s_utf8:
        db 0C4h, 9Fh, ' ', 0C3h, 0BCh, ' ', 0C5h, 9Fh, ' ', 0C4h, 0B1h, ' '
        db 0C3h, 0B6h, ' ', 0C3h, 0A7h, ' ', 0C4h, 9Eh, ' ', 0C3h, 9Ch, ' '
        db 0C5h, 9Eh, ' ', 0C4h, 0B0h, ' ', 0C3h, 96h, ' ', 0C3h, 87h, 0

align 4
_image_end:

align 16
_mem_end = $ + 0x1000
