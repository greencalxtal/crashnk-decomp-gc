// REL unit .text 0x186AF0..0x186E4C: accessors over the four entry
// containers in the object at +8 (12-byte float triples), +0xC
// (16-byte float quads), +0x10 (12-byte triples) and +0x38 (8-byte
// word pairs), gated by the flag byte at +0x48 (bits 1/2/4/8 for the
// +8/+0xC/+0x10 containers in the setters; +0x38 is unconditional).
// Container layout: count at +8, capacity at +0xC, items at +0x10.
// fn_1_186C7C clamps container counts (growing through fn_800282F4
// with (container, arg, elemSize)); fn_1_186BE0 grows the containers
// through fn_800284A4(container, arg, elemSize).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef signed long long s64;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_800282F4(void* vec, s32 n, s32 elem);
extern "C" void fn_800284A4(void* vec, s32 index, s32 elem);

struct RefObj {
    void* vtable;
    u32 refs;
};

// reference-counted pointer: count in the low 23 bits of +4
struct HolderPtr {
    RefObj* ptr;
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
};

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
};

struct Entry8 {
    s32 f0;           // +0x00
    s32 f4;           // +0x04
};

struct Vec3 {
    float x, y, z;
};

extern "C" void* fn_1_186AF0(Obj* obj, s32 arg1) {
    if ((obj->flags & 2) != 0) {
        return (char*)obj->sub0C->items + arg1 * 0x10;
    }
    return 0;
}

extern "C" void fn_1_186B18(Obj* obj) {
    obj->flags = obj->flags & 0xFE;
    HolderPtr* holder = (HolderPtr*)&obj->sub08;
    holder->release();
    obj->sub08 = 0;
}

extern "C" void fn_1_186B7C(Obj* obj) {
    obj->flags = obj->flags & 0xF7;
    HolderPtr* holder = (HolderPtr*)&obj->sub10;
    holder->release();
    obj->sub10 = 0;
}

extern "C" void fn_1_186BE0(Obj* obj, s32 arg1) {
    fn_800284A4(obj->sub38, arg1, 8);
    if ((obj->flags & 1) != 0) {
        fn_800284A4(obj->sub08, arg1, 0xC);
    }
    if ((obj->flags & 2) != 0 || (obj->flags & 4) != 0) {
        fn_800284A4(obj->sub0C, arg1, 0x10);
    }
    if ((obj->flags & 8) != 0) {
        fn_800284A4(obj->sub10, arg1, 0xC);
    }
}

static inline void clampCount(Sub* sub, s32 arg1, s32 elemSize) {
    if (arg1 >= 0) {
        if (arg1 <= sub->capacity) {
            sub->count = arg1;
        } else {
            fn_800282F4(sub, arg1, elemSize);
        }
    }
}

extern "C" void fn_1_186C7C(Obj* obj, s32 arg1) {
    clampCount(obj->sub38, arg1, 8);
    if ((obj->flags & 1) != 0) {
        clampCount(obj->sub08, arg1, 0xC);
    }
    if ((obj->flags & 2) != 0 || (obj->flags & 4) != 0) {
        clampCount(obj->sub0C, arg1, 0x10);
    }
    if ((obj->flags & 8) != 0) {
        clampCount(obj->sub10, arg1, 0xC);
    }
}

extern "C" void fn_1_186D84(Obj* obj, s32 arg1, s32 arg2, s32 arg3) {
    Sub* sub = obj->sub38;
    s32 count = sub->count;
    if (count != 0 && arg1 >= 0 && arg1 < count) {
        Entry8* entry = (Entry8*)sub->items + arg1;
        entry->f4 = arg3;
        entry->f0 = arg2;
    }
}

extern "C" s64 fn_1_186DBC(Obj* obj, s32 arg1) {
    return *(s64*)((Entry8*)obj->sub38->items + arg1);
}

extern "C" void fn_1_186DD8(Obj* obj, s32 arg1, Vec3* arg2) {
    if ((obj->flags & 1) != 0) {
        Sub* sub = obj->sub08;
        s32 count = sub->count;
        if (count != 0 && arg1 >= 0 && arg1 < count) {
            Vec3* entry = (Vec3*)sub->items + arg1;
            entry->x = arg2->x;
            entry->y = arg2->y;
            entry->z = arg2->z;
        }
    }
}

extern "C" s32 fn_1_186E2C(Obj* obj) {
    if ((obj->flags & 1) != 0) {
        return obj->sub08->count;
    }
    return 0;
}
