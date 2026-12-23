// REL unit .text 0x1D401C..0x1D4238 (from tu_1d401c).
//
// fn_1_1D401C(void): base = &lbl_1_data_27830 (kept in r30); g =
//   *lbl_1_bss_1ED2C; list = *(g+0x18); fn_1_1A2B38(base+0x124) (one
//   argument in the decompiled signature fn_1_1A2B38(char*); r4/r5 at
//   the retail call are leftovers); fn_1_4B4AC(base+0x118, 0);
//   loop i < *(list+8) (reloaded): if fn_1_860D8(list,i) != 0:
//   t = fn_1_1A2B38(base+0x124); sel = base+0x134; if
//   (u8)(fn_1_4B4AC(base+0x118,0) == t): sel = base+0x130 (cntlzw/
//   extrwi bool idiom at retail); fn_1_13A2DC(&sp8, 0x14, base+0x138,
//   sel, fn_1_85D04(list,i)) (variadic); if fn_1_9FF4(base+0x144,
//   &sp8) != 0: fn_1_4B8D4(base+0x1BC, 1); return 0. After loop:
//   fn_1_4B8D4(base+0x1BC, 0); return 0.
// fn_1_1D412C(void): aligned stack frame (retail clrlwi/subfic/stwux
//   prologue; locals at +0x10/+0x20/+0x30). if fn_1_4B37C(
//   &lbl_1_data_279FC, 0) == 1: return 0; obj = fn_1_2D83C(
//   *lbl_1_bss_967C, 0); g = *lbl_1_bss_1ED2C; saved =
//   fn_1_81964(g) (one argument; r4 at retail is a leftover lis);
//   fn_1_8195C(g, *(obj+0x14C)); fn_1_81B74(g, 0, &sp20, &sp30);
//   fn_1_8195C(g, saved); slot28 via *(obj+4): call
//   ((*(obj+4))+0x28)(obj, &sp20, &sp30); fn_1_E340(&sp10,
//   *lbl_1_bss_14254); sub = *(sp10+8); fn_1_6C43C(*(sub+0x38), 0);
//   fn_1_6C160(*(sub+0x38), 0, 0); return 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_27830[];
extern char lbl_1_data_279FC[];
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_14254;
void* fn_1_1A2B38(char* name);
s32 fn_1_4B4AC(void* a, s32 b);
s32 fn_1_4B37C(void* a, s32 b);
void fn_1_4B8D4(void* a, s32 b);
u8 fn_1_860D8(void* a, s32 b);
s32 fn_1_85D04(void* a, s32 b);
void fn_1_13A2DC(void* a, s32 b, void* c, ...);
u32 fn_1_9FF4(void* a, void* b);
void* fn_1_2D83C(void* a, s32 b);
void* fn_1_81964(void* p);
void fn_1_8195C(void* p, void* v);
void fn_1_81B74(void* a, s32 b, void* c, void* d);
void fn_1_E340(void** dst, void* src);
void fn_1_6C43C(void* a, s32 b);
void fn_1_6C160(void* a, s32 b, s32 c);
}

extern "C" s32 fn_1_1D401C(void) {
    char* base = lbl_1_data_27830;
    void* g = lbl_1_bss_1ED2C;
    void* list = *(void**)((char*)g + 0x18);
    char sp8[0x14];
    s32 i;

    fn_1_1A2B38(base + 0x124);
    fn_1_4B4AC(base + 0x118, 0);
    for (i = 0; i < *(s32*)((char*)list + 8); i++) {
        if (fn_1_860D8(list, i) != 0) {
            s32 t = (s32)fn_1_1A2B38(base + 0x124);
            char* sel = base + 0x134;
            if ((u8)(fn_1_4B4AC(base + 0x118, 0) == t) != 0) {
                sel = base + 0x130;
            }
            fn_1_13A2DC(sp8, 0x14, base + 0x138, sel, fn_1_85D04(list, i));
            if (fn_1_9FF4(base + 0x144, sp8) != 0) {
                fn_1_4B8D4(base + 0x1BC, 1);
                return 0;
            }
        }
    }
    fn_1_4B8D4(base + 0x1BC, 0);
    return 0;
}

extern "C" s32 fn_1_1D412C(void) {
    char sp20[16];
    char sp30[16];
    void* sp10;
    void* obj;
    void* g;
    void* saved;
    void* sub;

    if (fn_1_4B37C(lbl_1_data_279FC, 0) == 1) {
        return 0;
    }
    obj = fn_1_2D83C(lbl_1_bss_967C, 0);
    g = lbl_1_bss_1ED2C;
    saved = fn_1_81964(g);
    fn_1_8195C(g, *(void**)((char*)obj + 0x14C));
    fn_1_81B74(g, 0, sp20, sp30);
    fn_1_8195C(g, saved);
    {
        void** table = *(void***)((char*)obj + 4);
        ((void (*)(void*, void*, void*))table[0x28 / 4])(obj, sp20, sp30);
    }
    fn_1_E340(&sp10, lbl_1_bss_14254);
    sub = *(void**)((char*)sp10 + 8);
    fn_1_6C43C(*(void**)((char*)sub + 0x38), 0);
    fn_1_6C160(*(void**)((char*)sub + 0x38), 0, 0);
    return 0;
}
