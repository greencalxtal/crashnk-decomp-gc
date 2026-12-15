// REL unit .text 0x10CB94..0x10D580 (HUD: speedometer, minimap, loading):
// the speedometer widget setup and the per-frame blink/format helpers.
// fn_1_10CB94 builds the four speedometer quads and their UVs,
// fn_1_10D200 blinks the widget, fn_1_10D364/10D420/10D4D0 format the
// lap time, best time and speed strings.
// Every field offset, call argument and data symbol was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_10ad5c.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

#define VT(o, slot) (*(void**)((u8*)(o) + (slot)))
#define CALL0(o, slot) ((void (*)(void*))VT(o, slot))((void*)(o))
#define CALLB(o, slot) ((u8 (*)(void*))VT(o, slot))((void*)(o))

extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_4604;
extern "C" u8 lbl_1_bss_4610[];
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_E78;
extern "C" u8 lbl_1_data_162D8[];
extern "C" u8 lbl_1_data_163B0[];
extern "C" u8 lbl_1_rodata_15EE0[];
extern "C" f32 lbl_1_rodata_15F40;
extern "C" f32 lbl_1_rodata_15F4C;

extern "C" void fn_800590E4(void* p);
extern "C" void* fn_800CC6E4(s32 a);
extern "C" void* fn_800DE390(s32 a);
extern "C" void** fn_800E02FC();
extern "C" void fn_800A66FC(void* a, void* b, void* c, void* d, f32 e, f32 f, f32 g, f32 h, f32 i);
extern "C" void fn_800A6E80(void* a, void* b, void* c, f32 d);
extern "C" void fn_800A786C(void* a, void* b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h);
extern "C" void GXSetDispCopySrc(s32 a, s32 b, u16 c, s32 d);
extern "C" void GXSetDispCopyDst(u16 a, s32 b);
extern "C" void fn_1_13A2DC(void* dst, void* size, void* fmt, ...);
extern "C" void fn_1_13A368(void* dst, void* fmt, s32 n);
extern "C" s32 fn_1_9F9C(void* a, void* b);
extern "C" s32 fn_1_AE5EC(s32 a);
extern "C" u8* fn_1_AE730(s32 a);
extern "C" u8* fn_1_AE760(s32 a);
extern "C" void* fn_1_F765C(s32 a);
extern "C" s32 fn_80147C6C(void* a, void* b, s32 c, s32 d);
extern "C" void fn_1_10A750(void* out, void* a, void* b, s32 c, u32 d, u32 e, s32 f);
extern "C" void fn_1_10AE50(void* out, u8* a, s32 b, void* c);
extern "C" void fn_1_1E4284(void* a, s32 b, s32 c, f32 d);
extern "C" void fn_1_1E4830(void* a, void* b, void* c, f32 d, f32 e, void* f);

// Retail home is the tu_10ad5c unit (0x10AD5C), outside this unit's
// 0x10CB94..0x10D580 range: keep it static so the --non-matching link
// does not duplicate the auto object's global definition.
static void fn_1_10AD5C(void* arg0, s32 arg1) {
    void* h = 0;

    fn_1_10A750(&h, arg0, lbl_1_data_163B0, S(arg0, 0x1C), 0xFF0000FF, 0xFF00FFFF, arg1);
    if (h != 0)
        HREF(h) += 1;
    REL(P(arg0, 0x18));
    P(arg0, 0x18) = h;
    REL(h);
    fn_1_1E4284(P(arg0, 0x18), S(arg0, 0x1C), 0, 1.0f);
    S(arg0, 4) = 0;
    S(arg0, 8) = 0;
}

