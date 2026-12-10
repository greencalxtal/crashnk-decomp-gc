// REL unit .text 0x24447C..0x2444B4: destructor loop of a 16-byte element
// vector. Walks the elements backwards from data + count to data, calls the
// (empty, inline) element destructor, then clears the count. 1 more copy.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Elem16 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    ~Elem16() {}
};

struct Vec16 {
    u32 f0;         // 0x00
    u32 count;      // 0x04
    Elem16* data;   // 0x08
};

extern "C" void fn_1_24447C(Vec16* v) {
    for (Elem16* p = v->data + v->count; p > v->data; ) {
        p--;
        p->~Elem16();
    }
    v->count = 0;
}
