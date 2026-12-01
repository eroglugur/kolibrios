; K20INSTALL - Kolibri 2.0 in-system installer (own use).
;
; Clones one whole disk onto another through SF.81 (kernel-dev fork
; extension), so a running live disk can install itself to the
; internal HDD without a host computer.
;
;   K20INSTALL              interactive: list disks, [Kopyala] clones
;                           disk 0 to the last disk
;   K20INSTALL <src> <dst>  auto mode (AUTORUN-friendly): clone disk
;                           <src> to <dst>, write K20RES.TXT with the
;                           result to the source system partition
;
; SF.81 interface (kernel-dev only, see kernel/trunk/blkdev/rawdisk.inc):
;   eax=81 ebx=0                          -> eax = disk count
;   eax=81 ebx=1 ecx=idx edx=buf          -> name[8], ssize, capacity dq
;   eax=81 ebx=2 edx=params               -> read sectors
;   eax=81 ebx=3 edx=params esi='K2IN'    -> write sectors
;   params: disk dd, lba_lo dd, lba_hi dd, count dd, buffer dd
;
; Turkish strings are CP857 bytes for the tr_TR kernel build.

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

CHUNK            = 128           ; sectors per step (SF.81 limit)
RAWDISK_WRITE_MAGIC = 0x4E49324B ; 'K2IN'
MAX_DISKS        = 8

START:
        mcall   40, 7                    ; redraw + key + button
        call    parse_args
        call    collect_disks
        call    plan_copy
        cmp     byte [auto_mode], 1
        je      auto_go
still:
        mcall   10                       ; wait for event
        cmp     eax, 1
        je      .redraw
        cmp     eax, 2
        je      .key
        cmp     eax, 3
        je      .button
        jmp     still
.redraw:
        mcall   12, 1
        call    create_window
        call    draw_all
        mcall   12, 2
        jmp     still
.key:
        mcall   2
        jmp     still
.button:
        mcall   17
        cmp     ah, 1
        je      exit
        cmp     ah, 10
        jne     still
        cmp     byte [copy_started], 0
        jne     still
        call    do_copy
        jmp     still
exit:
        mcall   -1

auto_go:
        mcall   12, 1
        call    create_window
        call    draw_all
        mcall   12, 2
        cmp     dword [plan_error], 0
        jne     still                    ; show the error, do nothing
        call    do_copy
        jmp     still

create_window:
        mcall   0, 60 shl 16 + 600, 60 shl 16 + 400, 0x34FFFFFF
        mcall   71, 1, wtitle
        ret

; ----------------------------------------------------------- args
parse_args:
        mov     byte [auto_mode], 0
        xor     ecx, ecx
.scan:
        mov     al, [params+ecx]
        test    al, al
        jz      .done
        cmp     al, '0'
        jb      .next
        cmp     al, '9'
        ja      .next
        ; al is a digit: try "<d> <d>", then "<dd>" (AUTORUN splits
        ; quoted params on spaces, so "0 1" arrives broken - the
        ; pair form "01" is the one AUTORUN can deliver)
        cmp     byte [params+ecx+1], ' '
        jne     .try_pair
        cmp     byte [params+ecx+2], '0'
        jb      .try_pair
        cmp     byte [params+ecx+2], '9'
        ja      .try_pair
        movzx   eax, byte [params+ecx]
        sub     eax, '0'
        mov     [src_idx], eax
        movzx   eax, byte [params+ecx+2]
        sub     eax, '0'
        mov     [dst_idx], eax
        mov     byte [auto_mode], 1
        ret
.try_pair:
        cmp     byte [params+ecx+1], '0'
        jb      .next
        cmp     byte [params+ecx+1], '9'
        ja      .next
        movzx   eax, byte [params+ecx]
        sub     eax, '0'
        mov     [src_idx], eax
        movzx   eax, byte [params+ecx+1]
        sub     eax, '0'
        mov     [dst_idx], eax
        mov     byte [auto_mode], 1
        ret
.next:
        inc     ecx
        cmp     ecx, 250
        jb      .scan
.done:
        ret

; ----------------------------------------------------------- disks
; Enumerate SF.81 disks but keep only hard disks: disk_list starts
; with the ramdisk 'rd' (kernel index 0), so raw indices would make
; "0 1" clone the RAM disk onto the boot HDD. Each stored record is
; 28 bytes: kernel index dd + the 24-byte SF.81.1 info. src/dst
; indices in the app refer to THIS filtered list.
collect_disks:
        mcall   81, 0
        test    eax, eax
        jz      .done
        cmp     eax, 15
        jbe     @f
        mov     eax, 15
