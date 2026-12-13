// REL unit .text 0x186E54..0x187028: more accessors over the entry
// containers (layout as in rel_186af0.cpp): float-quad/triple setters
// for the +0xC/+0x10 containers gated by flag bits 2/4/8, item
// pointers and counts, the cached pair setters at +0x50/+0x58, and
// fn_1_186FD0 which, when both pair words are -1, stores the 64-bit
// delta between the first and last +0x38 entries (8-byte stride).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef long long s64;
typedef unsigned long long u64;

struct Sub {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 capacity;     // +0x0C
    void* items;      // +0x10
};

struct Obj {
    u8 pad00[8];
    Sub* sub08;       // +0x08
    Sub* sub0C;       // +0x0C
    Sub* sub10;       // +0x10
    u8 pad14[0x38 - 0x14];
    Sub* sub38;       // +0x38
    u8 pad3C[0x48 - 0x3C];
    u8 flags;         // +0x48
    u8 pad49[0x50 - 0x49];
    s32 f50;          // +0x50
    s32 f54;          // +0x54
    s32 f58;          // +0x58
    s32 f5C;          // +0x5C
};

extern float lbl_1_rodata_17000;

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Entry8 {
    s32 f0;           // +0x00
    s32 f4;           // +0x04
};

extern "C" void fn_1_186E54(Obj* obj, s32 arg1, Vec4* arg2) {
    if ((obj->flags & 2) != 0) {
        Sub* sub = obj->sub0C;
        s32 count = sub->count;
        if (count != 0 && arg1 >= 0 && arg1 < count) {
            Vec4* entry = (Vec4*)sub->items + arg1;
            entry->x = arg2->x;
            entry->y = arg2->y;
            entry->z = arg2->z;
            entry->w = arg2->w;
        }
    }
}

extern "C" void fn_1_186EB0(Obj* obj, s32 arg1, Vec3* arg2) {
    if ((obj->flags & 4) != 0) {
        Vec4* entry = (Vec4*)obj->sub0C->items + arg1;
        entry->x = arg2->x;
        entry->y = arg2->y;
        entry->z = arg2->z;
        entry->w = lbl_1_rodata_17000;
    }
}

extern "C" void* fn_1_186EF4(Obj* obj, s32 arg1) {
    if ((obj->flags & 4) != 0) {
        return (char*)obj->sub0C->items + arg1 * 0x10;
    }
    return 0;
}

extern "C" void fn_1_186F1C(Obj* obj, s32 arg1, Vec3* arg2) {
    if ((obj->flags & 8) != 0) {
        Sub* sub = obj->sub10;
        s32 count = sub->count;
        if (count != 0 && arg1 >= 0 && arg1 < count) {
            Vec3* entry = (Vec3*)sub->items + arg1;
            entry->x = arg2->x;
            entry->y = arg2->y;
            entry->z = arg2->z;
        }
    }
}

extern "C" void* fn_1_186F70(Obj* obj, s32 arg1) {
    if ((obj->flags & 8) != 0) {
        return (char*)obj->sub10->items + arg1 * 0xC;
    }
    return 0;
}

extern "C" s32 fn_1_186F98(Obj* obj) {
    if ((obj->flags & 8) != 0) {
        return obj->sub10->count;
    }
    return 0;
}

extern "C" void fn_1_186FB8(Obj* obj, s32 arg2, s32 arg3) {
    obj->f54 = arg3;
    obj->f50 = arg2;
}

extern "C" void fn_1_186FC4(Obj* obj, s32 arg2, s32 arg3) {
    obj->f5C = arg3;
    obj->f58 = arg2;
}

extern "C" void fn_1_186FD0(Obj* obj) {
    if (obj->f58 == -1 && obj->f5C == -1) {
        Sub* sub = obj->sub38;
        Entry8* items = (Entry8*)sub->items;
        s64 delta = *(s64*)items - *(s64*)&items[sub->count - 1];
        obj->f58 = (s32)((u64)delta >> 32);
        obj->f5C = (s32)delta;
    }
}
