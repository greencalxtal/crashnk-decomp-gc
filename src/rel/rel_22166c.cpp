// REL unit .text 0x22166C..0x2218F0: fn_1_22166C, the field setup of the corona
// class. It walks the class's meta fields from the base index, sets their float
// defaults and flags, binds the shared handles of lbl_8023F728, lbl_80239380 and
// lbl_80239928, then registers the field table and the hook fn_1_221910.
#include "rel/vv_ref.h"

struct Field {
    u8 pad0[0x26];
    u8 f26;
    u8 pad27[0x34 - 0x27];
    u8 f34;
    u8 pad35[0x38 - 0x35];
    void* f38;
};

extern "C" {
extern void* lbl_1_bss_5F018;
extern char lbl_1_data_31EB0[];
extern void* lbl_8023F728;
extern void* lbl_80239380;
extern void* lbl_80239928;
void fn_1_221910();
void fn_8001F2FC(void* field, s32 v);
void fn_80045A94(void* field, s32 v);
void fn_8003A1D4(void* field, float v);
void fn_800AEF1C(void* field, float* v);
void fn_80056B24(void* fn);
}

// The shared handle is created on first use from the class pointer's field +0x34.
static void* sharedHandle(void** slot) {
    if (*slot == 0) *slot = (void*)fn_800575B0((u32)*(void**)((char*)lbl_802329D0 + 0x34));
    return *slot;
}

extern "C" void fn_1_22166C() {
    FRt* m = (FRt*)lbl_1_bss_5F018;
    char* fields = lbl_1_data_31EB0;
    s32 base = fn_80056B18(m);
    fn_800566BC(m, fields + 0x1C, 0xE);
    fn_8001F2FC(fn_80056674(m, base), 1);
    fn_80045A94(fn_80056674(m, base + 1), 0x32);
    fn_8003A1D4(fn_80056674(m, base + 2), 0.0f);
    fn_8003A1D4(fn_80056674(m, base + 3), 90.0f);
    float vec[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    fn_800AEF1C(fn_80056674(m, base + 5), vec);
    fn_8003A1D4(fn_80056674(m, base + 6), 99999.0f);
    fn_8003A1D4(fn_80056674(m, base + 7), 100000.0f);

    Field* f8 = (Field*)fn_80056674(m, base + 8);
    f8->f38 = sharedHandle(&lbl_8023F728);
    f8->f26 = 0;
    ((Field*)fn_80056674(m, base + 9))->f26 = 0;
    ((Field*)fn_80056674(m, base + 10))->f26 = 0;

    Field* f11 = (Field*)fn_80056674(m, base + 11);
    f11->f38 = sharedHandle(&lbl_80239380);
    f11->f34 = 1;
    f11->f26 = 0;

    Field* f12 = (Field*)fn_80056674(m, base + 12);
    f12->f38 = sharedHandle(&lbl_80239928);
    f12->f34 = 1;
    f12->f26 = 0;

    Field* f13 = (Field*)fn_80056674(m, base + 13);
    fn_8001F2FC(f13, 1);
    f13->f26 = 0;

    fn_80056738(m, fields + 0xE8, fields + 0x120, fields + 0x158, base);
    fn_80056B24((void*)fn_1_221910);
}
