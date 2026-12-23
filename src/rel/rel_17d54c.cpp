// REL unit .text 0x17D54C..0x17D5BC: instantiate of vvInstancedNodeTraversed.

typedef unsigned long u32;
typedef signed long s32;

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800A66FC(void* p);
extern void* lbl_802329D0;
extern void* lbl_1_data_1FA8C[];
}

struct Traversed {
    void** vt;
    u32 rc;
    char mtx[0x58];
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    Traversed() {
        __ct__8igObjectFv(this);
        vt = lbl_1_data_1FA8C;
        fn_800A66FC(mtx);
    }
};

extern "C" s32 fn_1_17D54C() {
    Traversed* p = new Traversed;
    s32 r = *(s32*)((char*)p + *(s32*)((char*)lbl_802329D0 + 0x390));
    delete p;
    return r;
}
