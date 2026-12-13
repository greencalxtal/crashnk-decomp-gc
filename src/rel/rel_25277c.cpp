// REL unit .text 0x25277C..0x2528A4 (from tu_25277c).
//
// fn_1_25277C(arg0, arg1): if *(arg0+0)!=0: fn_1_236D24(
// *(arg0+0)) (r3 is the loaded word - m2c dropped it); in
// retail the +0 store of 0 happens only on that path (the beq
// skips to the +4 store... actually .527B0 is the +4 store
// after the clear at .527A8: li r0,0; stw r0,0(r30) then
// stw r31,4(r30) - clear-then-store on the taken path, and
// just the +4 store when already null). *(arg0+4)=arg1.
// fn_1_2527CC(arg0, arg1): if *(arg0+0)!=0: 236D24(*(arg0+0))
// (same dropped arg). *(arg0+0)=fn_1_23960C(arg1); hash(arg1)
// with the 66890/6688C static init (lis 0x8000; subi 1) ->
// *(arg0+4) = hash % lbl_1_bss_6688C (divwu/mullw/subf).
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls/args/stores;
// scheduling differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern u32 lbl_1_bss_6688C;
extern u8 lbl_1_bss_66890;
void fn_1_236D24(void* p);
char* fn_1_23960C(const char* text);
}

static inline u32 hashStr77C(u8* p) {
    u32 h = 0;

    if ((s8)lbl_1_bss_66890 == 0) {
        lbl_1_bss_66890 = 1;
        lbl_1_bss_6688C = 0x7FFFFFFF;
    }
    while ((s8)*p != 0) {
        u8 c = *p;
        u32 top;

        p++;
        h = h * 16 + (u32)(s32)(s8)c;
        top = h & 0xF0000000;
        if (top != 0) {
            h ^= top >> 24;
        }
        h &= ~top;
    }
    return h;
}

extern "C" void fn_1_25277C(void* arg0, s32 arg1) {
    if (*(u32*)arg0 != 0) {
        fn_1_236D24(*(void**)arg0);
        *(u32*)arg0 = 0;
    }
    *(s32*)((char*)arg0 + 4) = arg1;
}

extern "C" void fn_1_2527CC(void* arg0, char* arg1) {
    if (*(u32*)arg0 != 0) {
        fn_1_236D24(*(void**)arg0);
    }
    *(void**)arg0 = fn_1_23960C(arg1);
    *(s32*)((char*)arg0 + 4) =
        (s32)(hashStr77C((u8*)arg1) % lbl_1_bss_6688C);
}
