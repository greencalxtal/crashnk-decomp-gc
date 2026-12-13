// REL unit .text 0x22FBFC..0x22FD34: instantiate a 0x34-byte object,
// vtable chain while clearing +8/+0xC/+0x10/+0x1C/+0x24/+0x28/+0x2C/+0x30,
// read the meta-driven word, tail-call fn_1_22FCD4(o, 1).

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
    u32 pad20;
    void* f24;       // +0x24
    void* f28;       // +0x28
    void* f2C;       // +0x2C
    void* f30;       // +0x30
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void fn_1_22FCD4(void* self, short flags);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_8021B000[];
extern char lbl_8021B600[];
extern char lbl_1_data_33C68[];
extern char lbl_1_data_33D18[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_22FBFC() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->fC = 0;
        o->f10 = 0;
        o->vt = lbl_80218990;
        o->f1C = 0;
        o->vt = lbl_8021B000;
        o->vt = lbl_8021B600;
        o->f24 = 0;
        o->f28 = 0;
        o->f2C = 0;
        o->f30 = 0;
        o->vt = lbl_1_data_33C68;
        o->vt = lbl_1_data_33D18;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_22FCD4(o, 1);
    return result;
}