@@:
        mov     ecx, eax                 ; kernel indices to scan
        xor     esi, esi                 ; kernel index
        xor     edi, edi                 ; stored count
.loop:
        push    ecx
        mov     edx, info24
        mcall   81, 1, esi, edx
        pop     ecx
        test    eax, eax
        jnz     .skip
        cmp     byte [info24], 'h'       ; hd* only
        jne     .skip
        push    esi ecx edi
        mov     eax, edi
        imul    eax, eax, 28
        add     eax, disk_infos
        mov     [eax], esi               ; kernel index
        mov     ebx, eax
        mov     esi, info24
        lea     edi, [ebx+4]
        mov     ecx, 24/4
        rep     movsd
        pop     edi ecx esi
        inc     edi
.skip:
        inc     esi
        loop    .loop
        mov     [disk_count], edi
.done:
        ret

; ----------------------------------------------------------- plan
plan_copy:
        cmp     dword [disk_count], 2
        jae     @f
        mov     dword [plan_error], pe_few
        ret
@@:
        cmp     byte [auto_mode], 1
        je      @f
        mov     dword [src_idx], 0
        mov     eax, [disk_count]
        dec     eax
        mov     [dst_idx], eax
@@:
        mov     eax, [src_idx]
        cmp     eax, [disk_count]
        jb      @f
        mov     dword [plan_error], pe_src
        ret
@@:
        mov     eax, [dst_idx]
        cmp     eax, [disk_count]
        jb      @f
        mov     dword [plan_error], pe_dst
        ret
@@:
        mov     eax, [src_idx]
        cmp     eax, [dst_idx]
        jne     @f
        mov     dword [plan_error], pe_same
        ret
@@:
        ; copy length = min(src_cap, dst_cap) sectors, 64-bit compare
        mov     esi, [src_idx]
        imul    esi, esi, 28
        add     esi, disk_infos
        mov     edi, [dst_idx]
        imul    edi, edi, 28
        add     edi, disk_infos
        mov     eax, [esi+16]
        mov     edx, [esi+20]
        cmp     edx, [edi+20]
        jb      .src_smaller
        ja      .dst_smaller
        cmp     eax, [edi+16]
        jbe     .src_smaller
.dst_smaller:
        mov     eax, [edi+16]
        mov     edx, [edi+20]
        jmp     @f
.src_smaller:
        mov     byte [truncated], 1
@@:
        mov     dword [copy_sectors], eax
        mov     dword [copy_sectors+4], edx
        ret

; ----------------------------------------------------------- copy
do_copy:
        mov     byte [copy_started], 1
        ; self-copy guard: src and dst must differ (plan enforces it,
        ; but do_copy can be reached with defaults from bisections)
        mov     eax, [src_idx]
        cmp     eax, [dst_idx]
        jne     @f
        mov     dword [fail_code], 104
        mov     byte [copy_failed], 1
        mov     byte [copy_done], 1
        call    build_result_fail
        call    save_result
        mcall   13, 20 shl 16 + 560, 340 shl 16 + 16, 0x00FFFFFF
        mcall   4, 20 shl 16 + 344, 0x90C00000, t_same
        ret
@@:

        ; save source sector 0 for the final verify
        mov     dword [io_count], 1
        mov     dword [io_buffer], save0
        mov     dword [io_lba_lo], 0
        mov     dword [io_lba_hi], 0
        mov     eax, [src_idx]
        imul    eax, eax, 28
        mov     eax, dword [disk_infos + eax]
        mov     [io_disk], eax
        mcall   81, 2, 0, io_params
        test    eax, eax
        jnz     copy_fail_read0
        mov     dword [cur_lba], 0
        mov     dword [cur_lba+4], 0
.copy_loop:
        ; remaining = copy_sectors - cur_lba (64-bit)
        mov     eax, dword [copy_sectors]
        sub     eax, dword [cur_lba]
        mov     edx, dword [copy_sectors+4]
        sbb     edx, dword [cur_lba+4]
        mov     ecx, eax
        or      ecx, edx
        jz      .done_copy
        cmp     eax, CHUNK
        jbe     @f
        mov     eax, CHUNK
