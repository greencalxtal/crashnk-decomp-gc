// REL unit .text 0x211F64..0x211FCC: instantiate a 0x60-byte object,
// install lbl_1_data_309A0, read the meta-driven word, delete.

typedef unsigned int u32;

struct Obj {
    void* vt;        // +0x00
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char lbl_1_data_309A0[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_211F64() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x60, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_309A0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    __dl__8igObjectFPv(o);
    return result;
}
