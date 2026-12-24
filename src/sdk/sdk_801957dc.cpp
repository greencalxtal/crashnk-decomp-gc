// sdk unit .text 0x801957DC-0x80195C74
// Virtual memory library (ARAM-backed paging): arena tables, page table entries,
// reverse map (physical page -> virtual address) and dirty flags.

#include <dolphin/os.h>

extern "C" {

typedef struct {
    u32 hi;
    u32 lo;
} PTE;

extern u32* lbl_802979D8;
extern PTE* lbl_802979E8;
extern u32* lbl_802979EC;
extern u8* lbl_802979F0;
extern void (*lbl_802979F4)(u32 addr);
extern s32 lbl_802979F8;

void fn_80195BD0(void (*callback)(u32 addr));
void fn_80195BD8(void);
void fn_80195C14(void);
void fn_80195C44(void);
void fn_80195CA0(void);
void fn_80195DDC(void);
void fn_80195EB4(void);
PTE* fn_80195FAC(u32 addr);
void fn_80195FE0(void);
void fn_80196038(void);
void fn_801960D4(void);
void fn_80196590(void);
void fn_80196620(void);
void fn_80195B40(u32 addr);
void fn_80195B8C(u32 index, u32 value);
void fn_80195BA8(u32 index, s32 dirty);

void fn_801957DC(void) {
    u32 i;

    lbl_802979D8 = (u32*)OSGetArenaLo();
    OSSetArenaLo((u8*)lbl_802979D8 + 0x4000);
    for (i = 0; i < 0x1000; i++) {
        lbl_802979D8[i] = 0;
    }
}

void fn_8019587C(void (*callback)(u32 addr)) {
    s32 level;
    u32 pad;

    if (lbl_802979F8 == 0) {
        level = OSDisableInterrupts();
        lbl_802979F8 = 1;
        fn_80195BD0(callback);
        pad = 0x10000 - ((u32)OSGetArenaLo() & 0xFFFF);
        if (pad >= 0x5000) {
            fn_80195C14();
            fn_80195C44();
            fn_80195BD8();
        } else if (pad >= 0x4000) {
            fn_80195C44();
            fn_80195BD8();
            fn_80195C14();
        } else if (pad >= 0x1000) {
            fn_80195C14();
            fn_80195BD8();
            fn_80195C44();
        } else {
            fn_80195BD8();
            fn_80195C14();
            fn_80195C44();
        }
        fn_801960D4();
        fn_80196038();
        fn_80195FE0();
        OSRestoreInterrupts(level);
    }
}

void fn_80195948(void) {
    s32 level = OSDisableInterrupts();

    fn_80196590();
    fn_80196620();
    fn_80195FE0();
    lbl_802979E8 = 0;
    lbl_802979EC = 0;
    lbl_802979F0 = 0;
    lbl_802979F4 = 0;
    lbl_802979F8 = 0;
    OSRestoreInterrupts(level);
}

void fn_801959A0(u32 addr, u32 phys, u32 index) {
    PTE* pte = fn_80195FAC(addr);

    pte->hi = 0x80000000 | ((addr >> 22) & 0x3F);
    pte->lo = phys & 0x0FFFF000;
    DCStoreRange(pte, 8);
    fn_80195B8C(index, addr);
}

void fn_80195A0C(u32 addr, u32 index) {
    PTE* pte = fn_80195FAC(addr);

    pte->hi = 0;
    pte->lo = 0;
    DCStoreRange(pte, 8);
    fn_80195B8C(index, 0);
    fn_80195BA8(index, 0);
    fn_80195B40(addr);
}

u32 fn_80195A78(u32 addr) {
    return fn_80195FAC(addr)->hi >> 31;
}

u32 fn_80195AA0(u32 addr) {
    return (fn_80195FAC(addr)->lo >> 8) & 1;
}

u32 fn_80195AC8(u32 addr) {
    return (fn_80195FAC(addr)->lo >> 7) & 1;
}

void fn_80195AF0(u32 addr, s32 set) {
    PTE* pte = fn_80195FAC(addr);

    if (set) {
        pte->lo |= 0x100;
    } else {
        pte->lo &= ~0x100;
    }
}

asm void fn_80195B40(register u32 addr) {
    nofralloc
    rlwinm r0, r3, 0, 14, 19
    tlbsync
    tlbie r0
    blr
}

u32 fn_80195B50(u32 addr) {
    return (fn_80195FAC(addr)->lo & 0x0FFFF000) + 0x80000000;
}

u32 fn_80195B7C(u32 index) {
    return lbl_802979EC[index];
}

void fn_80195B8C(u32 index, u32 value) {
    lbl_802979EC[index] = value;
}

u8 fn_80195B9C(u32 index) {
    return lbl_802979F0[index];
}

void fn_80195BA8(u32 index, s32 dirty) {
    if (dirty) {
        lbl_802979F0[index] = 1;
    } else {
        lbl_802979F0[index] = 0;
    }
}

void fn_80195BD0(void (*callback)(u32 addr)) {
    lbl_802979F4 = callback;
}

void fn_80195BD8(void) {
    u32 lo = (u32)OSGetArenaLo();

    lbl_802979E8 = (PTE*)(lo + 0x10000 - (lo & 0xFFFF));
    OSSetArenaLo((u8*)lbl_802979E8 + 0x10000);
    fn_80195CA0();
}

void fn_80195C14(void) {
    lbl_802979F0 = (u8*)OSGetArenaLo();
    OSSetArenaLo(lbl_802979F0 + 0x1000);
    fn_80195DDC();
}

void fn_80195C44(void) {
    lbl_802979EC = (u32*)OSGetArenaLo();
    OSSetArenaLo((u8*)lbl_802979EC + 0x4000);
    fn_80195EB4();
}
}
