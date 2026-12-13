// REL unit .text 0x228B0C..0x228DF4: instantiate a 0x6C-byte object,
// vtable chain while clearing +8/+0x28/+0x2C/+0x30/+0x44, construct
// the 2-element array at +0x64 (fn_80007024(ptr, ctor fn_1_1E61E4,
// dtor fn_1_128F8, size 4, count 2)), read the meta-driven word,
// destroy the array (fn_80006FAC), release the holders in reverse
// order and delete.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): retail keeps a copy
// of the object pointer in r30 across the constructor (mr r30,r31
// before __ct, used for the last vtable store and the array pointer);
// GC/2.7 coalesces it into r31, one word shorter. Same calls, stores
// and arguments.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vtable;
    u32 refs;       // +0x04
};

struct Holder {
    RefObj* ptr;
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

struct Obj {
    void* vt;        // +0x00
    u32 pad4;
    Holder m8;       // +0x08
    u8 padC[0x28 - 0xC];
    Holder m28;      // +0x28
    Holder m2C;      // +0x2C
    Holder m30;      // +0x30
    u8 pad34[0x44 - 0x34];
    Holder m44;      // +0x44
    u8 pad48[0x64 - 0x48];
    u32 arr64[2];    // +0x64
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int size, int count);
void fn_1_1E61E4();
void fn_1_128F8();
extern char lbl_80210424[];
extern char lbl_1_data_32E4C[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_228B0C() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x6C, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_80210424;
        o->m8.ptr = 0;
        o->m28.ptr = 0;
        o->m2C.ptr = 0;
        o->m30.ptr = 0;
        o->m44.ptr = 0;
        o->vt = lbl_1_data_32E4C;
        fn_80007024((char*)o + 0x64, (void*)fn_1_1E61E4, (void*)fn_1_128F8, 4, 2);
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_32E4C;
        fn_80006FAC((char*)o + 0x64, (void*)fn_1_128F8, 4, 2);
        if (o != 0) {
            o->vt = lbl_80210424;
            if (&o->m44 != 0) {
                o->m44.release();
            }
            if (&o->m30 != 0) {
                o->m30.release();
            }
            if (&o->m2C != 0) {
                o->m2C.release();
            }
            if (&o->m28 != 0) {
                o->m28.release();
            }
            if (&o->m8 != 0) {
                o->m8.release();
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
