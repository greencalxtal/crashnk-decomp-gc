// REL unit .text 0x17DFF8..0x17E2C8: fn_1_17DFF8.
// Field init callback of the vvInstancedActor class (fn_80057240 fieldInit).
// Attaches the class fields at the meta object lbl_1_bss_49760: each slot
// fetched through fn_80056674 gets its owner's lazily built value (from
// lbl_802329D0->0x34 via fn_800575B0) stored at +0x38, and some slots get a
// flag byte at +0x34 or a fn_80045A94/fn_8001F2FC/fn_8003A1D4 setup call. Ends
// with the fn_80056738 group at lbl_1_data_1E678 + 0x628/0x6BC/0x750.

#include "rel/twins.h"

extern "C" {
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* meta, const void* a, const void* b, const void* c, s32 value);
void fn_80045A94(void* field, s32 value);
void fn_8001F2FC(void* field, s32 value);
void fn_8003A1D4(void* field, float v);
void* fn_800575B0(void* arg);
void fn_1_17DAA8();
extern void* lbl_1_bss_49760;
extern void* lbl_1_bss_49868;
extern void* lbl_1_bss_49738;
extern void* lbl_80239AB0;
extern void* lbl_80239928;
extern void* lbl_802329D0;
extern char lbl_1_data_1E678;
extern float lbl_1_rodata_16FE8;
extern float lbl_1_rodata_16FEC;
}

// Lazily built value of a cache slot: fn_800575B0 of the context's +0x34 word.
static inline void* lazy_ctx34(void** slot) {
    if (*slot == 0) {
        *slot = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    }
    return *slot;
}

// Gives the field at +0x38 the cached value and the flag byte at +0x34 = 1.
static inline void set_cached(void* field, void** slot) {
    *(void**)((char*)field + 0x38) = lazy_ctx34(slot);
    *((u8*)field + 0x34) = 1;
}

extern "C" void fn_1_17DFF8() {
    u8* base = (u8*)&lbl_1_data_1E678;
    void* meta = lbl_1_bss_49760;
    s32 count = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(base + 0x364), 0x25);

    u8* f = (u8*)fn_80056674(meta, count);
    *(void**)(f + 0x38) = lazy_ctx34(&lbl_1_bss_49868);

    fn_80045A94(fn_80056674(meta, count + 8), 0x64);

    *(void**)((char*)fn_80056674(meta, count + 0xA) + 0x34) = (void*)&fn_1_17DAA8;
    fn_8001F2FC(fn_80056674(meta, count + 0xC), 1);

    fn_8003A1D4(fn_80056674(meta, count + 0xF), lbl_1_rodata_16FE8);
    fn_80045A94(fn_80056674(meta, count + 0x12), -1);

    f = (u8*)fn_80056674(meta, count + 0x13);
    *(void**)(f + 0x38) = lazy_ctx34(&lbl_1_bss_49738);

    f = (u8*)fn_80056674(meta, count + 0x14);
    *(void**)(f + 0x38) = lazy_ctx34(&lbl_1_bss_49760);

    fn_8001F2FC(fn_80056674(meta, count + 0x1B), 1);

    f = (u8*)fn_80056674(meta, count + 0x1E);
    set_cached(f, &lbl_80239AB0);

    f = (u8*)fn_80056674(meta, count + 0x1F);
    set_cached(f, &lbl_80239928);

    fn_8003A1D4(fn_80056674(meta, count + 0x20), lbl_1_rodata_16FEC);

    ((u8*)fn_80056674(meta, count + 0x23))[0x26] = 0;

    f = (u8*)fn_80056674(meta, count + 0x24);
    fn_80045A94(f, -1);
    f[0x26] = 0;

    fn_80056738(meta, base + 0x628, base + 0x6BC, base + 0x750, count);
}
