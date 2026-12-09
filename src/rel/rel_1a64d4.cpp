// REL unit .text 0x1A64D4..0x1A6530 (GUI helpers, from tu_1a4574).
//
// A 4-byte key comparison and a refcounted pointer assignment.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" int memcmp(const void* a, const void* b, u32 n);

struct RefCounted {
    u32 pad00;                      // 0x00
    u32 count;                      // 0x04
};

struct Holder {
    void* pad00;                    // 0x00
    RefCounted* object;             // 0x04
};

extern "C" bool fn_1_1A64D4(void* self, void* a, void* b) {
    return memcmp(a, b, 4) == 0;
}

extern "C" void fn_1_1A650C(RefCounted** out, Holder* holder) {
    *out = holder->object;
    if (*out != 0) {
        (*out)->count++;
    }
}
