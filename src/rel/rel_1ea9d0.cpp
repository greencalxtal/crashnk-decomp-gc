// REL unit .text 0x1EA9D0..0x1EAD6C: SplitInfo field setup, and the
// create-read-delete helper and destructor of the split aware renderer (0x78 bytes).
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58EC8;
extern char lbl_1_data_247B0[];
extern char lbl_1_data_2B060[];
void fn_80045A94(void* field, int value);
// MSL __construct_array / __destroy_arr.
void fn_80007024(void* p, void* ctor, void* dtor, u32 size, u32 n);
void fn_80006FAC(void* p, void* dtor, u32 size, u32 n);
void fn_1_E956C();
void fn_1_11974();
void fn_1_1EAE54();
void fn_1_198E6C();
}

#pragma always_inline on
struct RefZ {
    Rt* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    RefZ() { p = 0; }
    ~RefZ() {
        Rt* o = p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

struct ArrayA {
    void* p[4];
    ArrayA() { fn_80007024(this, (void*)fn_1_E956C, (void*)fn_1_11974, 4, 4); }
    ~ArrayA() { fn_80006FAC(this, (void*)fn_1_11974, 4, 4); }
};

struct ArrayB {
    void* p[4];
    ArrayB() { fn_80007024(this, (void*)fn_1_1EAE54, (void*)fn_1_198E6C, 4, 4); }
    ~ArrayB() { fn_80006FAC(this, (void*)fn_1_198E6C, 4, 4); }
};

struct RendererBase : ObjBase {
    RefZ r8;
    RendererBase() { vt = (void**)lbl_1_data_247B0; }
    ~RendererBase() { vt = (void**)lbl_1_data_247B0; }
};

struct SplitRendererObj : RendererBase {
    RefZ rC;        // 0x0C
    u32 pad10;
    RefZ r14;       // 0x14
    ArrayA a18;     // 0x18
    ArrayB a28;     // 0x28
    RefZ r38, r3C, r40, r44;    // 0x38
    u8 pad48[0x54 - 0x48];
    RefZ r54;       // 0x54
    u8 pad58[0x78 - 0x58];
    SplitRendererObj() { vt = (void**)lbl_1_data_2B060; }
    ~SplitRendererObj() { vt = (void**)lbl_1_data_2B060; }
};

#pragma opt_propagation off
extern "C" void fn_1_1EA9D0() {
    void* meta = lbl_1_bss_58EC8;
    char* d = lbl_1_data_2A5F0;
    s32 base = fn_80056B18(meta, d);
    fn_800566BC(meta, d + 0x290, 4);
    fn_80045A94(fn_80056674(meta, base), 0x280);
    fn_80045A94(fn_80056674(meta, base + 1), 0x1C0);
    fn_80056738(meta, d + 0x2C8, d + 0x2D8,
                d + 0x2E8, base);
}

extern "C" void* fn_1_1EAB50(SplitRendererObj* obj, short flag);

extern "C" u32 fn_1_1EAA70() {
    SplitRendererObj* obj = new SplitRendererObj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    fn_1_1EAB50(obj, 1);
    return value;
}

extern "C" void* fn_1_1EAB50(SplitRendererObj* obj, short flag) {
    if (obj) {
        obj->~SplitRendererObj();
        if (flag > 0) __dl__8igObjectFPv(obj);
    }
    return obj;
}