@@:
        mov     [io_count], eax
        mov     dword [io_buffer], chunk
        mov     eax, dword [cur_lba]
        mov     [io_lba_lo], eax
        mov     eax, dword [cur_lba+4]
        mov     [io_lba_hi], eax
        mov     eax, [src_idx]
        imul    eax, eax, 28
        mov     eax, dword [disk_infos + eax]
        mov     [io_disk], eax
        mcall   81, 2, 0, io_params
        test    eax, eax
        jnz     copy_fail_read
        mov     eax, [dst_idx]
        imul    eax, eax, 28
        mov     eax, dword [disk_infos + eax]
        mov     [io_disk], eax
        mcall   81, 3, 0, io_params, RAWDISK_WRITE_MAGIC
        test    eax, eax
        jnz     copy_fail_write
        mov     eax, [io_count]
        add     dword [cur_lba], eax
        adc     dword [cur_lba+4], 0
        inc     dword [step_counter]
        jmp     .copy_loop
.done_copy:
        mcall   81, 4                   ; flush all disk caches
        call    verify_dst
        mov     byte [copy_done], 1
        cmp     byte [verify_ok], 1
        je      .good
        call    build_result_fail
        call    save_result
        mcall   13, 20 shl 16 + 560, 340 shl 16 + 16, 0x00FFFFFF
        mcall   4, 20 shl 16 + 344, 0x90C00000, t_vfail
        ret
.good:
        call    build_result_ok
        call    save_result
        mcall   13, 20 shl 16 + 560, 340 shl 16 + 16, 0x00FFFFFF
        mcall   4, 20 shl 16 + 344, 0x9000A000, t_done
        ret

verify_dst:
        mov     dword [io_count], 1
        mov     dword [io_buffer], chunk
        mov     dword [io_lba_lo], 0
        mov     dword [io_lba_hi], 0
        mov     eax, [dst_idx]
        imul    eax, eax, 28
        mov     eax, dword [disk_infos + eax]
        mov     [io_disk], eax
        mcall   81, 2, 0, io_params
        test    eax, eax
        jnz     verify_bad
        mov     esi, save0
        mov     edi, chunk
        mov     ecx, 512/4
        repe    cmpsd
        jne     verify_bad
        cmp     word [chunk+510], 0xAA55
        jne     verify_bad
        mov     byte [verify_ok], 1
        ret
verify_bad:
        mov     byte [verify_ok], 0
        ret

copy_fail_read0:
        mov     dword [fail_code], 101
        jmp     copy_fail_common
copy_fail_read:
        mov     dword [fail_code], 102
        jmp     copy_fail_common
copy_fail_write:
        mov     dword [fail_code], 103
copy_fail_common:
        mov     byte [copy_done], 1
        call    build_result_fail
        call    save_result
        mcall   13, 20 shl 16 + 560, 340 shl 16 + 16, 0x00FFFFFF
        mcall   4, 20 shl 16 + 344, 0x90C00000, t_fail
        ret

; --------------------------------------------------- result file
build_result_ok:
        mov     edi, result_txt
        mov     esi, res_ok
        call    copy_strz
        mov     eax, dword [copy_sectors]
        call    itoa_append
        mov     byte [edi], 0
        mov     eax, edi
        sub     eax, result_txt
        mov     [result_len], eax
        ret

build_result_fail:
        mov     edi, result_txt
        mov     esi, res_fail
        call    copy_strz
        mov     eax, [fail_code]
        call    itoa_append
        mov     al, ' '
        stosb
        mov     eax, dword [cur_lba]
        call    itoa_append
        mov     byte [edi], 0
        mov     eax, edi
        sub     eax, result_txt
        mov     [result_len], eax
        ret

; SF.70.2: create/rewrite K20RES.TXT on the source system partition
save_result:
        mov     dword [sf70], 2
        mov     dword [sf70+4], 0
        mov     dword [sf70+8], 0
        mov     dword [sf70+12], 0
        mov     eax, [result_len]
        mov     [sf70+16], eax
        mcall   70, sf70
        ret

; ----------------------------------------------------------- draw
draw_all:
        mcall   4, 20 shl 16 + 24, 0x90000000, t_header
        mcall   4, 20 shl 16 + 44, 0x90000000, t_mode
        mcall   4, 20 shl 16 + 62, 0x90000000, t_disks
        ; disk list
        mov     ecx, [disk_count]
        test    ecx, ecx
        jz      .list_done
        xor     esi, esi
        mov     ebx, 20 shl 16 + 82
.list:
        push    ecx ebx
        mov     edi, line_buf
        mov     eax, esi
        call    itoa_append
        mov     al, ' '
        stosb
        mov     al, ':'
        stosb
        mov     al, ' '
        stosb
        mov     edx, esi
        imul    edx, edx, 28
        add     edx, disk_infos
        push    edx
        mov     esi, edx
        add     esi, 4
        mov     ecx, 8
