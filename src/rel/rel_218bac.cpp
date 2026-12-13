// REL unit .text 0x218BAC..0x218E1C: instantiate a 0x38-byte object,
// vtable chain while clearing +8/+0xC/+0x10/+0x1C/+0x20/+0x34, read the
// meta-driven word, nested teardown releasing holders and the +8
// string (fn_1_19FE2C slot), delete.

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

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

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
extern void* lbl_802329D0;
}

struct Obj {
    void* vt;
    u32 pad4;
    void* f8;
    Holder mC;
    Holder m10;
    u8 pad14[0x1C - 0x14];
    Holder m1C;
    Holder m20;
    u8 pad24[0x34 - 0x24];
    Holder m34;
};

extern "C" {
RefObj* fn_1_19FE2C(void* slot);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_1_data_311F0[];
}

extern "C" void* fn_1_218BAC() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x38, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->mC.ptr = 0;
        o->m10.ptr = 0;
        o->vt = lbl_80218990;
        o->m1C.ptr = 0;
        o->vt = lbl_802155B8;
        o->m20.ptr = 0;
        o->vt = lbl_1_data_311F0;
        o->m34.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_311F0;
        if (&o->m34 != 0) {
            o->m34.release();
        }
        if (o != 0) {
            o->vt = lbl_802155B8;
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
