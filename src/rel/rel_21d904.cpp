// REL unit .text 0x21D904..0x21D9C8: instantiate a 0x34-byte object through
// the engine allocator, chain its base vtables while clearing
// +8/+0xC/+0x10/+0x1C/+0x20/+0x28, read the word at the meta-driven
// offset, then run the derived destructor fn_1_21C85C(o, 1).
// Verified against the retail disassembly (vtable chain and clear
// offsets from the stores; r5 at the tail call holds the loaded
// lbl_802329D0 value, left over from the offset read).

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
    u32 pad24;
    void* f28;       // +0x28
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void fn_1_21C85C(void* self, short flags);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_31E18[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_21D904() {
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
        o->vt = lbl_802155B8;
        o->f20 = 0;
        o->vt = lbl_80218628;
        o->f28 = 0;
        o->vt = lbl_1_data_31E18;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_21C85C(o, 1);
    return result;
}
