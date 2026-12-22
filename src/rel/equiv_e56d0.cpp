// REL unit .text 0xE56D0..0xE6C20 (HUD): fn_1_E56D0, the HUD element factory.
// It tests the requested element name against a long table of name strings
// (lbl_1_data_127D0 + offset), creates the child through the HUD manager's
// vtable slot 0x1C and finishes configuring it, then appends it to the
// manager's element array at +0x14 (count +0x334).
// Every field offset, call argument and data symbol was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0e4ac0.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))

typedef void* (*GetFn)(void*, s32);
typedef void* (*GetFn9)(void*, s32, void*, void*, void*, f32, f32, f32);
#define MGR() ((void**)P(arg0, 0))
#define GET(m, id) ((GetFn)(*(void***)(m))[7])((void*)(m), (id))

extern "C" u8 lbl_1_data_127D0[];
extern "C" u8 lbl_1_data_13398[];
extern "C" u8 lbl_1_data_13500[];
extern "C" u8 lbl_1_data_13FD8[];
extern "C" u8 lbl_1_data_1400C[];
extern "C" u8 lbl_1_data_14040[];
extern "C" u8 lbl_1_data_14074[];
extern "C" u8 lbl_1_data_140A8[];
extern "C" u8 lbl_1_data_140DC[];
extern "C" u8 lbl_1_data_14144[];
extern "C" u8 lbl_1_data_14178[];
extern "C" u8 lbl_1_data_141AC[];
extern "C" u8 lbl_1_data_14214[];
extern "C" u8 lbl_1_data_14248[];
extern "C" u8 lbl_1_data_1427C[];
extern "C" u8 lbl_1_data_142B0[];
extern "C" u8 lbl_1_data_142E4[];
extern "C" u8 lbl_1_data_14318[];
extern "C" u8 lbl_1_data_14508[];
extern "C" u8 lbl_1_data_14570[];
extern "C" u8 lbl_1_data_147D0[];
extern "C" u8 lbl_1_data_14D88[];
extern "C" u8 lbl_1_data_150A0[];
extern "C" u8 lbl_1_data_15100[];
extern "C" u8 lbl_1_data_15134[];
extern "C" u8 lbl_1_data_1529C[];
extern "C" u8 lbl_1_data_152D8[];
extern "C" u8 lbl_1_data_15310[];
extern "C" u8 lbl_1_data_1543C[];
extern "C" u8 lbl_1_data_157D0[];
extern "C" u8 lbl_1_data_15808[];
extern "C" u8 lbl_1_data_15850[];
extern "C" u8 lbl_1_data_16264[];
extern "C" u8 lbl_1_data_1629C[];
extern "C" u8 lbl_1_data_16B08[];
extern "C" u8 lbl_1_data_16B3C[];
extern "C" u8 lbl_1_data_16B70[];
extern "C" u8 lbl_1_data_16BA4[];
extern "C" u8 lbl_1_data_16D7C[];
extern "C" f32 lbl_1_rodata_15970;
extern "C" f32 lbl_1_rodata_15978;
extern "C" f32 lbl_1_rodata_15980;
extern "C" f32 lbl_1_rodata_15984;
extern "C" f32 lbl_1_rodata_15988;

#define STR(o) ((void*)(lbl_1_data_127D0 + (o)))

extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_80007024(void* a, void* b, s32 c, s32 d, s32 e);
extern "C" void* fn_1_1007C0(void* self, void* mgr);
extern "C" void* fn_1_101038(void* self, void* mgr);
extern "C" void* fn_1_108B30(void* self, void* mgr);
extern "C" void* fn_1_109218(void* self, void* mgr);
extern "C" void* fn_1_10D5B0(void* self, void* mgr);
extern "C" void* fn_1_10E65C(void* self, void* mgr);
extern "C" void* fn_1_113628(void* self, void* mgr);
extern "C" void* fn_1_1146AC(void* self, void* mgr);
extern "C" void fn_1_E6CF4();
extern "C" void* fn_1_E6D40(void* a, s32 b);
extern "C" void* fn_1_EA754(void* self, void* mgr);
extern "C" void* fn_1_EAA84(void* self, void* mgr);
extern "C" void* fn_1_ED4FC(void* self, void* mgr);
extern "C" void* fn_1_EE418(void* self, void* mgr);
extern "C" void* fn_1_EE5E8(void* self, void* mgr);
extern "C" void* fn_1_EFBC4(void* self, void* mgr);
extern "C" void* fn_1_F1794(void* self, void* mgr);
extern "C" void* fn_1_F377C(void* self, void* mgr);
extern "C" void* fn_1_F5AE4(void* self, void* mgr);
extern "C" void* fn_1_FC1A4(void* self, void* mgr);
extern "C" void* fn_1_FCC48(void* self, void* mgr);
extern "C" void* fn_1_FF798(void* self, void* mgr);

