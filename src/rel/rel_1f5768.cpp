// REL unit .text 0x1F5768..0x1F5880 (fn_1_1F5768, 280 bytes).
//
// Per-frame update of an effect group. The first argument is the owner
// object: its vtable slot at +0x5C returns a signed 64-bit tick count, which
// is divided by 1000000 and scaled by 0.001f into the frame time. When the
// control block's stamp at +0x20 is still negative it is set to the current
// time; the step is max(0, now - stamp), passed to fn_1_1F5004 for each of the
// +0x24 entries of the list at +0x2C (with the owner's block at +0xA4), then
// the stamp is updated and fn_801362B8 finishes the call.
//
// Returns 0 without any work while the global flag lbl_1_bss_59A58 is set.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef long long s64;

extern u8 lbl_1_bss_59A58;

extern "C" {
void fn_1_1F5004(void* entry, void* block, f32 dt);
s32 fn_801362B8(void* owner, void* ctl);
}

struct VvObj;

struct VvObjVt {
    u8 pad00[0x5C];
    s64 (*ticks)(VvObj*);  // 0x5C, signed 64-bit tick count
};

struct VvObj {
    VvObjVt* vtable;  // 0x00
};

struct VvCtl {
    u8 pad00[0x20];
    f32 stamp;   // 0x20: last frame time, negative until first use
    u32 count;   // 0x24
    u8 pad28[4];
    void** list;  // 0x2C
};

extern "C" s32 fn_1_1F5768(VvObj* self, VvCtl* ctl) {
    if (lbl_1_bss_59A58 != 0) {
        return 0;
    }

    s64 ticks = self->vtable->ticks(self);
    f32 now = 0.001f * (f32)(ticks / 1000000LL);

    if (ctl->stamp < 0.0f) {
        ctl->stamp = now;
    }

    f32 elapsed = now - ctl->stamp;
    f32 dt = (0.0f > elapsed) ? 0.0f : elapsed;

    u32 i = 0;
    void** entry = ctl->list;
    while (i < ctl->count) {
        fn_1_1F5004(*entry, (u8*)self + 0xA4, dt);
        i++;
        entry++;
    }

    ctl->stamp = now;
    return fn_801362B8(self, ctl);
}
