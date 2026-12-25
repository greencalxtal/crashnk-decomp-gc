// sdk unit .text 0x80194FFC-0x801957DC
// Virtual memory library: frame replacement policy, ARAM page allocation and the
// ARAM page table (bit 31 = page has been written out, low bits = ARAM address).

#include <dolphin/os.h>

extern "C" {

extern s32 lbl_80297508;  // still filling frames in order
extern s32 lbl_8029750C;  // replacement policy
extern u32 lbl_802979D0;  // next frame
extern u32* lbl_802979D8; // ARAM page -> virtual address
extern u32* lbl_802979DC; // virtual page -> ARAM page
extern u32 lbl_802979E0;  // bytes allocated
extern u32 lbl_802979E4;  // last ARAM page handed out
extern char lbl_8022CDB0[];

u32 fn_80194CD4(void);
u32 fn_80194CDC(void);
u32 fn_80194CE4(void);
u32 fn_80194CEC(void);
void fn_80195A0C(u32 addr, u32 index);
u32 fn_80195A78(u32 addr);
u32 fn_80195AA0(u32 addr);
u32 fn_80195AC8(u32 addr);
void fn_80195AF0(u32 addr, s32 set);
u32 fn_80195B50(u32 addr);
u32 fn_80195B7C(u32 index);
u8 fn_80195B9C(u32 index);
void fn_80195C74(void);
int sprintf(char*, const char*, ...);
void PPCHalt(void);

u32 fn_80195088(void);
u32 fn_80195258(void);
u32 fn_801952EC(void);
u32 fn_801956B0(u32 addr);
void fn_801956D0(u32 addr);

#define PAGE(addr) (((u32)(addr) >> 12) & 0x1FFF)

void fn_8019502C(s32 policy);
void fn_80195034(u32 frame);
void fn_8019503C(s32 filling);

// Retail calls these small helpers rather than inlining them.
#pragma dont_inline on

void fn_80194FFC(void) {
    fn_80195C74();
    fn_8019503C(1);
    fn_80195034(0);
}

void fn_8019502C(s32 policy) {
    lbl_8029750C = policy;
}

void fn_80195034(u32 frame) {
    lbl_802979D0 = frame;
}

void fn_8019503C(s32 filling) {
    lbl_80297508 = filling;
}

u32 fn_80195044(void) {
    if (lbl_8029750C == 0) {
        return fn_80195088();
    } else if (lbl_8029750C == 1) {
        return fn_80195258();
    } else {
        return fn_801952EC();
    }
}

u32 fn_80195088(void) {
    u32 result = 0;
    u32 first = lbl_802979D0;
    s32 dirtyOnly = -1;
    s32 usedOnly = -1;
    s32 other = -1;
    u32 i;

    if (lbl_80297508 == 0) {
        for (;;) {
            u32 addr = fn_80195B7C(lbl_802979D0);
            u32 used;
            u32 dirty;

            if (addr == 0 || !fn_80195A78(addr)) {
                result = lbl_802979D0;
                break;
            }
            used = fn_80195AA0(addr);
            dirty = fn_80195AC8(addr);
            if (used == 0 && dirty == 0 && fn_80195B9C(lbl_802979D0) == 0) {
                result = lbl_802979D0;
                break;
            }
            if (used == 0 && dirty != 0) {
                if (dirtyOnly < 0 && fn_80195B9C(lbl_802979D0) == 0) {
                    dirtyOnly = lbl_802979D0;
                }
            } else if (used != 0 && dirty == 0) {
                if (usedOnly < 0 && fn_80195B9C(lbl_802979D0) == 0) {
                    usedOnly = lbl_802979D0;
                }
            } else {
                if (other < 0 && fn_80195B9C(lbl_802979D0) == 0) {
                    other = lbl_802979D0;
                }
            }
            if (used != 0) {
                fn_80195AF0(addr, 0);
            }
            if (first == lbl_802979D0) {
                if (dirtyOnly >= 0) {
                    result = dirtyOnly;
                } else if (usedOnly >= 0) {
                    result = usedOnly;
                } else if (other >= 0) {
                    result = other;
                }
                break;
            }
            i = lbl_802979D0;
            lbl_802979D0 = i + 1;
            if (lbl_802979D0 >= fn_80194CD4()) {
                lbl_802979D0 = 0;
            }
        }
    } else {
        result = first;
    }

    lbl_802979D0++;
    if (lbl_802979D0 >= fn_80194CD4()) {
        lbl_80297508 = 0;
        lbl_802979D0 = 0;
    }
    return result;
}

u32 fn_80195258(void) {
    u32 i;

    do {
        if (lbl_80297508 != 0) {
            i = lbl_802979D0;
            lbl_802979D0 = i + 1;
            if (lbl_802979D0 >= fn_80194CD4()) {
                lbl_80297508 = 0;
                lbl_802979D0 = 0;
            }
        } else {
            u32 count = fn_80194CD4();

            i = OSGetTick() % count;
        }
    } while (fn_80195B9C(i) != 0);
    return i;
}

u32 fn_801952EC(void) {
    u32 i;

    do {
        i = lbl_802979D0;
        lbl_802979D0 = i + 1;
        if (lbl_802979D0 >= fn_80194CD4()) {
            lbl_80297508 = 0;
            lbl_802979D0 = 0;
        }
    } while (fn_80195B9C(i) != 0);
    return i;
}

s32 fn_80195358(void* base, u32 size) {
    u32 low = fn_80194CE4() >> 12;
    u32 high = low + (fn_80194CDC() >> 12);
    u32 offset;

    if (lbl_802979E4 < low) {
        lbl_802979E4 = low;
    }
    if (lbl_802979E0 + size > fn_80194CDC()) {
        return 0;
    }
    for (offset = 0; offset < size; offset += 0x1000) {
        u32 addr = (u32)base + offset;

        do {
            lbl_802979E4++;
            if (lbl_802979E4 >= high) {
                lbl_802979E4 = low;
            }
        } while (lbl_802979D8[lbl_802979E4] != 0);
        lbl_802979D8[lbl_802979E4] = addr;
        lbl_802979DC[PAGE(addr)] = lbl_802979E4 << 12;
        lbl_802979E0 += 0x1000;
    }
    return 1;
}

s32 fn_80195458(u32 addr, u32 size) {
    u32* p = &lbl_802979DC[PAGE(addr)];
    u32* end = p + (size >> 12);
    s32 level;
    u32 v;

    for (; p < end; p++) {
        if (*p == 0) {
            return 0;
        }
        lbl_802979D8[(*p >> 12) & 0x7FFFF] = 0;
        *p = 0;
        lbl_802979E0 -= 0x1000;
    }

    level = OSDisableInterrupts();
    for (v = addr; v < addr + size; v += 0x1000) {
        if (fn_80195A78(v)) {
            u32 frame = fn_80195B50(v);

            fn_80195A0C(v, (frame - fn_80194CEC()) >> 12);
        }
    }
    OSRestoreInterrupts(level);
    return 1;
}

void fn_80195560(void) {
    u32 i;

    for (i = 0; i < 0x2000; i++) {
        lbl_802979DC[i] = 0;
    }
    for (i = 0; i < 0x1000; i++) {
        lbl_802979D8[i] = 0;
    }
    lbl_802979E0 = 0;
    fn_80194FFC();
}

u32 fn_80195670(u32 addr) {
    u32 page = lbl_802979DC[PAGE(addr)] & 0x7FFFFFFF;

    if (page != 0) {
        return page;
    }
    fn_801956D0(addr);
    return 0;
}

u32 fn_801956B0(u32 addr) {
    return (lbl_802979DC[PAGE(addr)] & 0x7FFFFFFF) != 0;
}

void fn_801956D0(u32 addr) {
    char buf[0x400];

    sprintf(buf, lbl_8022CDB0, addr);
    PPCHalt();
}

void fn_80195708(u32 addr) {
    lbl_802979DC[PAGE(addr)] |= 0x80000000;
}

u32 fn_80195720(u32 addr) {
    return lbl_802979DC[PAGE(addr)] >> 31;
}

void fn_80195734(void) {
    u32 i;

    lbl_802979DC = (u32*)OSGetArenaLo();
    OSSetArenaLo((u8*)lbl_802979DC + 0x8000);
    for (i = 0; i < 0x2000; i++) {
        lbl_802979DC[i] = 0;
    }
}

}