extern "C" void* fn_1_E56D0(void* arg0, void* arg1) {
    void* var = 0;

    if (S(arg0, 0x334) == 0xC8)
        return 0;
    if (fn_8003D81C(arg1, STR(0xC0)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0xA8);
        if (c != 0)
            c = fn_1_ED4FC(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0xC8)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x8C);
        if (c != 0)
            c = fn_1_EE5E8(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0xB10)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x78);
        if (c != 0)
            c = fn_1_EE418(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0xB1C)) == 0) {
        void** m = MGR();
        var = GET(m, 0x8C);
        if (var != 0) {
            fn_1_EE5E8(var, m);
            P(var, 4) = lbl_1_data_13398;
            W(var, 0x28) = 0;
        }
    } else if (fn_8003D81C(arg1, STR(0xD0)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x5C);
        if (c != 0)
            c = fn_1_EFBC4(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x300)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x60);
        if (c != 0)
            c = fn_1_101038(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x30C)) == 0) {
        void** m = MGR();
        var = GET(m, 0xC0);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_1400C;
        }
    } else if (fn_8003D81C(arg1, STR(0x284)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0xE4);
        if (c != 0)
            c = fn_1_EA754(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x28C)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x15C);
        if (c != 0)
            c = fn_1_EAA84(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x294)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0xB4);
        if (c != 0)
            c = fn_1_F5AE4(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0xD8)) == 0) {
        void** m = MGR();
        var = GET(m, 0xB0);
        if (var != 0) {
            fn_1_EE5E8(var, m);
            P(var, 4) = lbl_1_data_15310;
            F(var, 0xAC) = 1.0f;
        }
    } else if (fn_8003D81C(arg1, STR(0xE4)) == 0) {
        void** m = MGR();
        var = GET(m, 0x68);
        if (var != 0) {
            fn_1_EFBC4(var, m);
            P(var, 4) = lbl_1_data_15808;
            F(var, 0x5C) = 0.0f;
            F(var, 0x60) = 0.0f;
            F(var, 0x64) = 0.0f;
        }
    } else if (fn_8003D81C(arg1, STR(0xF4)) == 0) {
        void** m = MGR();
        var = GET(m, 0xF0);
        if (var != 0) {
            fn_1_EA754(var, m);
            P(var, 4) = lbl_1_data_157D0;
            F(var, 0xE4) = 0.0f;
            F(var, 0xE8) = 0.0f;
            F(var, 0xEC) = 0.0f;
        }
    } else if (fn_8003D81C(arg1, STR(0x104)) == 0) {
        void** m = MGR();
        var = GET(m, 0xB0);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14318;
        }
    } else if (fn_8003D81C(arg1, STR(0x110)) == 0) {
        void** m = MGR();
        var = GET(m, 0xC0);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_142E4;
            W(var, 0xBC) = 0;
        }
    } else if (fn_8003D81C(arg1, STR(0x120)) == 0) {
        void** m = MGR();
        var = GET(m, 0xB0);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_142B0;
            W(var, 0xA8) = 1;
        }
    } else if (fn_8003D81C(arg1, STR(0x2A0)) == 0) {
        void** m = MGR();
        var = GET(m, 0xC0);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_142B0;
            W(var, 0xA8) = 1;
            P(var, 4) = lbl_1_data_1427C;
        }
    } else if (fn_8003D81C(arg1, STR(0x2AC)) == 0) {
        void** m = MGR();
        var = GET(m, 0x90);
        if (var != 0) {
            fn_1_EE5E8(var, m);
            P(var, 4) = lbl_1_data_150A0;
            W(var, 0x8C) = -1;
            (*(void (**)(void*, s32))((u8*)P(var, 4) + 0x2C))(var, 0);
        }
    } else if (fn_8003D81C(arg1, STR(0x2BC)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x7C);
        if (c != 0)
            c = fn_1_109218(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x128)) == 0) {
        void** m = MGR();
        var = GET(m, 0xAC);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14248;
        }
    } else if (fn_8003D81C(arg1, STR(0x134)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x134);
        if (c != 0)
            c = fn_1_FF798(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x144)) == 0) {
        var = fn_1_E6D40(MGR(), 0);
    } else if (fn_8003D81C(arg1, STR(0x14C)) == 0) {
        void** m = MGR();
        var = GET(m, 0xAC);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14144;
            W(var, 0xA8) = 0;
        }
    } else if (fn_8003D81C(arg1, STR(0x15C)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0xA8);
        if (c != 0) {
            P(c, 0) = m;
            P(c, 4) = lbl_1_data_13500;
            B(c, 8) = 0;
            W(c, 0x1C) = 0;
            P(c, 4) = lbl_1_data_14D88;
            F(c, 0x28) = 480.0f;
            F(c, 0x2C) = 640.0f;
            F(c, 0x30) = 0.0f;
            F(c, 0x34) = 300.0f;
            F(c, 0x38) = 300.0f;
            F(c, 0x3C) = 0.0f;
            F(c, 0x58) = 10.0f;
            F(c, 0x5C) = 0.0f;
            F(c, 0x60) = 0.0f;
            F(c, 0x64) = 1.0f;
            F(c, 0x68) = 1.0f;
            W(c, 0x70) = 0x3E8;
            W(c, 0x74) = 0x3E8;
            void* d = ((GetFn9)(*(void***)(m))[7])(m, 0xA8, &lbl_1_rodata_15978,
                                                   &lbl_1_rodata_15984, &lbl_1_rodata_15980,
                                                   lbl_1_rodata_15988, lbl_1_rodata_15984,
                                                   lbl_1_rodata_15970);
            if (d != 0)
                d = fn_1_ED4FC(d, m);
            P(c, 0x20) = d;
            d = GET(m, 0xA8);
            if (d != 0)
                d = fn_1_ED4FC(d, m);
            P(c, 0x24) = d;
            W(c, 0xA4) = 0;
        }
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x16C)) == 0) {
        void** m = MGR();
        var = GET(m, 0x12C);
        if (var != 0) {
            fn_1_EFBC4(var, m);
            P(var, 4) = lbl_1_data_1629C;
            fn_80007024((u8*)var + 0x5C, &fn_1_E6CF4, 0, 0x14, 0xA);
        }
    } else if (fn_8003D81C(arg1, STR(0x178)) == 0) {
        void** m = MGR();
        var = GET(m, 0x90);
        if (var != 0) {
            fn_1_EFBC4(var, m);
            P(var, 4) = lbl_1_data_147D0;
            W(var, 0x60) = 0;
            W(var, 0x64) = 0;
            W(var, 0x68) = 0;
            W(var, 0x6C) = 0;
            W(var, 0x70) = 0;
            W(var, 0x74) = 0;
            W(var, 0x78) = 0;
            W(var, 0x7C) = 0;
            W(var, 0x80) = -1;
            F(var, 0x84) = -1.0f;
            F(var, 0x88) = -2.0f;
            B(var, 0x8C) = 0;
            B(var, 0x5C) = 1;
        }
    } else if (fn_8003D81C(arg1, STR(0x184)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0xA4);
        if (c != 0)
            c = fn_1_FC1A4(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x194)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x14C);
        if (c != 0)
            c = fn_1_FCC48(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x1A0)) == 0) {
        void** m = MGR();
        var = GET(m, 0x60);
        if (var != 0) {
            fn_1_EFBC4(var, m);
            P(var, 4) = lbl_1_data_15134;
            W(var, 0x5C) = 0;
        }
    } else if (fn_8003D81C(arg1, STR(0x1B0)) == 0) {
        void** m = MGR();
        var = GET(m, 0x70);
        if (var != 0) {
            fn_1_EFBC4(var, m);
            P(var, 4) = lbl_1_data_1543C;
            W(var, 0x60) = 0;
            W(var, 0x6C) = -1;
            W(var, 0x28) = 6;
        }
    } else if (fn_8003D81C(arg1, STR(0x1BC)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x78);
        if (c != 0)
            c = fn_1_1007C0(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x1CC)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0xAC);
        if (c != 0)
            c = fn_1_F1794(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x1DC)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x30);
        if (c != 0)
            c = fn_1_108B30(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x1E8)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0xA4);
        if (c != 0)
            c = fn_1_10D5B0(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x1F0)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14074;
        }
    } else if (fn_8003D81C(arg1, STR(0x1F4)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_15850;
        }
    } else if (fn_8003D81C(arg1, STR(0x204)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_1529C;
        }
    } else if (fn_8003D81C(arg1, STR(0x214)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_152D8;
        }
    } else if (fn_8003D81C(arg1, STR(0x244)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x270);
        if (c != 0)
            c = fn_1_10E65C(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x250)) == 0) {
        void** m = MGR();
        var = GET(m, 0xB0);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_141AC;
        }
    } else if (fn_8003D81C(arg1, STR(0x25C)) == 0) {
        void** m = MGR();
        var = GET(m, 0xAC);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_140DC;
            W(var, 0xA8) = 1;
        }
    } else if (fn_8003D81C(arg1, STR(0x268)) == 0) {
        void** m = MGR();
        var = GET(m, 0xC0);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14178;
            F(var, 0xAC) = 0.0f;
            F(var, 0xB0) = 0.0f;
            F(var, 0xB4) = 0.0f;
            F(var, 0xB8) = 0.5f;
            F(var, 0xBC) = 0.0f;
            B(var, 0xA8) = 0;
        }
    } else if (fn_8003D81C(arg1, STR(0x274)) == 0) {
        void** m = MGR();
        var = GET(m, 0x88);
        if (var != 0) {
            fn_1_EFBC4(var, m);
            P(var, 4) = lbl_1_data_16264;
            F(var, 0x5C) = 0.0002f;
            F(var, 0x60) = 0.0002f;
            F(var, 0x64) = 0.0f;
            F(var, 0x68) = 0.0f;
            F(var, 0x6C) = 0.0f;
            F(var, 0x70) = 0.0f;
            F(var, 0x74) = 0.2f;
            F(var, 0x78) = 0.2f;
            F(var, 0x7C) = 0.0f;
            F(var, 0x80) = 2.0f;
            P(var, 0x84) = 0;
            {
                void* h = P(var, 0x84);
                if (h != 0)
                    HREF(h) += 1;
            }
        }
    } else if (fn_8003D81C(arg1, STR(0xB28)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x110);
        if (c != 0)
            c = fn_1_113628(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0xB34)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14214;
        }
    } else if (fn_8003D81C(arg1, STR(0xB48)) == 0) {
        void** m = MGR();
        var = GET(m, 0x90);
        if (var != 0) {
            fn_1_EE5E8(var, m);
            P(var, 4) = lbl_1_data_13398;
            W(var, 0x28) = 0;
            P(var, 4) = lbl_1_data_15100;
            B(var, 0x8C) = 0;
        }
    } else if (fn_8003D81C(arg1, STR(0x318)) == 0) {
        void** m = MGR();
        var = GET(m, 0x8C);
        if (var != 0) {
            fn_1_EE5E8(var, m);
            P(var, 4) = lbl_1_data_13398;
            W(var, 0x28) = 0;
            P(var, 4) = lbl_1_data_16BA4;
        }
    } else if (fn_8003D81C(arg1, STR(0x2C8)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14040;
        }
    } else if (fn_8003D81C(arg1, STR(0x2D0)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_140A8;
        }
    } else if (fn_8003D81C(arg1, STR(0x2EC)) == 0) {
        void** m = MGR();
        var = GET(m, 0xAC);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_16D7C;
            B(var, 0xA8) = 1;
        }
    } else if (fn_8003D81C(arg1, STR(0x220)) == 0) {
        void** m = MGR();
        var = GET(m, 0x90);
        if (var != 0) {
            fn_1_EE5E8(var, m);
            P(var, 4) = lbl_1_data_16B3C;
            W(var, 0x8C) = -1;
        }
    } else if (fn_8003D81C(arg1, STR(0x234)) == 0) {
        void** m = MGR();
        var = GET(m, 0x90);
        if (var != 0) {
            fn_1_EE5E8(var, m);
            P(var, 4) = lbl_1_data_16B08;
            W(var, 0x8C) = -1;
        }
    } else if (fn_8003D81C(arg1, STR(0xB58)) == 0) {
        void** m = MGR();
        var = GET(m, 0x8C);
        if (var != 0) {
            fn_1_EE5E8(var, m);
            P(var, 4) = lbl_1_data_13398;
            W(var, 0x28) = 0;
            P(var, 4) = lbl_1_data_16B70;
        }
    } else if (fn_8003D81C(arg1, STR(0x2E0)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0x1A8);
        if (c != 0)
            c = fn_1_1146AC(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0xB64)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14570;
        }
    } else if (fn_8003D81C(arg1, STR(0x330)) == 0) {
        void** m = MGR();
        void* c = GET(m, 0xEC);
        if (c != 0)
            c = fn_1_F377C(c, m);
        var = c;
    } else if (fn_8003D81C(arg1, STR(0x33C)) == 0) {
        void** m = MGR();
        var = GET(m, 0xA8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_14508;
        }
    } else if (fn_8003D81C(arg1, STR(0x34C)) == 0) {
        void** m = MGR();
        var = GET(m, 0xB8);
        if (var != 0) {
            fn_1_ED4FC(var, m);
            P(var, 4) = lbl_1_data_13FD8;
            W(var, 0xB4) = 0;
            B(var, 0xA8) = 0;
            W(var, 0xAC) = 0;
            B(var, 0xB0) = 0;
        }
    }
    if (var != 0) {
        P(arg0, 0x14 + S(arg0, 0x334) * 4) = var;
        S(arg0, 0x334) += 1;
    }
    return var;
}
