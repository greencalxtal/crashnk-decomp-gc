// REL unit .text 0x17DC00..0x17DE00: fn_1_17DC00.
// Destructor of the object built by fn_1_17DB44. Under the non-null check it
// sets the vtable to lbl_1_data_1F95C and releases the counted members at
// +0x110, +0x10C, +0xD0, +0xCC and +0x1C, then sets the vtable to
// lbl_80219D14 and releases +0x10 and +0xC, then sets the vtable to
// lbl_1_data_1E2F8 and releases the counted string at +8. A positive flag
// (halfword) deletes the object. Returns the object.

#include "rel/twins.h"

extern "C" {
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
void __dl__8igObjectFPv(void* obj);
extern char lbl_1_data_1E2F8;
extern char lbl_80219D14;
extern char lbl_1_data_1F95C;
}

// Counted reference, count at +4.
static inline void ref_release(void* p) {
    if (p) {
        u32 n = ((u32*)p)[1] - 1;
        ((u32*)p)[1] = n;
        if ((n & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

// Counted string, header of two words before the chars: block at -8, count at -4.
static inline void str_release(void* p) {
    if (p) {
        u32* h = (u32*)((char*)p - 8);
        u32 n = h[1] - 1;
        h[1] = n;
        if (n == 0) fn_8006BD54((void*)h[0], h);
    }
}

static inline u32 get(void* o, u32 off) {
    return *(u32*)((char*)o + off);
}

static inline void put(void* o, u32 off, u32 v) {
    *(u32*)((char*)o + off) = v;
}

extern "C" void* fn_1_17DC00(void* o, s32 flag) {
    if (o != 0) {
        put(o, 0x00, (u32)&lbl_1_data_1F95C);
        ref_release((void*)get(o, 0x110));
        ref_release((void*)get(o, 0x10C));
        ref_release((void*)get(o, 0xD0));
        ref_release((void*)get(o, 0xCC));
        ref_release((void*)get(o, 0x1C));
        put(o, 0x00, (u32)&lbl_80219D14);
        ref_release((void*)get(o, 0x10));
        ref_release((void*)get(o, 0x0C));
        put(o, 0x00, (u32)&lbl_1_data_1E2F8);
        str_release((void*)get(o, 0x08));
    }
    if ((short)flag > 0) __dl__8igObjectFPv(o);
    return o;
}
