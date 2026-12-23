// REL unit .text 0x1ADB20..0x1ADE98:
//   fn_1_1ADB20(arg0, arg1): vtables 24BC8/24BE4, releases the igRef at
//     arg0+0x20 (twice: before and after the sub-object release, the
//     field being cleared in between), releases the sub-object at
//     arg0+0x1C, calls fn_1_1A0468(arg0, 0), frees when size > 0.
//   fn_1_1ADC98(arg0): byte at arg0+0x50 == 0 ? fn_1_1C7CA0() :
//     *(*(fn_1_1C7CA0()+0x1C)+0x10).
//   fn_1_1ADCD8(arg0, arg1): vtable 24BD8, releases sub-objects at
//     arg0+0x54 and (after vtable 24BF4) arg0+0x44, calls
//     fn_1_1A0468(arg0, 0), frees when size > 0. Returns arg0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores
// (cf. rel_1aed28); register allocation/scheduling differs (W7
// rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

extern "C" {
extern char lbl_1_data_24B9C[];
extern char lbl_1_data_24BA8[];
extern char lbl_1_data_24BB8[];
extern char lbl_1_data_24BC8[];
extern char lbl_1_data_24BD8[];
extern char lbl_1_data_24BE4[];
extern char lbl_1_data_24BF4[];
void fn_1_1B8DCC(void* a);
void fn_1_1B8E20(void* a);
void fn_1_1B8EB8(void* a);
void fn_80006E00(void* a);
void fn_800590E4(void* a);
void* fn_1_1A0468(void* a, s16 b);
void* fn_1_1C7CA0(void* self);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

static inline void releaseSub(char* p) {
    *(void**)(p + 8) = lbl_1_data_24BB8;
    *(void**)(p + 8) = lbl_1_data_24BA8;
    *(void**)(p + 8) = lbl_1_data_24B9C;
    void* q = *(void**)(p + 4);
    if (q != 0) {
        switch (*(int*)(p + 0xC)) {
        case 0: fn_1_1B8DCC(q); break;
        case 1: fn_1_1B8E20(q); break;
        case 2: fn_1_1B8EB8(q); break;
        }
        *(int*)(p + 4) = 0;
    }
    *(int*)(p + 0) = 0;
}

static inline void releaseField(char* self, int off) {
    RefObj* r = *(RefObj**)(self + off);
    if (r != 0) {
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(r);
        }
    }
}

extern "C" void* fn_1_1ADB20(char* self, s16 arg) {
    if (self != 0) {
        *(void**)self = lbl_1_data_24BC8;
        *(void**)self = lbl_1_data_24BE4;
        releaseField(self, 0x20);
        *(int*)(self + 0x20) = 0;
        char* p = *(char**)(self + 0x1C);
        if (p != 0) {
            releaseSub(p);
            fn_1_1B8E20(p);
            *(int*)(self + 0x1C) = 0;
        }
        if (self + 0x20 != 0) {
            releaseField(self, 0x20);
        }
        fn_1_1A0468(self, 0);
        if (arg > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void* fn_1_1ADC98(char* arg0) {
    if (*(u8*)(arg0 + 0x50) == 0) {
        return fn_1_1C7CA0(arg0);
    }
    void* a = fn_1_1C7CA0(arg0);
    void* b = *(void**)((char*)a + 0x1C);
    void* c = *(void**)((char*)b + 0x10);
    return *(void**)c;
}

extern "C" void* fn_1_1ADCD8(char* self, s16 arg) {
    if (self != 0) {
        *(void**)self = lbl_1_data_24BD8;
        char* p = *(char**)(self + 0x54);
        if (p != 0) {
            releaseSub(p);
            fn_1_1B8E20(p);
            *(int*)(self + 0x54) = 0;
        }
        if (self != 0) {
            *(void**)self = lbl_1_data_24BF4;
            char* q = *(char**)(self + 0x44);
            if (q != 0) {
                releaseSub(q);
                fn_1_1B8E20(q);
                *(int*)(self + 0x44) = 0;
            }
            fn_1_1A0468(self, 0);
        }
        if (arg > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
