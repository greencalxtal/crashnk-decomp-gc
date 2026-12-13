// REL unit .text 0x17EC08..0x17ECE4 (fn_1_17EC08): walks the bitmask
// container at +0x24 (count at +0x14, bit words at +0x10); for every
// set bit whose element (from the container at +0x20) has a nonzero
// byte at +0x60, calls fn_1_17E398(element, arg1). Afterwards returns
// 2 when fn_801362B8(arg1, arg0) returns 2 (and the word at
// arg0+0x1C's +8 is nonzero), else 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

struct BitContainer {
    u8 pad00[0x10];
    u32* words;       // +0x10
    s32 count;        // +0x14
};

struct Container {
    u8 pad00[0x10];
    void** items;     // +0x10
};

struct Elem {
    u8 pad00[0x60];
    u8 f60;           // +0x60
};

struct Inner {
    u8 pad00[8];
    s32 f08;          // +0x08
};

struct Obj {
    u8 pad00[0x1C];
    Inner* inner;     // +0x1C
    Container* cont20;  // +0x20
    BitContainer* bits; // +0x24
};

extern "C" s32 fn_1_17E398(void* elem, void* arg1);
extern "C" s32 fn_801362B8(void* arg1, Obj* arg0);

extern "C" s32 fn_1_17EC08(Obj* obj, void* arg1) {
    BitContainer* bits = obj->bits;
    for (s32 i = 0; i < bits->count; i++) {
        u32 word = *(u32*)((char*)bits->words + (((u32)i >> 3) & 0x1FFFFFFC));
        if (((1 << (i & 0x1F)) & word) != 0) {
            Elem* elem = (Elem*)obj->cont20->items[i];
            if (elem->f60 != 0) {
                fn_1_17E398(elem, arg1);
            }
        }
    }
    s32 value = obj->inner != 0 ? obj->inner->f08 : 0;
    if (value == 0) {
        return 0;
    }
    return fn_801362B8(arg1, obj) == 2 ? 2 : 0;
}
