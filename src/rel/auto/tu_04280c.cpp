// main_rel unit .text 0x4280C-0x42CDC: front-end dialog callbacks.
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
    extern u8 lbl_1_data_2034[];
    void* fn_1_136A10(void* a, s32 b);
    void* fn_1_144BDC(void* a, const char* name);
    void fn_1_46078(void* screen, s32 id, void* callback, void* data);

    extern void* lbl_1_bss_730;
    extern void* lbl_1_bss_28B0;
    extern void* lbl_1_bss_1E6F0;
    extern char lbl_1_data_5764[];
    extern char lbl_1_data_5768[];
    extern char lbl_1_data_5770[];
    extern u8 lbl_1_data_577C[];
    void fn_1_7D858(void* a);
    void* fn_1_4ABD0(void);
    void fn_1_4ABF0(void* p);
    void fn_1_7D864(void* a, void* b);
    s32 fn_1_4B37C(char* name, s32 b);
    s32 fn_1_7DA38(void* a);
    void fn_1_4BC60(void* a, s32 b);
    s32 fn_1_42968(void* a, void* data, s32 sel);
    s32 fn_1_42B24(void* a, void* data);
}

static void* open_screen(const char* name)
{
    void* screen = fn_1_144BDC(fn_1_136A10(P(lbl_1_bss_730, 0x54), 0), name);
    ((void (*)(void*, s32))VT(screen, 0x20))(screen, 0);
    ((void (*)(void*, s32))VT(screen, 0x28))(screen, 1);
    return screen;
}

static void set_widget(void* screen, void* obj)
{
    ((void (*)(void*, void*))VT(screen, 0x80))(screen, obj);
}

// widget of size 0x14, base vtable lbl_1_data_2034
static void* new_dialog_widget(s32 value)
{
    void* pool = fn_1_136A10(P(lbl_1_bss_730, 0x54), 0);
    void* obj = ((void* (*)(void*, s32))VT0(pool, 0x1C))(pool, 0x14);
    if (obj != 0) {
        P(obj, 0) = pool;
        P(obj, 4) = lbl_1_data_2034;
        B(obj, 8) = 0;
        W(obj, 0xC) = 5;
        W(obj, 0x10) = 0;
        P(obj, 4) = lbl_1_data_577C;
        S(obj, 0x10) = value - 0x15;
    }
    return obj;
}

static void* swap_state(void)
{
    fn_1_7D858(lbl_1_bss_1E6F0);
    void* m = fn_1_4ABD0();
    fn_1_7D864(lbl_1_bss_1E6F0, m);
    return m;
}

extern "C" s32 fn_1_4280C(void)
{
    void* screen = open_screen(lbl_1_data_5764);
    void* m = swap_state();
    s32 v = fn_1_4B37C(lbl_1_data_5768, 0);
    set_widget(screen, new_dialog_widget(v));
    fn_1_46078(screen, 9, (void*)fn_1_42968, m);
    return 1;
}

extern "C" s32 fn_1_42968(void* a, void* data, s32 sel)
{
    if (sel == 0) {
        fn_1_7D864(lbl_1_bss_1E6F0, data);
    } else {
        fn_1_7D864(lbl_1_bss_1E6F0, 0);
        fn_1_4ABF0(data);
    }
    return 1;
}

extern "C" s32 fn_1_429CC(void)
{
    void* screen = open_screen(lbl_1_data_5764);
    void* m = swap_state();
    s32 v = S(lbl_1_bss_28B0, 0x17C);
    set_widget(screen, new_dialog_widget(v));
    fn_1_46078(screen, 0xA, (void*)fn_1_42B24, m);
    return 1;
}

extern "C" s32 fn_1_42B24(void* a, void* data)
{
    fn_1_7D864(lbl_1_bss_1E6F0, 0);
    fn_1_4ABF0(data);
    return 1;
}

extern "C" s32 fn_1_42B6C(void)
{
    void* screen = open_screen(lbl_1_data_5764);
    s32 v = fn_1_4B37C(lbl_1_data_5768, 0);
    set_widget(screen, new_dialog_widget(v));
    fn_1_46078(screen, 0xE, 0, 0);
    return 1;
}

extern "C" s32 fn_1_42C9C(void)
{
    s32 v = fn_1_7DA38(lbl_1_bss_1E6F0);
    fn_1_4BC60(lbl_1_data_5770, v);
    return 1;
}
