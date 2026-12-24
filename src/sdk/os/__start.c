// Dolphin SDK: __start.c and __ppc_eabi_init.c (.init 0x800052E4..0x8000558C).
// Source: doldecomp/dolsdk2004 and doldecomp/mkdd (CC0). The entry point, the
// register setup and the cache loop have no C form and are `asm` as in the SDK.

// <dolphin/os/init/__start.h> is not included: its Debug_BBA variable would add
// data that this image does not have.
#include "types.h"

#define PAD3_BUTTON_ADDR 0x800030E4
#define OS_RESET_RESTART 0
#define EXCEPTIONMASK_ADDR 0x80000044
#define BOOTINFO2_ADDR 0x800000F4
#define OS_BI2_DEBUGFLAG_OFFSET 0xC
#define ARENAHI_ADDR 0x80000034
#define DEBUGFLAG_ADDR 0x800030E8
#define DVD_DEVICECODE_ADDR 0x800030E6
#define MSR_FP 0x2000

u16 Pad3Button : PAD3_BUTTON_ADDR;

extern void InitMetroTRK(void);
extern void* memset(void* dst, int value, u32 n);
extern int main(int argc, char* argv[]);
extern void exit(int);
extern void __init_user(void);
extern void OSInit(void);
extern void DBInit(void);
extern void OSResetSystem(BOOL reset, u32 resetCode, BOOL forceMenu);
extern void __OSCacheInit(void);
extern void __OSPSInit(void);

__declspec(section ".init") extern void __start(void);
__declspec(section ".init") static void __init_registers(void);
__declspec(section ".init") static void __init_data(void);
__declspec(section ".init") extern void __init_hardware(void);
__declspec(section ".init") extern void __flush_cache(void* address, unsigned int size);
__declspec(section ".init") extern char _stack_addr[];
__declspec(section ".init") extern char _SDA_BASE_[];
__declspec(section ".init") extern char _SDA2_BASE_[];

typedef struct __rom_copy_info {
    char* rom;
    char* addr;
    u32 size;
} __rom_copy_info;

typedef struct __bss_init_info {
    char* addr;
    u32 size;
} __bss_init_info;

__declspec(section ".init") extern __rom_copy_info _rom_copy_info[];
__declspec(section ".init") extern __bss_init_info _bss_init_info[];
extern void* memcpy(void* dst, const void* src, u32 n);

// Restarts the console when the debug pad holds the reset combination.
__declspec(section ".init") static void __check_pad3(void) {
    if ((Pad3Button & 0xEEF) == 0xEEF) {
        OSResetSystem(OS_RESET_RESTART, 0, FALSE);
    }
}

