// Shared layouts of the HUD list helpers around .text 0xE8D88..0xE9D88.
// Names are local placeholders: only offsets are verified from retail.
#ifndef REL_HUD_SCREEN_H
#define REL_HUD_SCREEN_H

typedef signed short s16;
typedef unsigned char u8;
typedef unsigned long u32;

struct HudObj {
    int pad0;   // 0x00
    int refs;   // 0x04
};

struct HudList {
    char pad[8];        // 0x00
    int count;          // 0x08
    int pad0C;          // 0x0C
    HudObj** items;     // 0x10
};

extern "C" void fn_800590E4(HudObj* o);
extern "C" void fn_800288A4(HudList* list, int index);

static inline void hudRelease(HudObj* o) {
    if (o != 0) {
        o->refs -= 1;
        if ((o->refs & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

static inline void hudAddRef(HudObj* o) {
    if (o != 0) {
        o->refs += 1;
    }
}

static inline void hudRemove(HudList* list, int index) {
    hudRelease(list->items[index]);
    fn_800288A4(list, index);
    list->items[list->count] = 0;
}

#endif
