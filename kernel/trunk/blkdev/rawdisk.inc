; SF.81 - raw disk access for the Kolibri 2.0 self-installer.
;
; Own-use kernel extension (kernel-dev fork): upstream deliberately
; has no app-facing raw sector API, so an in-system installer cannot
; exist. This syscall exposes whole-disk sector I/O through the
; regular cache machinery (fs_read64_app/fs_write64_app over a
; synthetic whole-disk PARTITION), letting K20INSTALL clone the
; running boot disk onto another disk without a host computer.
;
; Subfunctions (ebx):
;   0: count disks
;        out: eax = number of disks in disk_list
;   1: disk info
;        in: ecx = disk index, edx -> 24-byte user buffer
;        out: eax = 0 ok / -1 bad index; buffer filled:
;            +0  name, 8 bytes asciiz ('hd0', 'rd', ...)
;            +8  sector size, dd
;            +12 capacity in sectors, dq
;            +20 media flags (DISK_MEDIA_*), dd
;   2: read sectors
;        in: edx -> param block {disk dd, lba_lo dd, lba_hi dd,
;            count dd, buffer dd}, count <= 128
;        out: eax = error code (0 = ok), ecx = sectors transferred
;   3: write sectors
;        same as 2, but esi must hold 'K2IN' magic, guarding disks
;        against a stray write call
;
; Conventions of the reused internals (see blkdev/disk*.inc):
;   mutex_lock/unlock: ecx = mutex; disk_dereference: esi = DISK;
;   disk_sync: esi = DISK; fs_*64_app: ebp -> PARTITION, eax:edx =
;   sector, ecx = count, ebx = buffer.

; 'K2IN'
RAWDISK_WRITE_MAGIC = 0x4E49324B

uglobal
; last error of the whole-disk service, for diagnostics:
; 1 = bad disk index, 2 = sector count over the 128 limit,
; 3 = write without the magic
rawdisk_last_error dd ?
rawdisk_numsec    dd ?
rawdisk_flush_list rd 15
endg

syscall_rawdisk:
        cmp     ebx, 4
        ja      .bad_subfn
        jmp     dword [.table + ebx*4]
align 4
.table:
        dd      .count
        dd      .info
        dd      .read
        dd      .write
        dd      .flush

; ------------------------------------------------ count
.count:
        mov     ecx, disk_list_mutex
        call    mutex_lock
        xor     eax, eax
        mov     esi, disk_list
.scan:
        mov     esi, [esi+DISK.Next]
        cmp     esi, disk_list
        jz      .scan_done
        inc     eax
        jmp     .scan
.scan_done:
        push    eax
        mov     ecx, disk_list_mutex
        call    mutex_unlock
        pop     eax
        mov     [esp + SYSCALL_STACK.eax], eax
        ret

; ------------------------------------------------ info
.info:
        call    rawdisk_get_disk
        jc      .not_found
        push    esi                     ; DISK
        push    edx                     ; user buffer
        mov     eax, [esi+DISK.MediaInfo.SectorSize]
        mov     [edx+8], eax
        mov     eax, dword [esi+DISK.MediaInfo.Capacity]
        mov     [edx+12], eax
        mov     eax, dword [esi+DISK.MediaInfo.Capacity+4]
        mov     [edx+16], eax
        mov     eax, [esi+DISK.MediaInfo.Flags]
        mov     [edx+20], eax
        mov     esi, [esi+DISK.Name]
        call    rawdisk_copy_name       ; clobbers edx
        pop     edx
        pop     esi                     ; DISK
        call    disk_dereference
        xor     eax, eax
        mov     [esp + SYSCALL_STACK.eax], eax
        ret

  ; ------------------------------------------------ read / write
; Route through fs_read64_app/fs_write64_app with a synthetic
; whole-disk PARTITION: this is the same cache+driver path the real
; filesystems use, so it performs actual I/O. (The earlier spin in
; this path was the disk_list_mutex leak in rawdisk_get_disk, since
; fixed - the direct disk_call_driver route returns fake success.)
.read:
        test    edx, edx
        jz      .bad_ptr
        mov     edi, fs_read64_app
        jmp     @f
.write:
        cmp     esi, RAWDISK_WRITE_MAGIC
        jne     .bad_magic
        test    edx, edx
        jz      .bad_ptr
        mov     edi, fs_write64_app