extern "C" void fn_1_10CB94(void*** arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                            void** arg5, s32 arg6) {
    void** sys = fn_800E02FC();
    void** obj;
    f32 xy[2];
    f32 uv[2];
    s32 sx;
    s32 sy;
    s32 step;
    s32 i;
    s32 v;

    REL(P(arg0, 0));
    P(arg0, 0) = fn_800CC6E4(arg6);
    obj = (void**)P(arg0, 0);
    ((void (*)(void*, void*, s32, s32, s32, s32))VT(obj, 0x54))(obj, arg5, arg1, arg2, arg3, arg4);
    P(arg0, 4) = ((void* (*)(void*, s32, s32, s32, s32, s32))VT(sys, 0x1D0))(sys, arg3, arg4, S(obj, 0x2C), 0, 0);
    ((void (*)(void*, void*, void*))VT(sys, 0x200))(sys, P(arg0, 4), obj);
    ((void (*)(void*, void*, s32, s32))VT(sys, 0x210))(sys, P(arg0, 4), 0, 0);

    v = 0;
    v = 1;
    v = 1;
    v = 0x10001;
    REL(P(arg0, 8));
    P(arg0, 8) = fn_800DE390(arg6);
    ((void (*)(void*, void*, s32, s32, void*))VT(P(arg0, 8), 0x54))(P(arg0, 8), &v, 4, 1, sys);

    sx = (s32)(f32)S(lbl_1_bss_4604, 0x34) / 640;
    step = 1;
    if (sx > 1)
        step = sx;
    sy = (s32)(f32)S(lbl_1_bss_4604, 0x38) / 480;
    i = 1;
    if (sy > 1)
        i = sy;

    if (B(lbl_1_bss_4610, 0) != 0) {
        s32 h = arg1 * step;
        f32 dy = (f32)(arg2 * sx);
        f32 y = 70.0f + dy;
        xy[0] = 0.0f;
        xy[1] = y;
        uv[0] = (f32)h;
        ((void (*)(void*, s32, f32*, f32*, f32, f32))VT(P(arg0, 8), 0x68))(P(arg0, 8), 0, xy, &lbl_1_rodata_15F40, dy, 70.0f);
        h = step * (arg1 + arg3);
        xy[0] = y;
        xy[1] = 0.0f;
        uv[0] = (f32)h;
        ((void (*)(void*, s32, f32*, f32))VT(P(arg0, 8), 0x68))(P(arg0, 8), 1, uv, (f32)h);
        dy = (f32)(sx * (arg2 + arg4));
        y = 70.0f + dy;
        xy[0] = 0.0f;
        xy[1] = y;
        uv[0] = (f32)h;
        ((void (*)(void*, s32, f32*, f32*, f32, f32))VT(P(arg0, 8), 0x68))(P(arg0, 8), 2, xy, &lbl_1_rodata_15F4C, dy, 70.0f);
        xy[0] = y;
        xy[1] = 0.0f;
        uv[0] = (f32)h;
        ((void (*)(void*, s32, f32*, f32))VT(P(arg0, 8), 0x68))(P(arg0, 8), 3, uv, (f32)h);
    } else {
        s32 h = arg1 * step;
        f32 dy = (f32)(arg2 * i);
        f32 y = 70.0f + dy;
        xy[0] = 0.0f;
        xy[1] = y;
        uv[0] = (f32)h;
        ((void (*)(void*, s32, f32*, f32*, f32, f32))VT(P(arg0, 8), 0x68))(P(arg0, 8), 0, xy, &lbl_1_rodata_15F40, dy, 70.0f);
        h = step * (arg1 + arg3);
        xy[0] = y;
        xy[1] = 0.0f;
        uv[0] = (f32)h;
        ((void (*)(void*, s32, f32*, f32))VT(P(arg0, 8), 0x68))(P(arg0, 8), 1, uv, (f32)h);
        dy = (f32)(i * (arg2 + arg4));
        y = 70.0f + dy;
        xy[0] = 0.0f;
        xy[1] = y;
        uv[0] = (f32)h;
        ((void (*)(void*, s32, f32*, f32*, f32, f32))VT(P(arg0, 8), 0x68))(P(arg0, 8), 2, xy, &lbl_1_rodata_15F4C, dy, 70.0f);
        xy[0] = y;
        xy[1] = 0.0f;
        uv[0] = (f32)h;
        ((void (*)(void*, s32, f32*, f32))VT(P(arg0, 8), 0x68))(P(arg0, 8), 3, uv, (f32)h);
    }
    xy[0] = 0.0f;
    xy[1] = 0.0f;
    ((void (*)(void*, s32, s32, f32*))VT(P(arg0, 8), 0xBC))(P(arg0, 8), 0, 0, xy);
    uv[0] = 1.0f;
    uv[1] = 0.0f;
    ((void (*)(void*, s32, s32, f32*, f32))VT(P(arg0, 8), 0xBC))(P(arg0, 8), 0, 1, uv, 1.0f);
    xy[0] = 0.0f;
    xy[1] = 1.0f;
    ((void (*)(void*, s32, s32, f32*, f32))VT(P(arg0, 8), 0xBC))(P(arg0, 8), 0, 2, xy, 0.0f);
    uv[0] = 1.0f;
    uv[1] = 1.0f;
    ((void (*)(void*, s32, s32, f32*))VT(P(arg0, 8), 0xBC))(P(arg0, 8), 0, 3, uv);
}

