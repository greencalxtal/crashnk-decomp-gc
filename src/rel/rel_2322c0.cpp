// REL unit .text 0x2322C0..0x232304: allocates 0x120 bytes through
// fn_1_236D64, stamps the size at +4 and, when non-null, runs the
// result through fn_1_23233C; returns the (possibly replaced)
// pointer, null when the allocation failed.

typedef signed long s32;

extern "C" {
void* fn_1_236D64(int size, int align);
void* fn_1_23233C(void* obj);
}

extern "C" void* fn_1_2322C0() {
    void* p = fn_1_236D64(0x120, 0x13);
    *(s32*)((char*)p + 4) = 0x120;
    if (p != 0) {
        p = fn_1_23233C(p);
    }
    return p;
}