@@:
        push    ebp
        push    esi
        push    edi
        sub     esp, sizeof.PARTITION   ; synthetic PARTITION
        mov     ecx, [edx]              ; disk index
        call    rawdisk_get_disk        ; esi = DISK
        jc      .io_not_found
        mov     [esp+PARTITION.Disk], esi
        mov     dword [esp+PARTITION.FirstSector], 0
        mov     dword [esp+PARTITION.FirstSector+4], 0
        mov     eax, dword [esi+DISK.MediaInfo.Capacity]
        mov     dword [esp+PARTITION.Length], eax
        mov     eax, dword [esi+DISK.MediaInfo.Capacity+4]
        mov     dword [esp+PARTITION.Length+4], eax
        mov     ebp, esp
        mov     ebx, [edx+16]           ; buffer
        mov     ecx, [edx+12]           ; count
        cmp     ecx, 128
        ja      .io_too_big
        mov     eax, [edx+4]            ; lba_lo
        mov     edx, [edx+8]            ; lba_hi
        call    edi                     ; eax = error, ecx = done
        push    eax
        push    ecx
        call    disk_sync               ; keep the cache empty: the
                                        ; write-back cache otherwise
                                        ; spins in eviction once full
        call    disk_dereference
        pop     ecx
        pop     eax
        add     esp, sizeof.PARTITION
        pop     edi
        pop     esi
        pop     ebp
        mov     [esp + SYSCALL_STACK.eax], eax
        mov     [esp + SYSCALL_STACK.ecx], ecx
        ret

.io_not_found:
        add     esp, sizeof.PARTITION
        pop     edi
        pop     esi
        pop     ebp
        jmp     .not_found

.io_too_big:
        mov     [rawdisk_last_error], 2
        add     esp, sizeof.PARTITION
        pop     edi
        pop     esi
        pop     ebp
        mov     eax, -2
        mov     [esp + SYSCALL_STACK.eax], eax
        xor     ecx, ecx
        mov     [esp + SYSCALL_STACK.ecx], ecx
        ret

.not_found:
        mov     [rawdisk_last_error], 1
        mov     eax, -1
        mov     [esp + SYSCALL_STACK.eax], eax
        xor     ecx, ecx
        mov     [esp + SYSCALL_STACK.ecx], ecx
        ret

.bad_magic:
        mov     [rawdisk_last_error], 3
        mov     eax, -3
        mov     [esp + SYSCALL_STACK.eax], eax
        xor     ecx, ecx
        mov     [esp + SYSCALL_STACK.ecx], ecx
        ret

.flush:
        ; snapshot disk pointers under the lock, then sync each one
        ; without holding it (disk_sync can be slow)
        mov     ecx, disk_list_mutex
        call    mutex_lock
        mov     esi, disk_list
        mov     edi, rawdisk_flush_list
        xor     edx, edx               ; count
.snap:
        mov     esi, [esi+DISK.Next]
        cmp     esi, disk_list
        jz      .snap_done
        inc     [esi+DISK.RefCount]
        mov     [edi], esi
        add     edi, 4
        inc     edx
        cmp     edx, 15
        jb      .snap
.snap_done:
        push    edx
        mov     ecx, disk_list_mutex
        call    mutex_unlock
        pop     edx
        xor     edi, edi                ; position
.sync_each:
        test    edx, edx
        jz      .sync_done
        mov     esi, dword [rawdisk_flush_list + edi*4]
        call    disk_sync
        call    disk_dereference
        inc     edi
        dec     edx
        jmp     .sync_each
.sync_done:
        xor     eax, eax
        mov     [esp + SYSCALL_STACK.eax], eax
        ret

.bad_ptr:
.bad_subfn:
        mov     eax, -1
        mov     [esp + SYSCALL_STACK.eax], eax
        xor     ecx, ecx
        mov     [esp + SYSCALL_STACK.ecx], ecx
        ret

; rawdisk_get_disk: locate a disk by index and take a reference.
; in: ecx = index; out: esi = DISK, CF set if there is no such disk.
; ALWAYS unlocks disk_list_mutex before returning - a leaked lock
; here hangs every later disk_list user (found the hard way).
rawdisk_get_disk:
        push    ecx
        mov     ecx, disk_list_mutex
        call    mutex_lock
        pop     ecx
        mov     esi, disk_list
.scan:
        mov     esi, [esi+DISK.Next]
        cmp     esi, disk_list
        jz      .absent
        sub     ecx, 1
        jnc     .scan
        push    ecx
        mov     ecx, disk_list_mutex
        call    mutex_unlock
        pop     ecx
        inc     [esi+DISK.RefCount]
        clc
        ret
.absent:
        push    ecx
        mov     ecx, disk_list_mutex
        call    mutex_unlock
        pop     ecx
        stc
        ret

; rawdisk_copy_name: copy a kernel asciiz string to a user buffer,
; at most 7 chars + terminator.
; in: esi -> source name, edx -> 8-byte user buffer
rawdisk_copy_name:
        push    eax
        mov     ah, 7
@@:
        lodsb
        test    al, al
        jz      .done
        mov     [edx], al
        inc     edx
        dec     ah
        jnz     @b
.done:
        mov     byte [edx], 0
        pop     eax
        ret
