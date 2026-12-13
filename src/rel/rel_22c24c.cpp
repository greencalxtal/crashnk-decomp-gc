// REL unit .text 0x22C24C..0x22C484: instantiate a 0x24-byte object,
// vtable chain, read the meta-driven word, nested teardown, delete.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(void* block, void* header);

struct RefObj {
    void* f0;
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
    void* f8;        // +0x08 (string slot)
    Holder mC;       // +0x0C
    Holder m10;      // +0x10
    u32 pad14;
    u32 pad18;
    Holder m1C;      // +0x1C
    Holder m20;      // +0x20
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
RefObj* fn_1_19FE2C(void* slot);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_80218FC0[];
extern char lbl_1_data_332F0[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_22C24C() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->mC.ptr = 0;
        o->m10.ptr = 0;
        o->vt = lbl_80218990;
        o->m1C.ptr = 0;
        o->vt = lbl_80218FC0;
        o->m20.ptr = 0;
        o->vt = lbl_1_data_332F0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_332F0;
        if (o != 0) {
            o->vt = lbl_80218FC0;
            if (&o->m20 != 0) {
                o->m20.release();
            }
            if (o != 0) {
                o->vt = lbl_80218990;
                if (&o->m1C != 0) {
                    o->m1C.release();
                }
                if (o != 0) {
                    o->vt = lbl_80219D14;
                    if (&o->m10 != 0) {
                        o->m10.release();
                    }
                    if (&o->mC != 0) {
                        o->mC.release();
                    }
                    if (o != 0) {
                        o->vt = lbl_1_data_1E2F8;
                        if (&o->f8 != 0 && o->f8 != 0) {
                            RefObj* h = (RefObj*)fn_1_19FE2C(&o->f8);
                            u32 n = h->refs - 1;
                            h->refs = n;
                            if (n == 0) fn_8006BD54(h->f0, (void*)h);
                        }
                    }
                }
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
