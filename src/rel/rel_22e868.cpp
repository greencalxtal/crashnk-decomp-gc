// REL unit .text 0x22E868..0x22E8E4: a scalar query of a state object
// (retail fn_1_22E868, 1 function). Returns 1.0 when the byte at +0x10 is 0;
// otherwise, when +0x11 has bit 0 set and +0x12 is 0, calls the virtual at
// vtbl +0x78 and clears +0x11 with +0x12 set. Returns the float at +0x24.
// Flags: cflags_rel (GC/2.7), see configure.py.

typedef unsigned char u8;

extern "C" float fn_1_22E868(void* self) {
    u8* s = (u8*)self;
    if (s[0x10] == 0) {
        return 1.0f;
    }
    if (s[0x12] == 0 && (s[0x11] & 1)) {
        void** vt = *(void***)self;
        ((void (*)(void*))vt[0x78 / 4])(self);
        s[0x12] = 1;
        s[0x11] = 0;
    }
    return *(float*)(s + 0x24);
}
