// REL unit .text 0x21C23C..0x21C314: instantiate a 0x44-byte object,
// install lbl_1_data_31A2C, construct the 2-element array at +0x14
// (fn_80007024(ptr, ctor fn_1_F5C4C, dtor 0, size 0x10, count 2)), clear
// the holder at +0x40, read the meta-driven word, release and delete.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vtable;   // 0
    u32 refs;       // 4
};

struct Holder {
    RefObj* ptr;
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
};

struct Obj {
    void* vt;            // +0x00
    u8 pad4[0x14 - 4];
    u8 arr14[0x40 - 0x14];
    Holder m40;          // +0x40
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_1_F5C4C();
extern char lbl_1_data_31A2C[];
extern void* lbl_802329D0;
}

extern "C" void* fn_1_21C23C() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x44, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_31A2C;
        fn_80007024((char*)o + 0x14, (void*)fn_1_F5C4C, 0, 0x10, 2);
        o->m40.ptr = 0;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = lbl_1_data_31A2C;
        if (&o->m40 != 0) {
            o->m40.release();
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
