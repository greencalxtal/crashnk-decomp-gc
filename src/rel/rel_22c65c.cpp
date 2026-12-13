// REL unit .text 0x22C65C..0x22C7BC: instantiate a 0x20-byte object,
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
    void* f8;        // +0x08 (string data)
    u32 padC;
    Holder m10;      // +0x10
    Holder m14;      // +0x14
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char lbl_1_data_1E2F8[];
extern char lbl_1_data_240CC[];
extern char lbl_1_data_336E0[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_22C65C() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_1_data_240CC;
        o->vt = lbl_1_data_336E0;
        o->m10.ptr = 0;
        o->m14.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_336E0;
        if (&o->m14 != 0) {
            o->m14.release();
        }
        if (&o->m10 != 0) {
            o->m10.release();
        }
        if (o != 0) {
            o->vt = lbl_1_data_240CC;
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
        __dl__8igObjectFPv(o);
    }
    return result;
}