.name:
        lodsb
        test    al, al
        jz      .name_done
        stosb
        loop    .name
.name_done:
        pop     edx
        mov     al, ' '
        stosb
        mov     al, '('
        stosb
        ; capacity in MB = sectors / 2048
        mov     eax, [edx+16]
        shr     eax, 11
        call    itoa_append
        mov     al, 'M'
        stosb
        mov     al, 'B'
        stosb
        mov     al, ')'
        stosb
        xor     eax, eax
        stosb
        mcall   4, , 0x90000000, line_buf
        pop     ebx ecx
        add     ebx, 16                 ; next line: y += 16
        inc     esi
        dec     ecx
        jnz     .list
.list_done:
        cmp     dword [plan_error], 0
        je      .no_err
        mcall   4, 20 shl 16 + 260, 0x90C00000, [plan_error]
        ret
.no_err:
        cmp     dword [disk_count], 2
        jb      .no_button
        cmp     byte [copy_started], 0
        jne     .no_button
        ; mark source/target lines with a hint
        mcall   4, 20 shl 16 + 240, 0x90000000, t_plan
        mcall   8, 20 shl 16 + 170, 280 shl 16 + 26, 10, 0x00C0A0FF
        mcall   4, 28 shl 16 + 287, 0x90000000, t_button
.no_button:
        ret

draw_progress_text:
        mcall   13, 20 shl 16 + 560, 320 shl 16 + 16, 0x00FFFFFF
        mov     edi, line_buf
        mov     esi, t_prog
        call    copy_strz
        mov     eax, dword [cur_lba]
        call    itoa_append
        mov     al, ' '
        stosb
        mov     al, '/'
        stosb
        mov     al, ' '
        stosb
        mov     eax, dword [copy_sectors]
        call    itoa_append
        xor     eax, eax
        stosb
        mcall   4, 20 shl 16 + 324, 0x90000000, line_buf
        ret

; ----------------------------------------------------------- helpers
copy_strz:                       ; esi -> src asciiz, edi -> dst
@@:
        lodsb
        test    al, al
        jz      @f
        stosb
        jmp     @b
@@:
        ret

itoa_append:                     ; eax = number, edi -> dst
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

; ----------------------------------------------------------- data
wtitle   db 'K20INSTALL - Kolibri 2.0 Kurulumu', 0
t_header db 'Kolibri 2.0 kurulumu: kaynak diskten hedef diske tam kopya', 0
t_mode   db 'Otomatik: K20INSTALL <kaynak> <hedef>  (orn: K20INSTALL 0 1)', 0
t_disks  db 'Diskler:', 0
t_plan   db 'Plan: kaynak disk 0 -> hedef son disk. Asagidaki dugme hedef', 0
t_button db 'KOPYALA - hedef disk uzerine yaz!', 0
t_prog   db 'Sektor: ', 0
t_done   db 'TAMAM - dogrulandi, hedef disk baslatilabilir', 0
t_vfail  db 'HATA - dogrulama basarisiz (sektor 0 farkli)', 0
t_fail   db 'HATA - kopyalama kesildi (okuma/yazma hatasi)', 0
pe_few   db 'En az iki disk gerekli', 0
pe_src   db 'Kaynak disk numarasi gecersiz', 0
pe_dst   db 'Hedef disk numarasi gecersiz', 0
pe_same  db 'Kaynak ve hedef ayni disk olamaz', 0
t_same  db 'HATA - kaynak ve hedef ayni disk', 0
res_ok   db 'OK ', 0
res_fail db 'FAIL ', 0

align 4
auto_mode    db 0
copy_started db 0
copy_failed  db 0
copy_done    db 0
verify_ok    db 0
truncated    db 0
disk_count   dd 0
src_idx      dd 0
dst_idx      dd 0
cur_lba      dq 0
copy_sectors dq 0
step_counter dd 0
fail_code    dd 0
plan_error   dd 0
result_len   dd 0

io_params:
io_disk    dd 0
io_lba_lo  dd 0
io_lba_hi  dd 0
io_count   dd 0
io_buffer  dd 0

sf70:
           dd 2, 0, 0, 0, result_txt
.path      db '/HD0/1/K20RES.TXT', 0

I_END:
params      rb 256
cur_dir     rb 4096
disk_infos  rb MAX_DISKS*28
info24      rb 24
chunk       rb CHUNK*512
save0       rb 512
line_buf    rb 128
result_txt  rb 64
            rb 0x4000
STACKTOP:
MEM = STACKTOP
