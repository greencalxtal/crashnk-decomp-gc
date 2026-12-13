// REL unit .text 0x209FA0 (fn_1_209FA0): if the word at arg0+0x30 is
// nonzero, call vtable slot 0xE4 on the fn_8005A8B4() singleton with it.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same slot call and
// arguments; GC/2.7 loads the vtable through r12 where retail uses
// a different register for the slot load.
// Verified against the retail disassembly.

typedef unsigned char u8;
typedef unsigned long u32;

struct VtE4 {
    u8 pad000[0xE4];
    void (*slotE4)(void* self, u32 a);   // +0xE4
};

struct Arg9FA0 {
    u8 pad00[0x30];
    u32 f30;   // +0x30
};

extern "C" void* fn_8005A8B4();

extern "C" void fn_1_209FA0(Arg9FA0* arg0) {
    u32 v = arg0->f30;
    if (v != 0) {
        void* obj = fn_8005A8B4();
        ((VtE4*)*(void***)obj)->slotE4(obj, v);
    }
}
