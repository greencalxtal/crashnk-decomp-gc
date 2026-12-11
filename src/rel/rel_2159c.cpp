// REL unit .text 0x2159C..0x215F4: small accessors of a 12-byte element array
// and a constructor tail that clears a field.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef float f32;
typedef unsigned int u32;

extern "C" void fn_1_21294(void* p);

extern "C" f32 fn_1_2159C(void* p, int i) {
    return *(f32*)((char*)p + i * 12 + 8);
}

extern "C" u32 fn_1_215AC(void* p, int i) {
    return *(u32*)((char*)p + i * 12 + 12);
}

extern "C" void* fn_1_215BC(void* p) {
    fn_1_21294(p);
    *(u32*)((char*)p + 0x158) = 0;
    return p;
}
