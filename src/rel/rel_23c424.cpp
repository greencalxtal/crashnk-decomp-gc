// REL unit .text 0x23C424..0x23C460: clears a container of 6-byte elements
// (the destructor is trivial, so only the trip count and the reset remain).
// 1 more copy.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Element {
    u8 b[6];            // 6 bytes
};

struct Container {
    u32 f0;             // 0x00
    u32 count;          // 0x04
    Element* items;     // 0x08
};

extern "C" void fn_1_23C424(Container* c) {
    Element* begin = c->items;
    Element* end = begin + c->count;
    for (Element* p = end; p > begin; --p) {
        p[-1].~Element();
    }
    c->count = 0;
}
