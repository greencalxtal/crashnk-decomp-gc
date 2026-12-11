// REL unit .text 0x21C18..0x21C68 (hot census, "Input and controls"):
// controller-state reset forwarder.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same branch on the object
// state byte and the argument, and the same fn_1_20DC4 call on the input
// interface at +0x14; the float arguments of the else branch are dead (the
// callee takes one pointer, rel_20dc4.cpp), kept to mirror retail's loads.

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" {
void fn_1_20DC4(void* p, f32 a, f32 b);
}

extern f32 lbl_1_rodata_14058;

extern "C" void fn_1_21C18(void* self, u8 arg) {
    if (A<u8>(self, 4) != 0 || arg != 0) {
        fn_1_20DC4(B(self, 0x14), 0.0f, 0.0f);
        return;
    }
    f32 v = lbl_1_rodata_14058;
    fn_1_20DC4(B(self, 0x14), v, v);
}
