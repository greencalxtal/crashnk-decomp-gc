// REL unit .text 0x255F44..0x2561B8: fn_1_255F44 reads a
// u32 from the stream at arg0 (mode *(arg0+0xC): 0 via
// fn_1_237C30(src,out), 1 via fn_1_237DA8(src,out,4)
// then byte-swaps *out in place); fn_1_255FD4 peeks the
// next token (fn_1_2379C0 + fn_1_2525DC sanitize in
// mode 0, fn_1_237CDC(src,0xFFFF,0) in mode 1);
// fn_1_256054 is the stream destructor (vtable stamps
// 354B0/35400/3CF0, slot+0x8 close when +0x74 set,
// fn_1_236F64 free for s16 arg1 > 0); fn_1_25610C
// initializes a stream (fn_1_252568(self,0), stamp
// 354B0, mode from the first byte 'A'/'B' read through
// fn_1_237DA8(src,&byte,1), else fn_1_2417DC).

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern char lbl_1_data_35400[];
extern char lbl_1_data_354B0[];
extern char lbl_1_data_3CF0[];
extern char lbl_1_rodata_19B70[];

typedef void (*SlotOneFn)(void* self, int one);

extern "C" {
void* fn_1_255F44(void* arg0, u32* arg1);
void* fn_1_255FD4(void* arg0, void* arg1);
void* fn_1_256054(void* arg0, s16 arg1);
void* fn_1_25610C(void* arg0, void* arg1);
void fn_1_237C30(void* src, u32* out);
void* fn_1_237DA8(void* src, void* out, s32 count);
void fn_1_2379C0(void* src, void* dst);
void fn_1_2525DC(void* a, u8* str);
void fn_1_237CDC(void* src, void* a, s32 b, s32 c);
void fn_1_252568(void* self, void* arg);
void fn_1_2417DC(char* msg);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void* fn_1_255F44(void* arg0_, u32* arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        fn_1_237C30(*(void**)(arg0 + 0x78), arg1);
        break;
    case 1: {
        fn_1_237DA8(*(void**)(arg0 + 0x78), arg1, 4);
#ifndef PORT  // the stream is already little-endian
        u32 v = *arg1;
        *arg1 = (v << 24) + ((v << 8) & 0xFF0000) + ((v >> 8) & 0xFF00) +
                (v >> 24);
#endif
        break;
    }
    }
    return arg0_;
}

extern "C" void* fn_1_255FD4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        fn_1_2379C0(*(void**)(arg0 + 0x78), arg1);
        fn_1_2525DC(arg0_, (u8*)arg1);
        break;
    case 1:
        fn_1_237CDC(*(void**)(arg0 + 0x78), arg1, 0xFFFF, 0);
        break;
    }
    return arg0_;
}

extern "C" void* fn_1_256054(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_354B0;
        void* temp = *(void**)(arg0 + 0x78);
        if (temp != 0) {
            if (*(u8*)(arg0 + 0x74) != 0) {
                if (temp != 0) {
                    struct VSlot { IG_MWCC_VT_HEADER(); virtual void call(int one); };  // slot 0x08
                    ((VSlot*)temp)->call(1);
                }
            }
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_35400;
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_3CF0;
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_25610C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_252568(arg0_, 0);
    *(void**)(arg0 + 0) = lbl_1_data_354B0;
    *(u8*)(arg0 + 0x74) = 0;
    *(void**)(arg0 + 0x78) = arg1;
    u8 byte;
    fn_1_237DA8(*(void**)(arg0 + 0x78), &byte, 1);
    switch ((s8)byte) {
    case 0x41:
        *(s32*)(arg0 + 0xC) = 0;
        break;
    case 0x42:
        *(s32*)(arg0 + 0xC) = 1;
        break;
    default:
        fn_1_2417DC(lbl_1_rodata_19B70);
        break;
    }
    return arg0_;
}
