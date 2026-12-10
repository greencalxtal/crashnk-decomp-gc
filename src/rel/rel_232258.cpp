// REL unit .text 0x232258..0x232290: destructor loop of an element vector.
// Walks the elements backwards from data + count to data, calls the (empty,
// inline) element destructor, then clears the count. 5 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Elem {
    u32 a;
    u32 b;
    ~Elem() {}
};

struct Vec {
    u32 f0;         // 0x00
    u32 count;      // 0x04
    Elem* data;     // 0x08
};

extern "C" void fn_1_232258(Vec* v) {
    for (Elem* p = v->data + v->count; p > v->data; ) {
        p--;
        p->~Elem();
    }
    v->count = 0;
}
