// REL unit .text 0x18CF18-0x18CFFC (fn_1_18CF18): registers three fields on the
// metaobject lbl_1_bss_4A10C after its current field count: a getter stored at
// +0x34 of the first, and the lazily filled slot lbl_1_bss_4A11C stored at +0x38
// of the third (marked with +0x34 = 1).

typedef unsigned char u8;
typedef signed int s32;

#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define U8(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern void* lbl_1_bss_4A10C;
extern void* lbl_1_bss_4A11C;
extern void* lbl_802329D0;
extern u8 lbl_1_data_20160[];
extern s32 fn_80056B18(void* meta);
extern void fn_800566BC(void* meta, const char* name, s32 count);
extern void* fn_80056674(void* meta, s32 index);
extern void fn_80056738(void* object, void* a, void* b, void* c, s32 value);
extern void* fn_800575B0(void* arg);
extern void fn_1_18CC30(void);
}

// Fills *slot from the metaobject the first time it is used.
static void* ensure_slot(void** slot) {
    if (*slot == 0) {
        *slot = fn_800575B0(PTR(lbl_802329D0, 0x34));
    }
    return *slot;
}

static void set_entry(void* obj, void* value) {
    PTR(obj, 0x38) = value;
    U8(obj, 0x34) = 1;
}

extern "C" void fn_1_18CF18(void) {
    void* meta = lbl_1_bss_4A10C;
    u8* base = lbl_1_data_20160;
    s32 count = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(base + 0x794), 3);

    void* obj = fn_80056674(meta, count);
    PTR(obj, 0x34) = (void*)fn_1_18CC30;

    obj = fn_80056674(meta, count + 2);
    set_entry(obj, ensure_slot(&lbl_1_bss_4A11C));

    fn_80056738(meta, base + 0x7AC, base + 0x7B8, base + 0x7C4, count);
}
