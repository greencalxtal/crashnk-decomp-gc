// REL unit .text 0x1AEE34..0x1AEF4C (fn_1_1AEE34): installs vtables
// lbl_1_data_24C60 then lbl_1_data_24BF4 at arg0+0, releases the
// sub-object at arg0+0x44 (vtable chain at its +8, owned +4 object by
// kind at +0x0C), calls fn_1_1A0468(arg0, 0) and, for a positive size,
// frees arg0. Returns arg0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores
// (cf. rel_1aed28); register allocation/scheduling differs (W7
// rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed short s16;

extern "C" {
extern char lbl_1_data_24B9C[];
extern char lbl_1_data_24BA8[];
extern char lbl_1_data_24BB8[];
extern char lbl_1_data_24BF4[];
extern char lbl_1_data_24C60[];
void fn_1_1B8DCC(void* a);
void fn_1_1B8E20(void* a);
void fn_1_1B8EB8(void* a);
void fn_80006E00(void* a);
void* fn_1_1A0468(void* a, s16 b);
}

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

extern "C" void* fn_1_1AEE34(char* self, s16 arg) {
    if (self != 0) {
        *(void**)self = lbl_1_data_24C60;
        *(void**)self = lbl_1_data_24BF4;
        char* p = *(char**)(self + 0x44);
        if (p != 0) {
            releaseSub(p);
            fn_1_1B8E20(p);
            *(int*)(self + 0x44) = 0;
        }
        fn_1_1A0468(self, 0);
        if (arg > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
