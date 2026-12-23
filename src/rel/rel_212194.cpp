// main_rel unit .text 0x212194-0x2123C8
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

extern "C" u32 lbl_1_bss_5D4EC;

extern "C" {
extern char lbl_1_data_30454[];
extern char lbl_1_data_2FFEC[];
extern char lbl_1_data_309F0[];
}

struct SourceA : ObjBase {
    RefT r8;
    u32 fC;
    u8 pad10[0x18 - 0x10];
    SourceA() {
        vt = (void**)lbl_1_data_30454;
        r8.p = 0;
        fC = 0;
    }
    ~SourceA() { vt = (void**)lbl_1_data_30454; }
};

struct SourceB : SourceA {
    u32 f18;
    u8 pad1C[0x48 - 0x1C];
    RefT r48;
    SourceB() {
        vt = (void**)lbl_1_data_2FFEC;
        f18 = 0;
        r48.p = 0;
    }
    ~SourceB() { vt = (void**)lbl_1_data_2FFEC; }
};

struct SourceC : SourceB {
    u8 pad4C[0x54 - 0x4C];
    RefT r54;
    SourceC() {
        vt = (void**)lbl_1_data_309F0;
        r54.p = 0;
    }
    ~SourceC() { vt = (void**)lbl_1_data_309F0; }
};

struct MetaS16 {
    u8 pad0[0x14];
    short f14;
};

#pragma opt_propagation off
extern "C" void fn_1_212194() {
    u32& slot = lbl_1_bss_5D4EC;
    u32 current = slot;
    void* m = (void*)current;
    char* str = lbl_1_data_2F010;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xC0C, 7);
    MetaS16* m16 = (MetaS16*)fn_80056674(m, idx + 2);
    m16->f14 = 0x10;
    m16 = (MetaS16*)fn_80056674(m, idx + 3);
    m16->f14 = 0x28;
    m16 = (MetaS16*)fn_80056674(m, idx + 4);
    m16->f14 = 0xE;
    m16 = (MetaS16*)fn_80056674(m, idx + 5);
    m16->f14 = 6;
    fn_80056738(m, str + 0xC7C, str + 0xC98, str + 0xCB4, idx);
}
#pragma opt_propagation reset
extern "C" s32 fn_1_21225C() {
    SourceC* p = new SourceC;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
