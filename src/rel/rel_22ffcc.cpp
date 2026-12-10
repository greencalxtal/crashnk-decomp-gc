// REL unit .text 0x22FFCC..0x230068: lazy singleton registration.
// Takes a reference-counted object from fn_80100948(0), makes sure the
// singleton at lbl_1_bss_60E48 is initialised (state bit 2 at +0x24), registers
// fn_80100264 with it through fn_801361BC, then drops the count in the low 23
// bits at +4 and destroys the object through fn_800590E4 when nothing is left.
// The reference alias keeps the object in a stack slot across the call.
// 1 more copy.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct RefObj {
    u32 f0;
    u32 refs;
};

struct Singleton {
    u8 pad[0x24];
    u32 state;          // 0x24
};

extern "C" void* fn_80100948(int);
extern "C" void fn_801361BC(void* object, void* arg, void (*callback)());
extern "C" void fn_800590E4(void* object);
extern "C" void fn_1_22FD94();
extern "C" void fn_80100264();
extern "C" Singleton* lbl_1_bss_60E48;

extern "C" void fn_1_22FFCC() {
    RefObj* object = (RefObj*)fn_80100948(0);
    RefObj* keep = object;
    RefObj*& slot = object;
    if (lbl_1_bss_60E48 == 0 || (lbl_1_bss_60E48->state & 4) == 0) {
        fn_1_22FD94();
    }
    fn_801361BC(keep, lbl_1_bss_60E48, fn_80100264);
    if (slot != 0) {
        slot->refs--;
        if ((slot->refs & 0x7FFFFF) == 0) {
            fn_800590E4(slot);
        }
    }
}
