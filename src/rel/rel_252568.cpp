// REL unit .text 0x252568..0x2526B8 (from tu_252568).
//
// String-hash key objects (12 bytes: +0 interned copy ptr, +4
// hash%mod, +8 flag byte in 252930's layout used below).
// fn_1_252568(arg0, arg1): *(arg0+0)=&3CF0 vtable, then
// *(arg0+0)=&35400 (both stores kept), *(arg0+4)=arg1,
// *(arg0+8)=0x550.
// fn_1_252590(ignored, arg1): p = fn_1_23960C(arg1) (r3 is arg1
// via mr r3,r4; arg0 in r3 is discarded); for each byte until
// NUL (first byte loaded at .25C0 after the call): if (u8)<0x21
// store 0x80.
// fn_1_2525DC(ignored, arg1): for each byte of arg1 (r4; r3 is
// overwritten with the 0x20 constant) while (s8)!=0: if ==0x80
// store 0x20.
// fn_1_252604(arg0, arg1): static init lbl_1_bss_66890=1 /
// lbl_1_bss_6688C=0x7FFFFFFF (lis 0x8000; subi 1) when byte==0.
// Hash: h = h*16 + (s32)(s8)*p; fold top nibble: if (h &
// 0xF0000000) { h ^= (h & 0xF0000000)>>24; h &= ~top; } (clrrwi/
// andc in retail also clears when zero - same result). Return
// *(arg0+4) != (h % lbl_1_bss_6688C) (subf/or/srwi31 !=).
// fn_1_25269C(arg0, arg1): return *(arg0+4) != *(arg1+4).
//
// EQUIVALENT (docs/EQUIVALENT.md): scheduling differs.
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
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_35400[];
extern u32 lbl_1_bss_6688C;
extern u8 lbl_1_bss_66890;
char* fn_1_23960C(const char* text);
}

static inline void hashInit(void) {
    if ((s8)lbl_1_bss_66890 == 0) {
        lbl_1_bss_66890 = 1;
        lbl_1_bss_6688C = 0x7FFFFFFF;
    }
}

static inline u32 hashStr(u8* p) {
    u32 h = 0;
    u8 c;

    hashInit();
    while ((s8)*p != 0) {
        u32 top;

        c = *p;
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

extern "C" void fn_1_252568(void* arg0, s32 arg1) {
    *(void**)arg0 = lbl_1_data_3CF0;
    *(void**)arg0 = lbl_1_data_35400;
    *(s32*)((char*)arg0 + 4) = arg1;
    *(s32*)((char*)arg0 + 8) = 0x550;
}

extern "C" void fn_1_252590(void* ignored, char* arg1) {
    u8* p;
    u8 c;

    (void)ignored;
    p = (u8*)fn_1_23960C(arg1);
    c = *p;
    while (c != 0) {
        if ((u32)c < 0x21) {
            *p = 0x80;
        }
        p++;
        c = *p;
    }
}

extern "C" void fn_1_2525DC(void* ignored, u8* arg0) {
    u8* p = arg0;

    (void)ignored;
    u8 c = *p;

    while ((s8)c != 0) {
        if (c == 0x80) {
            *p = 0x20;
        }
        p++;
        c = *p;
    }
}

extern "C" s32 fn_1_252604(void* arg0, u8* arg1) {
    u32 h = hashStr(arg1);

    return *(s32*)((char*)arg0 + 4) != (s32)(h % lbl_1_bss_6688C);
}

extern "C" s32 fn_1_25269C(void* arg0, void* arg1) {
    return *(s32*)((char*)arg0 + 4) != *(s32*)((char*)arg1 + 4);
}
