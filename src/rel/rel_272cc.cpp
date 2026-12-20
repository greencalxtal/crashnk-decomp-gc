// REL unit .text 0x272CC..0x2756C (was auto/tu_0272cc): slot table of the
// input-control manager. self holds eight 0x70-byte slots from +0x00; in each
// slot: key word at +0x20 (0 = free), up to four 0x18-byte entries from +0x24
// with the entry count word at +0x84, and flag bytes at +0x88 and +0x89. Entry
// layout: 16 bytes copied by fn_1_13A368 at +0x00, value word at +0x10, type
// word at +0x14. The entry area and the count/flag words run past the 0x70
// stride, so they overlap the next slot's head; that is the retail layout and
// the code keeps it. self+0x08 is a sink object for fn_1_2C680; self+0x3A0
// goes to fn_1_2A288.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "dolphin/types.h"

// One 0x70-byte slot; the fields past the stride (entries, count, flags) are
// reached by byte offset from the slot start.
struct InputSlot {
    char pad0[0x20];
    u32 key;
    char pad1[0x70 - 0x24];
};

extern "C" {
void fn_1_13A368(void* dst, void* src, int size);
void fn_1_2A288(void* obj);
void fn_1_2C680(void* obj, s32 a, s32 idx, s32 type, u32 value);

s32 fn_1_272CC(char* self, u32 key);
u32 fn_1_27308(char* self, s32 idx);
void fn_1_27318(char* self, s32 a, s32 idx, s32 type, u32 value, void* src);
void fn_1_27410(char* self, s32 idx, u8 a, u8 b);
s32 fn_1_274D8(char* self, s32 idx);
s32 fn_1_27508(char* self);
s32 fn_1_27548(char* self, s32 idx);
}

// fn_1_272CC: index of the first slot whose key equals key, or -1.
extern "C" s32 fn_1_272CC(char* self, u32 key) {
    InputSlot* slots = (InputSlot*)self;
    for (s32 i = 0; i < 8; i++) {
        u32 k = slots[i].key;
        if (k == key) {
            return i;
        }
    }
    return -1;
}

// fn_1_27308: key word of slot idx.
extern "C" u32 fn_1_27308(char* self, s32 idx) {
    InputSlot* slots = (InputSlot*)self;
    return slots[idx].key;
}

// fn_1_27318: append an entry to slot idx (refused for idx outside 0..7, a
// full slot of four entries, or a type outside 0..26). The entry is copied
// from src and the count is bumped. Then, if self+0x08 is set and the slot's
// +0x88 flag is set, the sink receives the entry: type is replaced by 0 when
// the slot's +0x89 flag is set. Finally self+0x3A0 is passed to fn_1_2A288.
// Refused calls return before any of this.
extern "C" void fn_1_27318(char* self, s32 a, s32 idx, s32 type, u32 value, void* src) {
    if (idx < 0) {
        return;
    }
    if (idx >= 8) {
        return;
    }
    s32 off = idx * 0x70;
    s32 count = *(s32*)(self + off + 0x84);
    if (count >= 4) {
        return;
    }
    if (type != 0) {
        if (type < 1) {
            return;
        }
        if (type > 0x1A) {
            return;
        }
    }

    char* entry = self + (off + count * 0x18 + 0x24);
    fn_1_13A368(entry, src, 0x10);
    *(s32*)(entry + 0x14) = type;
    *(u32*)(entry + 0x10) = value;
    *(s32*)(self + off + 0x84) += 1;

    void* sink = *(void**)(self + 0x08);
    if (sink != 0) {
        char* slot = self + off;
        if (*(u8*)(slot + 0x88) != 0) {
            s32 t = type;
            if (*(u8*)(slot + 0x89) != 0) {
                t = 0;
            }
            fn_1_2C680(sink, a, idx, t, value);
        }
    }
    fn_1_2A288(*(void**)(self + 0x3A0));
}

// fn_1_27410: set the +0x88/+0x89 flags of slot idx. When the sink is set,
// the slot's +0x88 flag was clear and a is nonzero, every entry is handed to
// fn_1_2C680 first (type is sent as 0 when b is nonzero).
extern "C" void fn_1_27410(char* self, s32 idx, u8 a, u8 b) {
    if (*(void**)(self + 0x08) != 0) {
        s32 eoff = 0;
        char* slot = self + idx * 0x70;
        if (*(u8*)(slot + 0x88) == 0 && a != 0) {
            for (s32 i = 0; i < *(s32*)(slot + 0x84); i++, eoff += 0x18) {
                u32 t;
                if (b != 0) {
                    t = 0;
                } else {
                    t = *(u32*)(slot + eoff + 0x38);
                }
                fn_1_2C680(*(void**)(self + 0x08), i, idx, t, *(u32*)(slot + eoff + 0x34));
            }
        }
    }
    *(u8*)(self + idx * 0x70 + 0x88) = a;
    *(u8*)(self + idx * 0x70 + 0x89) = b;
}

// fn_1_274D8: 1 when slot idx has a key and its +0x89 flag is set, else 0.
extern "C" s32 fn_1_274D8(char* self, s32 idx) {
    s32 result = 0;
    char* slot = self + idx * 0x70;
    if (*(u32*)(slot + 0x20) != 0 && *(u8*)(slot + 0x89) != 0) {
        result = 1;
    }
    return result;
}

// fn_1_27508: 0 if any slot has a key and a clear +0x88 flag, else 1.
extern "C" s32 fn_1_27508(char* self) {
    for (s32 i = 0; i < 8; i++) {
        char* slot = self + i * 0x70;
        if (*(u32*)(slot + 0x20) != 0 && *(u8*)(slot + 0x88) == 0) {
            return 0;
        }
    }
    return 1;
}

// fn_1_27548: entry count of slot idx when it has a key, else 0.
extern "C" s32 fn_1_27548(char* self, s32 idx) {
    char* slot = self + idx * 0x70;
    if (*(u32*)(slot + 0x20) != 0) {
        return *(s32*)(slot + 0x84);
    }
    return 0;
}
