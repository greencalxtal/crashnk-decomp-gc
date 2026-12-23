// REL unit .text 0x17BF80..0x17C19C (fn_1_17BF80): destructor for the
// object created by fn_1_17BE60. Walks the vtable chain down from
// lbl_8021D440 to lbl_8021D328 releasing the holder members at
// +0x60/+0x44/+0x40/+0x3C/+0x38 (derived level) and +0x14/+0x10/+0xC/+8
// (base level), frees the object through __dl__8igObjectFPv when its
// short flag argument is positive, and returns this.
//
// EQUIVALENT: same calls and release order; GC/2.7 register choices
// differ in the release sequences.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vtable;
    u32 refs;
};

// reference-counted pointer: count in the low 23 bits of +4
struct Holder {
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

struct Obj {
    void** vt;          // 0x00
    u32 pad04;          // 0x04
    Holder m08;         // 0x08
    Holder m0C;         // 0x0C
    Holder m10;         // 0x10
    Holder m14;         // 0x14
    u8 pad18[0x38 - 0x18];
    Holder m38;         // 0x38
    Holder m3C;         // 0x3C
    Holder m40;         // 0x40
    Holder m44;         // 0x44
    u8 pad48[0x60 - 0x48];
    Holder m60;         // 0x60
};

extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_8021D440[];
extern void* lbl_8021D328[];

extern "C" Obj* fn_1_17BF80(Obj* obj, short flag) {
    if (obj != 0) {
        obj->vt = lbl_8021D440;
        if (&obj->m60 != 0) {
            obj->m60.release();
        }
        if (&obj->m44 != 0) {
            obj->m44.release();
        }
        if (&obj->m40 != 0) {
            obj->m40.release();
        }
        if (&obj->m3C != 0) {
            obj->m3C.release();
        }
        if (&obj->m38 != 0) {
            obj->m38.release();
        }
        if (obj != 0) {
            obj->vt = lbl_8021D328;
            if (&obj->m14 != 0) {
                obj->m14.release();
            }
            if (&obj->m10 != 0) {
                obj->m10.release();
            }
            if (&obj->m0C != 0) {
                obj->m0C.release();
            }
            if (&obj->m08 != 0) {
                obj->m08.release();
            }
        }
        if (flag > 0) {
            __dl__8igObjectFPv(obj);
        }
    }
    return obj;
}
