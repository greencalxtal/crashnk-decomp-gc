// REL unit .text 0x2528AC..0x252A18 (from tu_2528ac).
//
// fn_1_2528AC(arg0, arg1 s16): if arg0: if *(arg0+0)!=0:
// fn_1_236D24(*(arg0+0)) (r3 loaded word); if (s16)arg1>0:
// fn_1_236F64(arg0, 0xC, 0x1A) (r4=0xC, r5=0x1A - the 12-byte
// key node free). Return arg0 (mr r3,r30 at the tail).
// fn_1_252910(arg0, arg1, arg2): *(arg0+0)=0; *(arg0+4)=arg1;
// *(u8*)(arg0+8) = (arg2==1) (subfic/cntlzw/srwi bool trick).
// fn_1_252930(arg0, arg1, arg2): *(arg0+0)=fn_1_23960C(arg1);
// hash(arg1) with 66890/6688C static init -> *(arg0+4) =
// hash % mod; *(u8*)(arg0+8) = (arg2==1) (subfic at the tail).
// Return arg0 (mr r3,r30 before the divwu tail).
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
typedef short s16;

extern "C" {
extern u32 lbl_1_bss_6688C;
extern u8 lbl_1_bss_66890;
void fn_1_236D24(void* p);
void fn_1_236F64(void* p, s32 size, s32 kind);
char* fn_1_23960C(const char* text);
}

static inline u32 hashStr8AC(u8* p) {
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

extern "C" void* fn_1_2528AC(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        if (*(u32*)arg0 != 0) {
            fn_1_236D24(*(void**)arg0);
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, 0xC, 0x1A);
        }
    }
    return arg0;
}

extern "C" void fn_1_252910(void* arg0, s32 arg1, s32 arg2) {
    *(u32*)arg0 = 0;
    *(s32*)((char*)arg0 + 4) = arg1;
    *(u8*)((char*)arg0 + 8) = (u8)(arg2 == 1);
}

extern "C" void* fn_1_252930(void* arg0, char* arg1, s32 arg2) {
    *(void**)arg0 = fn_1_23960C(arg1);
    *(s32*)((char*)arg0 + 4) =
        (s32)(hashStr8AC((u8*)arg1) % lbl_1_bss_6688C);
    *(u8*)((char*)arg0 + 8) = (u8)(arg2 == 1);
    return arg0;
}