// clang-format off
__declspec(section ".init") __declspec(weak) asm void __start(void)
{
    nofralloc
    bl      __init_registers
    bl      __init_hardware
    li      r0, -1
    stwu    r1, -8(r1)
    stw     r0, 4(r1)
    stw     r0, 0(r1)
    bl      __init_data
    li      r0, 0
    lis     r6, EXCEPTIONMASK_ADDR@ha
    addi    r6, r6, EXCEPTIONMASK_ADDR@l
    stw     r0, 0(r6)
    lis     r6, BOOTINFO2_ADDR@ha
    addi    r6, r6, BOOTINFO2_ADDR@l
    lwz     r6, 0(r6)
    cmplwi  r6, 0
    beq     _no_bi2
    lwz     r7, OS_BI2_DEBUGFLAG_OFFSET(r6)
    b       _check_debug
_no_bi2:
    lis     r5, ARENAHI_ADDR@ha
    addi    r5, r5, ARENAHI_ADDR@l
    lwz     r5, 0(r5)
    cmplwi  r5, 0
    beq     _args
    lis     r7, DEBUGFLAG_ADDR@ha
    addi    r7, r7, DEBUGFLAG_ADDR@l
    lwz     r7, 0(r7)
_check_debug:
    li      r5, 0
    cmplwi  r7, 2
    beq     _start_trk
    cmplwi  r7, 3
    bne     _args
    li      r5, 1
_start_trk:
    lis     r6, InitMetroTRK@ha
    addi    r6, r6, InitMetroTRK@l
    mtlr    r6
    blrl
_args:
    lis     r6, BOOTINFO2_ADDR@ha
    addi    r6, r6, BOOTINFO2_ADDR@l
    lwz     r5, 0(r6)
    cmplwi  r5, 0
    beq+    _no_args
    lwz     r6, 8(r5)
    cmplwi  r6, 0
    beq+    _no_args
    add     r6, r5, r6
    lwz     r14, 0(r6)
    cmplwi  r14, 0
    beq     _no_args
    addi    r15, r6, 4
    mtctr   r14
_next_arg:
    addi    r6, r6, 4
    lwz     r7, 0(r6)
    add     r7, r7, r5
    stw     r7, 0(r6)
    bdnz    _next_arg
    lis     r5, ARENAHI_ADDR@ha
    addi    r5, r5, ARENAHI_ADDR@l
    clrrwi  r7, r15, 5
    stw     r7, 0(r5)
    b       _init
_no_args:
    li      r14, 0
    li      r15, 0
_init:
    bl      DBInit
    bl      OSInit
    lis     r4, DVD_DEVICECODE_ADDR@ha
    addi    r4, r4, DVD_DEVICECODE_ADDR@l
    lhz     r3, 0(r4)
    andi.   r5, r3, 0x8000
    beq     _check_pad
    andi.   r3, r3, 0x7FFF
    cmplwi  r3, 1
    bne     _run
_check_pad:
    bl      __check_pad3
_run:
    bl      __init_user
    mr      r3, r14
    mr      r4, r15
    bl      main
    b       exit
}

__declspec(section ".init") static asm void __init_registers(void)
{
    nofralloc
    lis     r1, _stack_addr@h
    ori     r1, r1, _stack_addr@l
    lis     r2, _SDA2_BASE_@h
    ori     r2, r2, _SDA2_BASE_@l
    lis     r13, _SDA_BASE_@h
    ori     r13, r13, _SDA_BASE_@l
    blr
}
// clang-format on

__declspec(section ".init") inline static void __copy_rom_section(void* dst, const void* src, u32 size) {
    if (size && dst != src) {
        memcpy(dst, src, size);
        __flush_cache(dst, size);
    }
}

__declspec(section ".init") inline static void __init_bss_section(void* dst, u32 size) {
    if (size) {
        memset(dst, 0, size);
    }
}

__declspec(section ".init") static void __init_data(void) {
    __rom_copy_info* dci;
    __bss_init_info* bii;

    dci = _rom_copy_info;
    while (TRUE) {
        if (dci->size == 0) break;
        __copy_rom_section(dci->addr, dci->rom, dci->size);
        dci++;
    }

    bii = _bss_init_info;
    while (TRUE) {
        if (bii->size == 0) break;
        __init_bss_section(bii->addr, bii->size);
        bii++;
    }
}

// clang-format off
__declspec(section ".init") asm void __init_hardware(void)
{
    nofralloc
    mfmsr   r0
    ori     r0, r0, MSR_FP
    mtmsr   r0
    mflr    r31
    bl      __OSPSInit
    bl      __OSCacheInit
    mtlr    r31
    blr
}

__declspec(section ".init") asm void __flush_cache(register void* address, register unsigned int size)
{
    nofralloc
    lis     r5, 0xFFFF
    ori     r5, r5, 0xFFF1
    and     r5, r5, address
    subf    r3, r5, address
    add     size, size, r3
_line:
    dcbst   0, r5
    sync
    icbi    0, r5
    addic   r5, r5, 8
    subic.  size, size, 8
    bge     _line
    isync
    blr
}
// clang-format on
