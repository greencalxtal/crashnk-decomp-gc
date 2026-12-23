// REL unit .text 0x19C7E0..0x19C92C: fills a holder with the MyMenuSliderComponent
// object that fn_80057240 registers in bss slot 0x640 (flags at 0x4B9/0x4BA are
// set on first use). Refcounted like rel/rel_19c644.cpp.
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

extern "C" char lbl_1_data_23B88[];
extern "C" void igGuiComponent_getMetaObject(void);
extern "C" void fn_1_19C0DC(void);
extern "C" void fn_1_19C92C(void);
extern "C" void fn_1_19C644(void);
extern "C" void fn_1_19C980(void);

extern "C" void fn_1_19C7E0(Holder* out) {
    u8* bss = lbl_1_bss_4A4F8;
    RefObj* obj = 0;
    init_flags(bss);
    fn_80057240(&obj, 0, bss + 0x640, (void*)igGuiComponent_getMetaObject, (void*)fn_1_19C0DC,
                (void*)fn_1_19C92C, lbl_1_data_23B88, 0x28,
                (void*)fn_1_19C644, 0, (void*)fn_1_19C980, 0, 0);
    publish(out, obj);
}
