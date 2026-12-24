// sdk unit .text 0x80195CA0-0x801960D0
// Virtual memory library: page table set-up and the MMU accessors. The MMU
// registers cannot be reached from C, so those bodies are MW `asm` functions.

#include <dolphin/os.h>

extern "C" {

typedef struct {
    u32 hi;
    u32 lo;
} PTE;

extern PTE* lbl_802979E8;
extern u32* lbl_802979EC;
extern u8* lbl_802979F0;
extern u32 lbl_802979FC;
extern u32 lbl_80297A00;

u32 fn_80195FC4(PTE* pte);
void fn_8019608C(u32 msr, u32 sdr1);
void fn_801960A4(void);

void fn_80195CA0(void) {
    u32 i;

    for (i = 0; i < 0x10000 / sizeof(PTE); i++) {
        lbl_802979E8[i].hi = 0;
        lbl_802979E8[i].lo = 0;
    }
    DCStoreRange(lbl_802979E8, 0x10000);
}

void fn_80195DDC(void) {
    u32 i;

    for (i = 0; i < 0x1000; i++) {
        lbl_802979F0[i] = 0;
    }
}

void fn_80195EB4(void) {
    u32 i;

    for (i = 0; i < 0x1000; i++) {
        lbl_802979EC[i] = 0;
    }
}

void fn_80195F2C(void (*callback)(u32 addr)) {
    u32 i;

    for (i = 0; i < 0x2000; i++) {
        if ((lbl_802979E8[i].hi & 0x80000000) && (lbl_802979E8[i].lo & 0x80)) {
            callback(fn_80195FC4(&lbl_802979E8[i]));
        }
    }
}

PTE* fn_80195FAC(u32 addr) {
    return (PTE*)(((addr >> 19) & 0x38) | ((u32)lbl_802979E8 | ((addr >> 6) & 0xFFC0)));
}

u32 fn_80195FC4(PTE* pte) {
    u32 offset = (u32)pte - (u32)lbl_802979E8;

    return 0x7E000000 | ((offset & 0x38) << 19) | ((offset << 6) & 0x3FF000);
}

asm void fn_80195FE0(void) {
    nofralloc
    li r3, 0
    tlbsync
    li r0, 8
    mtctr r0
loop:
    tlbie r3
    addi r3, r3, 0x1000
    tlbie r3
    addi r3, r3, 0x1000
    tlbie r3
    addi r3, r3, 0x1000
    tlbie r3
    addi r3, r3, 0x1000
    tlbie r3
    addi r3, r3, 0x1000
    tlbie r3
    addi r3, r3, 0x1000
    tlbie r3
    addi r3, r3, 0x1000
    tlbie r3
    addi r3, r3, 0x1000
    bdnz loop
    blr
}

// Points SR7 and SDR1 at the new page table (SDR1 is written with translation off).
asm void fn_80196038(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0
    stw r0, 0x14(r1)
    mfsr r0, 7
    mtsr 7, r3
    stw r0, lbl_802979FC
    mfmsr r3
    mfsdr1 r4
    lwz r0, lbl_802979E8
    clrlwi r5, r4, 16
    stw r4, lbl_80297A00
    rlwinm r0, r0, 0, 1, 15
    rlwinm r3, r3, 0, 28, 25
    add r4, r5, r0
    li r5, 0
    bl fn_8019608C
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8019608C(register u32 msr, register u32 sdr1) {
    nofralloc
    mtsrr1 r3
    lis r5, fn_801960A4@ha
    addi r5, r5, fn_801960A4@l
    clrlwi r5, r5, 1
    mtsrr0 r5
    rfi
}

// Runs with translation off; rfi back to the last instruction turns it on again.
asm void fn_801960A4(void) {
    nofralloc
    sync
    mtsdr1 r4
    sync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r5, (fn_801960A4 + 0x28)@ha
    addi r5, r5, (fn_801960A4 + 0x28)@l
    mtsrr0 r5
    rfi
    nop
}
}
