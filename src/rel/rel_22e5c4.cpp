// REL unit .text 0x22E5C4..0x22E6B4: instantiate a 0x2C-byte object,
// vtable chain while clearing +0xC, read the meta-driven word,
// nested teardown releasing +0xC, delete.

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
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char lbl_801FEB08[];
extern char lbl_1_data_2A2D0[];
extern char lbl_1_data_3393C[];
extern char lbl_1_data_33A30[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_22E5C4() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_801FEB08;
        o->vt = lbl_1_data_2A2D0;
        o->vt = lbl_1_data_3393C;
        o->mC.ptr = 0;
        o->vt = lbl_1_data_33A30;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_33A30;
        if (o != 0) {
            o->vt = lbl_1_data_3393C;
            if (&o->mC != 0) {
                o->mC.release();
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
