// REL unit .text 0x17F258..0x17F2EC (fn_1_17F258): calls
// fn_1_185D38(element, arg0) for every element of the container at
// arg1+0x20 (count at its +8, items pointer at its +0x10), then
// increments the 64-bit counter at lbl_1_bss_49D50 (high word at +0,
// low word at +4) by one and returns 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef long long s64;

struct Container {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct Obj {
    u8 pad00[0x20];
    Container* cont;  // +0x20
};

struct Pair64 {
    s32 hi;           // +0x00
    s32 lo;           // +0x04
};

extern Pair64 lbl_1_bss_49D50;
extern "C" void fn_1_185D38(void* elem, void* arg);

extern "C" s32 fn_1_17F258(void* arg0, Obj* arg1) {
    Container* cont = arg1->cont;
    for (s32 i = 0; i < cont->count; i++) {
        fn_1_185D38(cont->items[i], arg0);
    }
    *(s64*)&lbl_1_bss_49D50 += 1;
    return 0;
}
