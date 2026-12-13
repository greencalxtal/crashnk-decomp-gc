// REL unit .text 0x210354..0x210448: instantiate a 0x1C-byte object,
// install lbl_1_data_30254, clear +8/+0x14/+0x18, read the meta-driven
// word, release +0x18 then +0x14 and delete.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vtable;   // 0
    u32 refs;       // 4
};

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
    void* vt;            // +0x00
    u32 pad4;
    u32 f8;              // +0x08
    u8 padC[0x14 - 0xC];
    Holder m14;          // +0x14
    Holder m18;          // +0x18
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char lbl_1_data_30254[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_210354() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_30254;
        o->f8 = 0;
        o->m14.ptr = 0;
        o->m18.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_30254;
        if (&o->m18 != 0) {
            o->m18.release();
        }
        if (&o->m14 != 0) {
            o->m14.release();
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
