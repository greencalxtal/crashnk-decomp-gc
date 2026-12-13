// REL unit .text 0x20E0A8 (fn_1_20E0A8): gated slot 0x9C/0xA0 dispatch.
// Verified against the retail disassembly: byte gate at
// lbl_1_data_2EEC0, fn_8005A5AC type tests on (arg0, *lbl_8023F728)
// and (arg1, *lbl_1_bss_5D224), fn_801362B8==2 early return, then
// slot 0x9C(var30, var31), fn_1_20E760 and slot 0xA0(..., 0).
// Type and member names are placeholders.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and
// arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Vt9C {
    u8 pad000[0x9C];
    void (*slot9C)(void* self, u32 a);        // +0x9C
    void (*slotA0)(void* self, u32 a, s32 b); // +0xA0
};

extern "C" {
u8 fn_8005A5AC(void* obj, void* meta);
s32 fn_801362B8(void* a, void* b);
void fn_1_20E760(void* a, u32 b);
extern u8 lbl_1_data_2EEC0;
extern void* lbl_8023F728;
extern void* lbl_1_bss_5D224;
}

extern "C" s32 fn_1_20E0A8(u32 arg0, void* arg1) {
    if (lbl_1_data_2EEC0 != 0)
        return 0;
    u32 var31 = 0;
    if (arg0 != 0 && fn_8005A5AC((void*)arg0, lbl_8023F728) != 0)
        var31 = arg0;
    void* var30 = 0;
    if (arg1 != 0 && fn_8005A5AC(arg1, lbl_1_bss_5D224) != 0)
        var30 = arg1;
    if (fn_801362B8((void*)arg0, arg1) == 2)
        return 2;
    ((Vt9C*)*(void***)var30)->slot9C(var30, var31);
    fn_1_20E760(var30, var31);
    ((Vt9C*)*(void***)var30)->slotA0(var30, var31, 0);
    return 0;
}
