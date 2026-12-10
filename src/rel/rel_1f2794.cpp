// REL unit .text 0x1F2794..0x1F27FC: release of a reference-counted object.
// Takes the object from fn_80100948(0), registers fn_1_1F2764 with it through
// fn_801361BC, then drops the count in the low 23 bits of +4 and destroys the
// object through fn_800590E4 when nothing is left. The reference alias keeps
// the object in a stack slot across the registration call. 7 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct RefObj {
    u32 f0;
    u32 refs;
};

extern "C" void* fn_80100948(int);
extern "C" void fn_801361BC(void* object, void* arg, void (*callback)());
extern "C" void fn_800590E4(void* object);

extern "C" u32 lbl_1_bss_592F8;
extern "C" void fn_1_1F2764();

extern "C" void fn_1_1F2794() {
    RefObj* object = (RefObj*)fn_80100948(0);
    RefObj*& slot = object;
    fn_801361BC(slot, (void*)lbl_1_bss_592F8, fn_1_1F2764);
    if (slot != 0) {
        slot->refs--;
        if ((slot->refs & 0x7FFFFF) == 0) {
            fn_800590E4(slot);
        }
    }
}
