// Engine unit .text 0x800B8DA0..0x800B90AC: vertex-buffer allocation for
// the primitive renderer. fn_800B8DA0 sizes a draw from the format flags
// at +0x554 (per-component byte strides and counts), allocates the rounded
// buffer through the memory manager's vtable slot 0xB8, flushes it, and
// records a 0x1C-byte entry in the current list; fn_800B903C patches the
// last entry's size with the FIFO helper's return value. Every call's
// arguments were traced in the retail registers:
//   fn_8005A8B4(self) -> manager, vtable+0xB8(this, roundedSize, 0x20)
//   DCFlushRange(buf, roundedSize)
//   fn_800282F4(list, count+1, 0x1C) on list growth
//   GXBeginDisplayList(buf, roundedSize, entry)  (callee reads only buf/size)
//   GXEndDisplayList()  (no register input survives into the callee; r3 holds
//                   the entry's self only as a leftover, the callee
//                   overwrites r3 with the GX state pointer at entry)
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, vtable slot,
// field offsets, flag-bit walks, size arithmetic and entry stores as
// retail; mwcc colours the saved registers and schedules the flag walk
// differently. fn_800B903C matches byte-for-byte.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igU32 u32;
typedef igS8 s8;
typedef igS32 s32;

struct Ref {
    u8 _00[4];
    s32 count;       // +0x04, incremented per allocation
    u8 _08[0xC - 0x8];
    u32 fieldC;      // +0x0C, unsigned-compared against 0xFF
    u8 _10[0x34 - 0x10];
    u32 field34;     // +0x34, bits 26..28 ((word >> 3) & 7)
};

struct Entry {
    void* buf;       // +0x00
    s32 size;        // +0x04, rounded size (patched by fn_800B903C)
    s32 vertTotal;   // +0x08
    s32 vertAdj;     // +0x0C
    s32 mode6AC;     // +0x10, copy of self+0x6AC
    Ref* ref;        // +0x14, copy of self+0x42C
    u8 field18;      // +0x18, component count (low byte)
    u8 field19;      // +0x19, low byte of self+0x550
    u8 _1A[2];
};

struct EntryList {
    u8 _00[8];
    s32 count;       // +0x08
    s32 capacity;    // +0x0C
    Entry* entries;  // +0x10
};

struct TableOwner {
    u8 _00[0xC];
    EntryList** lists;  // +0x0C
};

struct Self {
    u8 _000[0x42C];
    Ref* ref42C;          // +0x42C
    u8 _430[0x444 - 0x430];
    TableOwner* table444; // +0x444
    s32 index448;         // +0x448
    u8 flag44C;           // +0x44C
    u8 _44D[0x550 - 0x44D];
    u32 field550;         // +0x550
    s32 flags554;         // +0x554
    u8 _558[0x6AC - 0x558];
    s32 mode6AC;          // +0x6AC
};

struct VObj {
    void** vtable;
};

extern "C" {
extern void DCFlushRange(void* addr, s32 size);
extern void fn_800282F4(void* obj, s32 count, s32 size);
extern void* fn_8005A8B4(void* self);
extern void fn_8018EB64(void);
extern void GXBeginDisplayList(void* buf, s32 size, void* entry);
extern s32 GXEndDisplayList(void);
extern u8 lbl_8023A29D;
extern s8 lbl_8023A29E;
}

// Prepares a vertex buffer for a draw of arg1 primitives: arg3/arg4 are the
// vertex totals when arg1 == 1, otherwise arg2 points at per-primitive
// vertex counts. Returns 1 when a buffer was recorded, 0 on failure (the
// +0x44C flag is then set), and 1 immediately when no list is selected.
extern "C" u8 fn_800B8DA0(Self* self, s32 arg1, s32* arg2, s32 arg3, s32 arg4) {
    s32 compCount;
    s32 stride;
    s32 total;
    s32 adjusted;
    s32 rawSize;
    s32 rounded;
    EntryList* list;
    void* buf;
    Ref* ref;
    Entry* entry;
    s32 idx;

    if (self->index448 < 0) {
        return 1;
    }
    fn_8018EB64();
    list = self->table444->lists[self->index448];
    compCount = 0;
    stride = 0;
    if (self->flags554 & 1) {
        compCount = 1;
        stride = 0xC;
    }
    if (self->flags554 & 2) {
        compCount += 1;
        stride += 0xC;
    }
    if (self->flags554 & 4) {
        compCount += 1;
        stride += 4;
    }
    if (self->flags554 & 8) {
        compCount += 1;
        stride += 8;
    }
    if (self->flags554 & 0x40000000) {
        u32 bits = (self->ref42C->field34 >> 3) & 7;
        stride += (s32) (bits - 1) * 8;
        compCount = (s32) bits + compCount - 1;
    }
    if (self->flags554 & 0x100) {
        compCount += 1;
        stride += 0x18;
    }
    if (self->flags554 & 0x2F0) {
        self->flag44C = 1;
        if (lbl_8023A29E == 0) {
            lbl_8023A29E = 1;
            lbl_8023A29D = 0;
        }
        if (lbl_8023A29D == 0) {
            lbl_8023A29D = 1;
        }
        return 0;
    }
    if (arg1 == 1) {
        total = arg3;
        adjusted = arg4;
    } else {
        s32* p;
        s32 ctr;

        total = 0;
        adjusted = 0;
        p = arg2;
        ctr = arg1;
        if (arg1 > 0) {
            do {
                s32 n = *p;
                p += 1;
                adjusted += n;
                total += n;
                adjusted -= 2;
                ctr -= 1;
            } while (ctr != 0);
        }
    }
    if (self->mode6AC == 1) {
        s32 mult = 2;

        if (self->ref42C->fieldC < 0xFF) {
            mult = 1;
        }
        rawSize = arg1 * 3 + (mult * (total * compCount) + 0x40);
    } else {
        rawSize = arg1 * 3 + (total * stride + 0x40);
    }
    rounded = (rawSize + 0x1F) & ~0x1F;
    {
        VObj* mgr = (VObj*) fn_8005A8B4(self);
        buf = ((void* (*)(void*, s32, s32)) mgr->vtable[0xB8 / 4])(mgr, rounded, 0x20);
    }
    if (buf == 0) {
        self->flag44C = 1;
        return 0;
    }
    DCFlushRange(buf, rounded);
    ref = self->ref42C;
    ref->count += 1;
    idx = list->count;
    if (idx < list->capacity) {
        list->count = idx + 1;
    } else {
        fn_800282F4(list, idx + 1, 0x1C);
    }
    entry = &list->entries[idx];
    entry->buf = buf;
    entry->size = rounded;
    entry->vertTotal = total;
    entry->vertAdj = adjusted;
    entry->mode6AC = self->mode6AC;
    entry->ref = ref;
    entry->field18 = (u8) compCount;
    entry->field19 = (u8) self->field550;
    GXBeginDisplayList(buf, rounded, entry);
    return 1;
}

// Stores the FIFO helper's word into the last recorded entry's size field.
extern "C" void fn_800B903C(Self* self) {
    EntryList* list;
    s32 value;

    if (self->index448 >= 0 && self->flag44C == 0) {
        s32 offset;

        value = GXEndDisplayList();
        list = self->table444->lists[self->index448];
        offset = (list->count - 1) * 0x1C;
        *(s32*) ((char*) &list->entries[0] + offset + 4) = value;
    }
}
