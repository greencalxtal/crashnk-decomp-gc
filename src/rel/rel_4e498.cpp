// REL unit .text 0x4E498..0x4E4CC (part of tu_04e350).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): thunk that forwards the
// second word of the argument object plus the two trailing arguments to
// fn_1_4E4CC.

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" void fn_1_4E4CC(void*, void*, u32, u8);

extern "C" void fn_1_4E498(void* self, void* o, u32 a, u32 b) {
    fn_1_4E4CC(self, *(void**)((char*)o + 4), a, b);
}
