// REL unit .text 0x2093B4 (fn_1_2093B4): vtable slot 0x88 forward.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same slot call and
// arguments; GC/2.7 loads the vtable through r12 where retail uses
// a different register for the slot load.
// Verified against the retail disassembly: slot called on arg1 with
// (arg1, arg0), returns 0.

typedef unsigned char u8;
typedef signed long s32;

struct Vt88 {
    u8 pad000[0x88];
    void (*slot88)(void* self, s32 a);   // +0x88
};

extern "C" s32 fn_1_2093B4(s32 arg0, void* arg1) {
    ((Vt88*)*(void***)arg1)->slot88(arg1, arg0);
    return 0;
}
