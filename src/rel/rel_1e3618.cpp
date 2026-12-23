// main_rel unit .text 0x1E3618-0x1E36B4

#include "rel/vv_particle.h"

extern "C" {
extern char lbl_8021F44C[];
extern char lbl_8021F3F8[];
extern char lbl_1_data_29AEC[];
void fn_1_F5C4C(void* p);
// __construct_array(ptr, ctor, dtor, size, count)
void fn_80007024(void* ptr, void (*ctor)(void*), void* dtor, u32 size, u32 count);
}

struct ColorChangerBase : ObjBase {
    ColorChangerBase() { vt = (void**)lbl_8021F44C; }
};

struct ColorChanger : ColorChangerBase {
    u8 colors[4][0x10];    // 0x08
    u8 pad48[0x64 - 0x48];
    ColorChanger() {
        vt = (void**)lbl_8021F3F8;
        fn_80007024(colors, fn_1_F5C4C, 0, 0x10, 4);
        vt = (void**)lbl_1_data_29AEC;
    }
};

extern "C" u32 fn_1_1E3618() {
    ColorChanger* obj = new ColorChanger;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    __dl__8igObjectFPv(obj);
    return value;
}
