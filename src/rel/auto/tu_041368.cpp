// main_rel unit .text 0x41368-0x41664: builds the four multi-line text pages.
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
    extern void* lbl_1_bss_4F1B0;
    extern u8 lbl_1_bss_D278;
    extern char lbl_1_data_5050[];
    extern const f32 lbl_1_rodata_14374;
    extern const f32 lbl_1_rodata_143A0;
    extern const f32 lbl_1_rodata_143A4;
    extern const f32 lbl_1_rodata_143A8;
    extern const f32 lbl_1_rodata_143AC;

    void fn_800590E4(void* p);
    void* fn_8012DE5C(void* world);
    void* fn_801134F8(void* world);
    void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
    void* fn_1_9F9C(void* a, void* b);
    void fn_1_13A368(char* dst, const void* src, int size);
    unsigned long strlen(const char*);
    void fn_1_40D10(void** out, void* self, const char* text, void* style, f32* pos);
    void fn_80112E94(void* a, void* b);
    void fn_8012DD04(void* a, void* b);
    void fn_8012DCE0(void* a);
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

extern "C" void fn_1_41368(void* self)
{
    char* data = lbl_1_data_5050;
    void* world = P(lbl_1_bss_730, 0x58);
    ref_release(P(self, 0xC));
    P(self, 0xC) = fn_8012DE5C(world);
    void* page = 0;
    f32 x = lbl_1_bss_D278 != 0 ? lbl_1_rodata_143A0 : lbl_1_rodata_143A4;
    lbl_1_bss_D278 = 0;
    for (s32 i = 0; i < 4; i++) {
        void* w = P(lbl_1_bss_730, 0x58);
        ref_release(page);
        page = fn_801134F8(w);

        char key[0x20];
        char text[0x200];
        fn_1_13A2DC(key, 0x20, data + 0x294, i + 1);
        fn_1_13A368(text, fn_1_9F9C(data + 0x268, key), 0x200);
        s32 start = 0;
        s32 line = 0;
        u32 len = strlen(text);
        for (u32 j = 0; j < len - 1; j++) {
            u8 c = text[j];
            if ((c == '\\' && (text[j + 1] == 'n' || text[j + 1] == 'N')) || j == len - 2) {
                if (c == '\\') {
                    text[j] = 0;
                    text[j + 1] = 0;
                }
                f32 pos[3];
                pos[0] = x;
                pos[1] = lbl_1_rodata_143AC * (f32)line + lbl_1_rodata_143A8;
                pos[2] = lbl_1_rodata_14374;
                void* node;
                fn_1_40D10(&node, self, text + start, data + 0x2A8, pos);
                fn_80112E94(page, node);
                ref_release(node);
                start = j + 2;
                line++;
            }
        }
        fn_8012DD04(P(self, 0xC), page);
        ref_release(page);
        page = 0;
    }
    fn_8012DCE0(P(self, 0xC));
    fn_80112E94(P(lbl_1_bss_4F1B0, 8), P(self, 0xC));
    ref_release(page);
}
