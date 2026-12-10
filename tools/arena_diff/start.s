# Linux/PPC entry point, the three system calls the harness needs, and the
# CodeWarrior register save/restore helpers.

    .text
    .global _start
_start:
    lwz     3, 0(1)             # argc
    addi    4, 1, 4             # argv
    clrrwi  1, 1, 4
    li      0, 0
    stwu    0, -64(1)
    bl      main
    li      0, 1                # exit
    sc

    .global sys_exit
sys_exit:
    li      0, 1
    sc

    .global sys_write
sys_write:
    li      0, 4
    sc
    blr

# void* sys_mmap(address, size): anonymous, private, fixed, read/write
    .global sys_mmap
sys_mmap:
    li      5, 3                # PROT_READ | PROT_WRITE
    li      6, 0x32             # MAP_PRIVATE | MAP_FIXED | MAP_ANONYMOUS
    li      7, -1
    li      8, 0
    li      0, 90               # mmap
    sc
    blr

.macro save from
    .global _savegpr_\from
_savegpr_\from:
    stw     \from, -4*(32-\from)(11)
.endm
.macro restore from
    .global _restgpr_\from
_restgpr_\from:
    lwz     \from, -4*(32-\from)(11)
.endm

    save 14
    save 15
    save 16
    save 17
    save 18
    save 19
    save 20
    save 21
    save 22
    save 23
    save 24
    save 25
    save 26
    save 27
    save 28
    save 29
    save 30
    save 31
    blr

    restore 14
    restore 15
    restore 16
    restore 17
    restore 18
    restore 19
    restore 20
    restore 21
    restore 22
    restore 23
    restore 24
    restore 25
    restore 26
    restore 27
    restore 28
    restore 29
    restore 30
    restore 31
    blr
