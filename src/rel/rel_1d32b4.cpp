// REL unit .text 0x1D32B4..0x1D366C (from tu_1d32b4).
//
// fn_1_1D32B4(void): sp20 = fn_1_1C9A88(&lbl_1_data_278F8); addref
//   sp20 if set; lbl_1_bss_4D0F1 (byte) = 1; val58 =
//   *(lbl_1_bss_730+0x58) (pointer global then +0x58, reloaded before
//   each factory call); sp1C = fn_80094BD8(val58) (one argument;
//   r4 at retail is a leftover lis); fn_800A786C(&sp24, *17260,
//   *17264, *17260, *17268, *1726C, *17270) (float values loaded from
//   rodata, not pointers); slot74(sp1C, &sp24); sp18 =
//   fn_8008C8E0(val58); slot74(sp18, 1); sp14 = fn_8009ACD8(val58);
//   slot74(sp14, 1); slot58(sp14, 0); sp10 = fn_80089F80(val58);
//   slot74(sp10, 1); spC = fn_8008BA80(val58); slot78(spC, 0);
//   release *lbl_1_bss_51FCC if set; *lbl_1_bss_51FCC =
//   fn_800F5AD0(val58); sp8 = fn_80134B3C(val58) (one argument;
//   r4/r5 at retail are leftover lis); lbl_1_bss_4D0F1 = 0;
//   fn_80112E94(*lbl_1_bss_51FCC, sp8) (two arguments);
//   fn_80112E94(sp8, sp20); fn_8005B9F8(*(*51FCC+0x20), sp1C/sp18/
//   sp14/sp10/spC in that order); lbl_1_data_278F0 =
//   *lbl_1_rodata_17274; release sp8, spC, sp10, sp14, sp18, sp1C,
//   sp20 in that order.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

extern "C" {
extern char lbl_1_data_278F8[];
extern u8 lbl_1_bss_4D0F1;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_51FCC;
extern f32 lbl_1_data_278F0;
extern f32 lbl_1_rodata_17274;
extern f32 lbl_1_rodata_17260;
extern f32 lbl_1_rodata_17264;
extern f32 lbl_1_rodata_17268;
extern f32 lbl_1_rodata_1726C;
extern f32 lbl_1_rodata_17270;
void* fn_1_1C9A88(void* a);
void fn_800590E4(void* p);
void* fn_80094BD8(void* ctx);
void fn_800A786C(void* out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void* fn_8008C8E0(void* a);
void* fn_8009ACD8(void* a);
void* fn_80089F80(void* a);
void* fn_8008BA80(void* a);
void* fn_800F5AD0(void* a);
void* fn_80134B3C(void* a);
void fn_80112E94(void* a, void* b);
void fn_8005B9F8(void* a, void* b);
}

static inline void refAdd(void* p) {
    if (p != 0) {
        ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    }
}

static inline void refRelease(void* p) {
    if (p != 0) {
        RefObj* r = (RefObj*)p;
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void callSlotVI(void* obj, s32 slot, s32 a) {
    void** vt = *(void***)obj;
    ((void (*)(void*, s32))vt[slot / 4])(obj, a);
}

static inline void callSlotVV(void* obj, s32 slot, void* a) {
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[slot / 4])(obj, a);
}

#define VAL58 (*(void**)((char*)lbl_1_bss_730 + 0x58))

extern "C" void fn_1_1D32B4(void) {
    void* sp20;
    void* sp1C;
    void* sp18;
    void* sp14;
    void* sp10;
    void* spC;
    void* sp8;
    f32 sp24[16];

    sp20 = fn_1_1C9A88(lbl_1_data_278F8);
    refAdd(sp20);
    lbl_1_bss_4D0F1 = 1;
    sp1C = fn_80094BD8(VAL58);
    fn_800A786C(sp24, lbl_1_rodata_17260, lbl_1_rodata_17264,
                lbl_1_rodata_17260, lbl_1_rodata_17268,
                lbl_1_rodata_1726C, lbl_1_rodata_17270);
    callSlotVV(sp1C, 0x74, sp24);
    sp18 = fn_8008C8E0(VAL58);
    callSlotVI(sp18, 0x74, 1);
    sp14 = fn_8009ACD8(VAL58);
    callSlotVI(sp14, 0x74, 1);
    callSlotVI(sp14, 0x58, 0);
    sp10 = fn_80089F80(VAL58);
    callSlotVI(sp10, 0x74, 1);
    spC = fn_8008BA80(VAL58);
    callSlotVI(spC, 0x78, 0);
    refRelease(lbl_1_bss_51FCC);
    lbl_1_bss_51FCC = fn_800F5AD0(VAL58);
    sp8 = fn_80134B3C(VAL58);
    lbl_1_bss_4D0F1 = 0;
    fn_80112E94(lbl_1_bss_51FCC, sp8);
    fn_80112E94(sp8, sp20);
    fn_8005B9F8(*(void**)((char*)lbl_1_bss_51FCC + 0x20), sp1C);
    fn_8005B9F8(*(void**)((char*)lbl_1_bss_51FCC + 0x20), sp18);
    fn_8005B9F8(*(void**)((char*)lbl_1_bss_51FCC + 0x20), sp14);
    fn_8005B9F8(*(void**)((char*)lbl_1_bss_51FCC + 0x20), sp10);
    fn_8005B9F8(*(void**)((char*)lbl_1_bss_51FCC + 0x20), spC);
    lbl_1_data_278F0 = lbl_1_rodata_17274;
    refRelease(sp8);
    refRelease(spC);
    refRelease(sp10);
    refRelease(sp14);
    refRelease(sp18);
    refRelease(sp1C);
    refRelease(sp20);
}
