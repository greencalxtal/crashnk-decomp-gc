// REL unit .text 0xB5E3C..0xB617C: object setup (B5E3C, B5F04), teardown (B5F04),
// a 0x40-slot accumulate (B5F94), a bit writer (B5FBC) and a pointer clear (B6164).
// shortcut: fn_1_B5E3C passes 0.0f for the two float args of fn_1_169C94 (retail passes the caller's f1/f2, never set here).
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern char lbl_1_data_B2F0;
extern char lbl_1_data_10F10;
extern "C" void* lbl_1_bss_84C0;
extern "C" void fn_1_169C94(void* self, void* a, void* b, void* v, f32 f1, f32 f2);
extern "C" void fn_1_AE7C0(void* p);
extern "C" void fn_1_AE80C(void* p, int flag);
extern "C" void fn_1_169CFC(void* self, s32 a1);
extern "C" u8 fn_1_5744C(void* self);
extern "C" void fn_80006E00(void* p);

// Writes the low n bits of v at the writer's bit cursor (LSB-first); past the limit nothing is written.
static void wrn(char* wr, u32 v, u32 n) {
    u32 pos = *(u32*)(wr + 0x10);
    if (pos + n > *(u32*)(wr + 8)) {
        return;
    }
    u8* buf = *(u8**)(wr + 4);
    for (u32 i = 0; i < n; i++) {
        u32 p = pos + i;
        if ((v >> i) & 1) {
            buf[p >> 3] |= (u8)(1 << (p & 7));
        } else {
            buf[p >> 3] &= (u8)~(1 << (p & 7));
        }
    }
    *(u32*)(wr + 0x10) = pos + n;
}

extern "C" void fn_1_B5E3C(char* self, void* a, void* b, f32* v, void* r7, s32 r8, void* r9) {
    f32 vv[3] = {v[0], v[1], v[2]};
    fn_1_169C94(self, a, b, vv, 0.0f, 0.0f);
    fn_1_AE7C0(self + 0x30);
    *(void**)(self + 4) = (void*)&lbl_1_data_B2F0;
    *(void**)(self + 0x30) = (char*)&lbl_1_data_B2F0 + 0x10;
    *(void**)(self + 4) = (void*)&lbl_1_data_10F10;
    *(void**)(self + 0x30) = (char*)&lbl_1_data_10F10 + 0x10;
    *(s32*)(self + 0x38) = r8;
    *(void**)(self + 0x3C) = r7;
    *(void**)(self + 0x40) = r9;
    *(u8*)(self + 0x44) = fn_1_5744C(r9);
    *(u8*)(self + 0x45) = 0;
    *(u32*)(self + 0x48) = 0;
}

extern "C" char* fn_1_B5F04(char* self, s16 flag) {
    if (self != 0) {
        *(void**)(self + 4) = (void*)&lbl_1_data_10F10;
        *(void**)(self + 0x30) = (char*)&lbl_1_data_10F10 + 0x10;
        *(void**)(self + 4) = (void*)&lbl_1_data_B2F0;
        *(void**)(self + 0x30) = (char*)&lbl_1_data_B2F0 + 0x10;
        fn_1_AE80C(self + 0x30, 0);
        fn_1_169CFC(self, 0);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" s32 fn_1_B5F94(char* self) {
    char* m = (char*)lbl_1_bss_84C0;
    char* p = *(char**)(m + 4);
    *(u32*)(self + 0x48) += *(u32*)(p + 8);
    return 0;
}

extern "C" void fn_1_B5FBC(char* self, char* wr) {
    u8 flag = *(u8*)(self + 0x44);
    wrn(wr, flag != 0, 1);
    char* child = *(char**)(self + 0x40);
    u32 v = child ? *(u8*)(child + 8) : 0;
    wrn(wr, v, 6);
}

extern "C" void fn_1_B6164(char* self, u32 x) {
    if (x == *(u32*)(self + 0x40)) {
        *(u32*)(self + 0x40) = 0;
    }
}
