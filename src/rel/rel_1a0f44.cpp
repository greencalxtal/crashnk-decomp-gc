// REL unit .text 0x1A0F44..0x1A12E4 (fn_1_1A0F44): switch on the kind at
// arg0+0; for kinds 4, 5, 6, 7, 10, 11 and 12 it releases the sub-object
// at arg0+4 (vtable chain at its +8, then the owned +4 object chosen by
// the kind at +0x0C). Returns 0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" {
extern char lbl_1_data_2481C[];
extern char lbl_1_data_24828[];
extern char lbl_1_data_24838[];
void fn_1_1B8DCC(void* a);
void fn_1_1B8E20(void* a);
void fn_1_1B8EB8(void* a);
}

static inline void releaseSub(char* self) {
    char* p = *(char**)(self + 4);
    if (p != 0) {
        *(void**)(p + 8) = lbl_1_data_24838;
        *(void**)(p + 8) = lbl_1_data_24828;
        *(void**)(p + 8) = lbl_1_data_2481C;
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
        fn_1_1B8E20(p);
        *(void**)(self + 4) = 0;
    }
}

extern "C" s32 fn_1_1A0F44(char* arg0) {
    switch (*(int*)arg0) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
        releaseSub(arg0);
        break;
    }
    return 0;
}
