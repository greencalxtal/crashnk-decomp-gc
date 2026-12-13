// REL unit .text 0x219DD0..0x219EF8: instantiate a 0x1C-byte object,
// vtable chain while clearing +0xC/+0x18, read the meta-driven word,
// nested teardown releasing +0x18 then +0xC, delete.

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
    u8 pad4[0xC - 4];
    Holder mC;       // +0x0C
    u8 pad10[0x18 - 0x10];
    Holder m18;      // +0x18
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char lbl_801FEB08[];
extern char lbl_1_data_2A2D0[];
extern char lbl_80203488[];
extern char lbl_1_data_31288[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_219DD0() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_801FEB08;
        o->vt = lbl_1_data_2A2D0;
        o->vt = lbl_80203488;
        o->mC.ptr = 0;
        o->vt = lbl_1_data_31288;
        o->m18.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_31288;
        if (&o->m18 != 0) {
            o->m18.release();
        }
        if (o != 0) {
            o->vt = lbl_80203488;
            if (&o->mC != 0) {
                o->mC.release();
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
