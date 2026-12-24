// main_rel unit .text 0x40D10-0x41198: builds a text node group.
// Offsets, calls and data references were read from the retail disassembly.

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
// VT: object vtable at +4; VT0: vtable at +0
#define VT(o, off) (*(void**)(*(u8**)((u8*)(o) + 4) + (off)))
#define VT0(o, off) (*(void**)(*(u8**)(o) + (off)))

extern "C" {
    extern void* lbl_1_bss_730;
    extern void* lbl_1_bss_4604;
    extern u8 lbl_1_bss_D269;
    extern const f32 lbl_1_rodata_14370;
    extern const f32 lbl_1_rodata_14374;
    extern const f32 lbl_1_rodata_14378;
    extern const f32 lbl_1_rodata_14388;
    extern const f32 lbl_1_rodata_14398;
    extern const f32 lbl_1_rodata_1439C;

    void* fn_1_F765C(void* a);
    s32 fn_80147C6C(void* font, const char* text);
    void* fn_8009001C(void* world);
    void fn_800590E4(void* p);
    void fn_800A66FC(void* m);
    void fn_800A6E80(void* m, f32* v);
    void fn_800A6EE0(void* m, void* v);
    void fn_800A70D8(void* m, const f32* s);
    void fn_1_1E4830(void* font, void* geom, const char* text, u32 colorA, u32 colorB, void* m);
    void* fn_80111DA8(void* world);
    void fn_8005B9F8(void* list, void* value);
    void* fn_800F5AD0(void* world);
    void* fn_8008C8E0(void* world);
    void* fn_80093924(void* world);
    void fn_800A7F1C(void* m, f32* a, f32* b, f32* c);
    void* fn_80094BD8(void* world);
    void fn_800A786C(void* m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
    void fn_80112E94(void* a, void* b);
}

// refcount at +4, low 23 bits
static inline void ref_release(void* o)
{
    if (o != 0) {
        W(o, 4) = W(o, 4) - 1;
        if ((W(o, 4) & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

extern "C" void fn_1_40D10(void** out, void* self, const char* text, void* style, f32* pos)
{
    void* font = fn_1_F765C(style);
    u32 flags = W(font, 0x18) | 4;
    s32 len = fn_80147C6C(font, text);
    void* geom = fn_8009001C(P(lbl_1_bss_730, 0x58));
    ref_release(P(geom, 0xC));
    P(geom, 0xC) = 0;
    ((void (*)(void*, u32*, s32, s32, s32))VT0(geom, 0x74))(geom, &flags, len * 3, 4, 0);
    ((void (*)(void*, s32, s32, s32))VT0(geom, 0x90))(geom, 3, len, 0);

    f32 m[16];
    fn_800A66FC(m);
    fn_800A6E80(m, pos);
    if (lbl_1_bss_D269 != 0) {
        f32 scale[3];
        scale[0] = lbl_1_rodata_14388;
        scale[1] = lbl_1_rodata_14388;
        scale[2] = lbl_1_rodata_14378;
        fn_800A70D8(m, scale);
        fn_800A6EE0(m, pos);
    }
    fn_1_1E4830(font, P(geom, 0xC), text, 0xFF0000FF, 0xFF00FFFF, m);

    void* node = fn_80111DA8(P(lbl_1_bss_730, 0x58));
    fn_8005B9F8(P(node, 0x20), geom);
    void* group = fn_800F5AD0(P(lbl_1_bss_730, 0x58));
    void* list = P(font, 0x14);
    for (s32 i = 0; i < S(list, 8); i++) {
        fn_8005B9F8(P(group, 0x20), ((void**)P(list, 0x10))[i]);
    }
    void* attr = fn_8008C8E0(P(lbl_1_bss_730, 0x58));
    ((void (*)(void*, s32))VT0(attr, 0x74))(attr, 0);
    fn_8005B9F8(P(group, 0x20), attr);

    void* view = fn_80093924(P(lbl_1_bss_730, 0x58));
    f32 v0[3], v1[3], v2[3];
    v0[0] = lbl_1_rodata_14374;
    v0[1] = lbl_1_rodata_14370;
    v0[2] = lbl_1_rodata_14374;
    v1[0] = lbl_1_rodata_14374;
    v1[1] = lbl_1_rodata_14374;
    v1[2] = lbl_1_rodata_14378;
    v2[0] = lbl_1_rodata_14374;
    v2[1] = lbl_1_rodata_14374;
    v2[2] = lbl_1_rodata_14374;
    fn_800A7F1C(m, v2, v1, v0);
    fn_800A66FC(m);
    ((void (*)(void*, f32*))VT0(view, 0x74))(view, m);

    void* proj = fn_80094BD8(P(lbl_1_bss_730, 0x58));
    fn_800A786C(m, lbl_1_rodata_14374, (f32)S(lbl_1_bss_4604, 0x34), (f32)S(lbl_1_bss_4604, 0x38),
                lbl_1_rodata_14374, lbl_1_rodata_14398, lbl_1_rodata_1439C);
    ((void (*)(void*, f32*))VT0(proj, 0x74))(proj, m);
    fn_8005B9F8(P(group, 0x20), view);
    fn_8005B9F8(P(group, 0x20), proj);
    fn_80112E94(group, node);

    *out = group;
    if (*out != 0) {
        W(*out, 4) = W(*out, 4) + 1;
    }
    ref_release(proj);
    ref_release(view);
    ref_release(attr);
    ref_release(group);
    ref_release(node);
    ref_release(geom);
}
