// REL unit .text 0x1BC1E8..0x1BC394:
//   fn_1_1BC1E8(arg0): sets the byte at arg0+0x10/+0x11, takes the mask
//     from fn_1_1B1AA0(arg0+0x10), then for 6 table entries (8-byte
//     pairs at lbl_1_data_255BC) and j in 0..3: slot =
//     fn_1_208DC(lbl_1_bss_7178, j); when slot and its vtable slot 11
//     (+0x2C) byte result are nonzero, takes slot 13 (+0x34) of slot
//     with entry word 0 (a 64-bit register-pair result); when the
//     high word of the result is positive it either calls
//     fn_1_1CA9EC(lbl_1_bss_4FD8C) (mask bit j set and the global's +4
//     word nonzero) or fn_1_1A2170(arg0+0x10, j, entry word 1, 1)
//     then (..., 0). Finally fn_1_1A34B4(arg0+0x10).
//   fn_1_1BC32C(arg0): fn_1_1B03F4(0), fn_1_1BDDE0(arg0),
//     fn_1_1BDDB4(arg0), then vtable slot 21 (+0x54) of arg0+0x3C and
//     fn_1_1BE8E4 on it when non-null.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;

extern "C" {
extern s32 lbl_1_bss_7178;
extern void* lbl_1_bss_4FD8C;
extern char lbl_1_data_255BC[];
s32 fn_1_1B1AA0(void* a);
u8* fn_1_208DC(void* self, s32 index);
void fn_1_1CA9EC(void* a);
void fn_1_1A2170(void* a, s32 b, s32 c, s32 d);
void fn_1_1A34B4(void* a);
void fn_1_1B03F4(s32 a);
void fn_1_1BDDE0(void* a);
void fn_1_1BDDB4(void* a);
void fn_1_1BE8E4(void* a);
}

struct Holder {
    u8 pad0[0x10];
    char* f10;  // 0x10
};

struct ObjBC {
    u8 pad0[0x3C];
    void* f3C;  // 0x3C
};

extern "C" void fn_1_1BC1E8(Holder* arg0) {
    char* inner = *(char**)((char*)arg0 + 0x10);
    *(u8*)(inner + 0x11) = 1;
    s32 mask = fn_1_1B1AA0(inner);
    for (s32 i = 0; i < 6; i++) {
        s32* entry = (s32*)(lbl_1_data_255BC + i * 8);
        for (s32 j = 0; j < 4; j++) {
            void** slot = (void**)fn_1_208DC((void*)(u32)lbl_1_bss_7178, j);
            if (slot != 0) {
                void** vt = *(void***)slot;
                u8 res = ((u8 (*)(void**))vt[0x2C / 4])(slot);
                if (res != 0) {
                    u64 val = ((u64 (*)(void**, s32))vt[0x34 / 4])(slot, entry[0]);
                    if ((s32)(val >> 32) > 0) {
                        if (*(s32*)((char*)lbl_1_bss_4FD8C + 4) != 0) {
                            if (((1 << j) & mask) != 0) {
                                fn_1_1CA9EC(lbl_1_bss_4FD8C);
                            }
                        } else {
                            char* in2 = *(char**)((char*)arg0 + 0x10);
                            fn_1_1A2170(in2, j, entry[1], 1);
                            char* in3 = *(char**)((char*)arg0 + 0x10);
                            fn_1_1A2170(in3, j, entry[1], 0);
                        }
                    }
                }
            }
        }
    }
    fn_1_1A34B4(*(char**)((char*)arg0 + 0x10));
}

extern "C" void fn_1_1BC32C(ObjBC* arg0) {
    fn_1_1B03F4(0);
    fn_1_1BDDE0(arg0);
    fn_1_1BDDB4(arg0);
    void* obj = arg0->f3C;
    if (obj != 0) {
        void** vt = *(void***)obj;
        ((void (*)(void*))vt[0x54 / 4])(obj);
        fn_1_1BE8E4(obj);
    }
}