extern "C" void fn_1_10D200(void* arg0, u8 arg1) {
    void* g;
    u8 want;

    g = lbl_1_bss_E78;
    S(arg0, 8) -= S(P(lbl_1_bss_84C0, 8), 8);
    want = 0;
    if (g != 0 && B(g, 0x5DC8) != 0 && B(g, 0x5DD0) == 0)
        want = 1;
    if (g == 0 || arg1 == want) {
        if (S(arg0, 8) < 0) {
            S(arg0, 4) ^= 1;
            if (S(arg0, 4) != 0)
                S(arg0, 8) = S(lbl_1_rodata_15EE0, 0);
            else
                S(arg0, 8) = S(lbl_1_rodata_15EE0, 4);
            {
                void** t = (void**)P(P(arg0, 0x18), 8);
                ((void (*)(void*, s32, s32))VT(t, 0x64))(t, 0x20, S(arg0, 4) == 0);
            }
            CALL0(fn_800E02FC(), 0x2AC);
            while (CALLB(fn_800E02FC(), 0x2A4) == 0) {
            }
            CALL0(P(P(arg0, 0xC), 8), 0x58);
            CALL0(P(P(arg0, 0xC), 8), 0x5C);
            CALL0(fn_800E02FC(), 0x2A8);
        }
    }
}

extern "C" s32 fn_1_10D364(u8* arg1, void* arg2, s32 arg3) {
    s32 secs = S(lbl_1_bss_28B0, 0x1A4);
    s32 t = fn_1_9F9C(lbl_1_data_162D8 + 0xC4, lbl_1_data_162D8 + 0x1C8);

    if (secs > 0)
        fn_1_13A2DC(arg1, arg2, lbl_1_data_162D8 + 0x1D8, t, secs / 60, secs % 60);
    else
        fn_1_13A2DC(arg1, arg2, lbl_1_data_162D8 + 0x1E4, t,
                    fn_1_9F9C(lbl_1_data_162D8 + 0xC4, lbl_1_data_162D8 + 0x1EC));
    return (s32)arg1;
}

extern "C" s32 fn_1_10D420(u8* arg1, void* arg2, s32 arg3) {
    s32 n = S(lbl_1_bss_28B0, 0x1A0);
    s32 t = fn_1_9F9C(lbl_1_data_162D8 + 0xC4, lbl_1_data_162D8 + 0x1F8);

    if (n > 0)
        fn_1_13A2DC(arg1, arg2, lbl_1_data_162D8 + 0x208, t, n);
    else
        fn_1_13A2DC(arg1, arg2, lbl_1_data_162D8 + 0x1E4, t,
                    fn_1_9F9C(lbl_1_data_162D8 + 0xC4, lbl_1_data_162D8 + 0x1EC));
    return (s32)arg1;
}

extern "C" s32 fn_1_10D4D0(u8* arg1, void* arg2, s32 arg3) {
    s32 n = S(lbl_1_bss_28B0, 0x19C);
    s32 t = fn_1_9F9C(lbl_1_data_162D8 + 0xC4, lbl_1_data_162D8 + 0x210);

    if (n > 0)
        fn_1_13A2DC(arg1, arg2, lbl_1_data_162D8 + 0x208, t, n);
    else
        fn_1_13A2DC(arg1, arg2, lbl_1_data_162D8 + 0x1E4, t,
                    fn_1_9F9C(lbl_1_data_162D8 + 0xC4, lbl_1_data_162D8 + 0x1EC));
    return (s32)arg1;
}
