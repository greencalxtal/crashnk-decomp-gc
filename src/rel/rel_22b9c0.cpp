// REL unit .text 0x22B9C0..0x22BA80: instantiate a 0x38-byte object,
// vtable chain while clearing +8/+0xC/+0x10/+0x1C/+0x20/+0x24/+0x2C/+0x30,
// read the meta-driven word, tail-call fn_1_22BA80(o, 1).

typedef unsigned int u32;

struct Obj {
    void* vt;        // +0x00
    u32 pad4;
    void* f8;        // +0x08
    void* fC;        // +0x0C
    void* f10;       // +0x10
    u32 pad14;
    u32 pad18;
    void* f1C;       // +0x1C
    void* f20;       // +0x20
    void* f24;       // +0x24
    u32 pad28;
    void* f2C;       // +0x2C
    void* f30;       // +0x30
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void fn_1_22BA80(void* self, short flags);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_1_data_200C8[];
extern char lbl_1_data_3375C[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_22B9C0() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x38, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->fC = 0;
        o->f10 = 0;
        o->vt = lbl_80218990;
        o->f1C = 0;
        o->vt = lbl_1_data_200C8;
        o->f20 = 0;
        o->f24 = 0;
        o->f2C = 0;
        o->f30 = 0;
        o->vt = lbl_1_data_3375C;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_22BA80(o, 1);
    return result;
}
