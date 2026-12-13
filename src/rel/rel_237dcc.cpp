// REL unit .text 0x237DCC..0x2381E8: output-stream family.
// fn_1_237DCC constructs an object through fn_1_2382F4 and a
// 0x200 buffer from fn_1_236CD0; fn_1_237E44/fn_1_237E68 are
// construct/teardown for the byte-stream object (byte flag at
// +0xC); fn_1_237F08/fn_1_237F48 write a byte/string through
// fn_1_238660; fn_1_237F9C/fn_1_238008/fn_1_238074 format a
// u16/u16/float through fn_1_239310 then write it;
// fn_1_2380DC is the variadic forwarder (vsnprintf into a stack
// buffer through fn_1_2392B4, then fn_1_238660).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef signed long s32;
typedef float f32;

#include "sdk/msl/stdarg.h"

extern char lbl_1_data_33DCC[];
extern char lbl_1_data_340D0[];
extern char lbl_1_data_340E0[];
extern char lbl_1_data_340E4[];
extern char lbl_1_data_340E8[];
extern char lbl_1_data_340EC[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_237DCC(void* arg0, s32 arg1);
void fn_1_237E44(void* arg0, s32 arg1, s8 arg2);
void* fn_1_237E68(void* arg0, s16 arg1);
void* fn_1_237F08(void* arg0, s8 arg1);
void* fn_1_237F48(void* arg0, char* arg1);
void* fn_1_237F9C(void* arg0, u16 arg1);
void* fn_1_238008(void* arg0, u16 arg1);
void* fn_1_238074(void* arg0, f32 fval);
void fn_1_2380DC(void* arg0, const char* fmt, ...);
void* fn_1_2382F4(s32 arg0, int one);
void* fn_1_236CD0(s32 size, s32 align, void* extra);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_238660(void* stream, void* buf, u32 n);
u32 fn_1_2395CC(char* s);
void fn_1_239310(void* buf, int size, const char* fmt, ...);
void fn_1_2392B4(char* buf, int size, const char* fmt, va_list* ap);
}

extern "C" void* fn_1_237DCC(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    void* found = fn_1_2382F4(arg1, 1);
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_340D0;
    *(void**)(arg0 + 8) = found;
    *(u8*)(arg0 + 0xC) = 1;
    *(void**)(arg0 + 0x10) = fn_1_236CD0(0x200, 3, lbl_1_data_340D0);
    *(void**)(arg0 + 0) = lbl_1_data_33DCC;
    return arg0_;
}

extern "C" void fn_1_237E44(void* arg0_, s32 arg1, s8 arg2) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_340EC;
    *(s32*)(arg0 + 8) = arg1;
    *(u8*)(arg0 + 0xC) = arg2;
}

extern "C" void* fn_1_237E68(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_340EC;
        if (*(u8*)(arg0 + 0xC) != 0) {
            void* inner = *(void**)(arg0 + 8);
            if (inner != 0) {
                ((void (**)(void*, int))*(void**)inner)[8 / 4](inner, 1);
            }
        }
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 3);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_237F08(void* arg0_, s8 arg1) {
    s8 byte = arg1;
    fn_1_238660(*(void**)((char*)arg0_ + 8), &byte, 1);
    return arg0_;
}

extern "C" void* fn_1_237F48(void* arg0_, char* arg1) {
    fn_1_238660(*(void**)((char*)arg0_ + 8), arg1, fn_1_2395CC(arg1));
    return arg0_;
}

extern "C" void* fn_1_237F9C(void* arg0_, u16 arg1) {
    char buf[256];
    fn_1_239310(buf, 0xFF, lbl_1_data_340E4, (int)arg1);
    fn_1_238660(*(void**)((char*)arg0_ + 8), buf, fn_1_2395CC(buf));
    return arg0_;
}

extern "C" void* fn_1_238008(void* arg0_, u16 arg1) {
    char buf[256];
    fn_1_239310(buf, 0xFF, lbl_1_data_340E0, (int)arg1);
    fn_1_238660(*(void**)((char*)arg0_ + 8), buf, fn_1_2395CC(buf));
    return arg0_;
}

extern "C" void* fn_1_238074(void* arg0_, f32 fval) {
    char buf[256];
    fn_1_239310(buf, 0xFF, lbl_1_data_340E8, fval);
    fn_1_238660(*(void**)((char*)arg0_ + 8), buf, fn_1_2395CC(buf));
    return arg0_;
}

extern "C" void fn_1_2380DC(void* arg0_, const char* fmt, ...) {
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    fn_1_2392B4(buf, 0xFF, fmt, &ap);
    fn_1_238660(*(void**)((char*)arg0_ + 8), buf, fn_1_2395CC(buf));
}
