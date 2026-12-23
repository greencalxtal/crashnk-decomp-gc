// REL unit .text 0x18A960-0x18AB7C (fn_1_18A960): fetches five consecutive
// entries (count..count+4) from the metaobject, marks each with its name slot
// value (lbl_1_bss_4A0DC/4A0C8/4A09C/4A0B0, lazily filled), then registers
// four fields with fn_80056738.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores; register
// allocation differs.

typedef unsigned char u8;
typedef signed int s32;

#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define U8(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern void* lbl_1_bss_4A084;
extern void* lbl_1_bss_4A0DC;
extern void* lbl_1_bss_4A0C8;
extern void* lbl_1_bss_4A09C;
extern void* lbl_1_bss_4A0B0;
extern void* lbl_802329D0;
extern u8 lbl_1_data_20160[];
extern s32 fn_80056B18(void* meta);
extern void fn_800566BC(void* meta, const char* name, s32 count);
extern void* fn_80056674(void* meta, s32 index);
extern void fn_80056738(void* object, void* a, void* b, void* c, s32 value);
extern void* fn_800575B0(void* arg);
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

extern "C" void fn_1_18A960(void) {
    void* meta = lbl_1_bss_4A084;
    u8* base = lbl_1_data_20160;
    s32 count = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(base + 0x4DC), 5);

    void* obj = fn_80056674(meta, count);
    set_entry(obj, ensure_slot(&lbl_1_bss_4A0DC));
    obj = fn_80056674(meta, count + 1);
    set_entry(obj, ensure_slot(&lbl_1_bss_4A0DC));
    obj = fn_80056674(meta, count + 2);
    set_entry(obj, ensure_slot(&lbl_1_bss_4A0C8));
    obj = fn_80056674(meta, count + 3);
    set_entry(obj, ensure_slot(&lbl_1_bss_4A09C));
    obj = fn_80056674(meta, count + 4);
    set_entry(obj, ensure_slot(&lbl_1_bss_4A0B0));

    fn_80056738(meta, base + 0x53C, base + 0x550, base + 0x564, count);
}
