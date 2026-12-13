// REL unit .text 0x218734..0x2188E8: instantiate a 0x30-byte object,
// vtable chain while clearing +8/+0xC/+0x10/+0x1C, read the
// meta-driven word, nested teardown releasing +0x1C/+0x10/+0xC refs
// and the +8 string header (fn_8006BD54(block, header)), delete.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(void* block, void* header);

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
    void* f8;        // +0x08 (string data)
    Holder mC;       // +0x0C
    Holder m10;      // +0x10
    u32 pad14;
    u32 pad18;
    Holder m1C;      // +0x1C
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_1_data_31108[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_218734() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x30, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->mC.ptr = 0;
        o->m10.ptr = 0;
        o->vt = lbl_80218990;
        o->m1C.ptr = 0;
        o->vt = lbl_1_data_31108;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_31108;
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
                    if (&o->f8 != 0) {
                        char* p = (char*)o->f8;
                        if (p != 0) {
                            u32* h = (u32*)(p - 8);
                            u32 n = h[1] - 1;
                            h[1] = n;
                            if (n == 0) fn_8006BD54((void*)h[0], (void*)h);
                        }
                    }
                }
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
