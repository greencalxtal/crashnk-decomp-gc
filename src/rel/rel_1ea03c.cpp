// REL unit .text 0x1EA03C..0x1EA2EC: create-read-delete of a 0x268-byte SplitInfoManager object.
#include "rel/vv_scene.h"

extern "C" {
extern char lbl_1_data_240CC[];
extern char lbl_1_data_2B18C[];
// MSL __construct_array / __destroy_arr.
void fn_80007024(void* p, void* ctor, void* dtor, u32 size, u32 n);
void fn_80006FAC(void* p, void* dtor, u32 size, u32 n);
void fn_1_1EA2F8();
void fn_1_E42A4();
void fn_1_1DAC08();
void fn_1_1EA2EC();
void fn_1_19D720();
}

#pragma always_inline on
struct ArrayA {
    void* p[4];
    ArrayA() { fn_80007024(this, (void*)fn_1_1EA2F8, (void*)fn_1_E42A4, 4, 4); }
    ~ArrayA() { fn_80006FAC(this, (void*)fn_1_E42A4, 4, 4); }
};

struct ArrayB {
    u8 p[0x100];
    ArrayB() { fn_80007024(this, (void*)fn_1_1DAC08, 0, 0x40, 4); }
};

struct ArrayC {
    void* p[4];
    ArrayC() { fn_80007024(this, (void*)fn_1_1EA2EC, (void*)fn_1_19D720, 4, 4); }
    ~ArrayC() { fn_80006FAC(this, (void*)fn_1_19D720, 4, 4); }
};

struct Base : SceneBase {
    Base() { vt = (void**)lbl_1_data_240CC; }
    ~Base() { vt = (void**)lbl_1_data_240CC; }
};

// Only stores the vtable; the members live in Obj so the store precedes them.
struct Mid : Base {
    Mid() { vt = (void**)lbl_1_data_2B18C; }
};

struct Obj : Mid {
    u8 padC[0x14 - 0xC];
    ArrayA a14;                          // 0x14
    ArrayB a24, a124;                    // 0x24
    ArrayC a224, a234;                   // 0x224
    u32 pad244;
    ArrayHandle h248, h24C, h250, h254;  // 0x248
    u8 pad258[0x268 - 0x258];
    Obj() {
        h248.p = 0;
        h24C.p = 0;
        h250.p = 0;
        h254.p = 0;
    }
    ~Obj() { vt = (void**)lbl_1_data_2B18C; }
};

extern "C" u32 fn_1_1EA03C() {
    Obj* obj = new Obj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
