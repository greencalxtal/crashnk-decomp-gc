// REL unit .text 0x1DCE6C..0x1DCFE8 (VV rendering: ripple texture load).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/vv_particle.h"

// vtable slots by retail byte offset; dXX are fillers.
struct Texture {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual bool load(const char* name);
};
// vtable slots by retail byte offset; dXX are fillers.
struct Sprite {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void set74(s32 v);
    virtual void set78(s32 v);
    virtual void set7C(s32 v);
    virtual void set80(s32 v);
    u8 pad04[0x2C - 4];
    s32 unk2C;    // 0x2C
    u8 pad30[0x3C - 0x30];
    s32 unk3C;    // 0x3C
};

struct Game730 {
    u8 pad00[0x64];
    void* pool;    // 0x64
};

extern "C" {
extern Game730* lbl_1_bss_730;
extern Sprite* lbl_1_bss_54DE0;
extern char lbl_1_data_28860[];
Rt* fn_800CC6E4(void* pool);
Sprite* fn_80097A64(void* pool);
void fn_80097578(Sprite* sprite, Rt* texture, s32 n);

// Same shape as the smoke loader fn_1_1DC39C: the retail call sites of slot
// 0x74 leave stale r5/r6, which the callee ignores.
void fn_1_1DCE6C(void) {
    RefT tex;
    tex.p = fn_800CC6E4(lbl_1_bss_730->pool);
    if (((Texture*)tex.p)->load(lbl_1_data_28860)) {
        lbl_1_bss_54DE0 = fn_80097A64(lbl_1_bss_730->pool);
        lbl_1_bss_54DE0->set74(0);
        lbl_1_bss_54DE0->set78(2);
        lbl_1_bss_54DE0->set7C(0);
        lbl_1_bss_54DE0->set80(0);
        lbl_1_bss_54DE0->unk2C = 0;
        lbl_1_bss_54DE0->set74(1);
        lbl_1_bss_54DE0->set78(1);
        lbl_1_bss_54DE0->unk3C = 1;
        fn_80097578(lbl_1_bss_54DE0, tex.p, 0);
    }
}
}
