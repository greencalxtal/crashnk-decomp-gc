// REL unit .text 0x9DE7C..0x9DEC0: allocates a 0x34-byte object (tag 0x11),
// stores the size at +4 (before the null check, as retail does) and runs the
// constructor fn_1_9DEF8 on it.

extern "C" {
void* fn_1_236D64(int size, int tag);
void* fn_1_9DEF8(void* self);

void* fn_1_9DE7C(void) {
    void* p = fn_1_236D64(0x34, 0x11);
    *(int*)((char*)p + 4) = 0x34;
    if (p != 0) {
        p = fn_1_9DEF8(p);
    }
    return p;
}
}
