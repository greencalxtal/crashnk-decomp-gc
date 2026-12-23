// REL unit .text 0x19DB90..0x19DCE4: fills a holder with the object registered
// in bss slot 0x664 (flags at 0x4B9/0x4BA are set on first use). Its stack
// arguments name three callbacks and a data pointer.
// Names are placeholders: only offsets, symbols and callees are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef long s32;

struct RefObj {
    void* vtable;  // 0x00
    u32 refs;      // 0x04
};

struct Holder {
    RefObj* ptr;
};

extern "C" void fn_800590E4(RefObj* o);
extern "C" u8 lbl_1_bss_4A4F8[];
extern "C" void fn_80057240(void* out, s32 zero, void* slot, void* getMeta, void* ctor, void* dtor,
                            void* name, s32 size, void* s0, s32 s1, void* s2, s32 s3, void* s4);

// drops one reference and frees the object at zero
static void release(RefObj* o) {
    if (o != 0) {
        o->refs--;
        if ((o->refs & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

// the flags at +0x4B9 and +0x4BA are set to 1 on the first call
static void init_flags(u8* bss) {
    if ((s8)bss[0x4BA] == 0) {
        bss[0x4B9] = 0;
        bss[0x4BA] = 1;
    }
    if (bss[0x4B9] == 0) {
        bss[0x4B9] = 1;
    }
}

// hands obj to out with one reference, as the retail +1/-1 pairs do
static void publish(Holder* out, RefObj* obj) {
    RefObj* sp24 = obj;
    if (obj != 0) {
        obj->refs++;
    }
    release(obj);
    out->ptr = sp24;
    if (out->ptr != 0) {
        out->ptr->refs++;
    }
    release(sp24);
}

extern "C" char lbl_1_data_23C4C[];
extern "C" char lbl_1_data_23C40[];
extern "C" void fn_1_1E27D8(void);
extern "C" void fn_1_19DD38(void);
extern "C" void fn_1_19DCE4(void);
extern "C" void fn_1_19D9A4(void);
extern "C" void fn_1_19DD48(void);

extern "C" void fn_1_19DB90(Holder* out) {
    u8* bss = lbl_1_bss_4A4F8;
    RefObj* obj = 0;
    init_flags(bss);
    fn_80057240(&obj, 0, bss + 0x664, (void*)fn_1_1E27D8, (void*)fn_1_19DD38,
                (void*)fn_1_19DCE4, lbl_1_data_23C4C, 0x3C,
                (void*)fn_1_19D9A4, 0, (void*)fn_1_19DD48, 0, lbl_1_data_23C40);
    publish(out, obj);
}
