// REL unit .text 0x9BBF4..0x9BC68 (Kart physics): factory for the 0xA0-byte
// kart sub-object built by fn_1_9BCA0. Allocates (0xA0, 0x11), stores the size
// word at +4, then forwards its four arguments after the object to the constructor; returns the
// raw allocation when it failed.

typedef unsigned int u32;

extern "C" {
extern void* fn_1_236D64(u32 size, int align);
extern void* fn_1_9BCA0(void* obj, void* a, void* b, void* c, void* d);

void* fn_1_9BBF4(void* a, void* b, void* c, void* d) {
    void* o = fn_1_236D64(0xA0, 0x11);
    *(u32*)((char*)o + 4) = 0xA0;
    if (o != 0) {
        o = fn_1_9BCA0(o, a, b, c, d);
    }
    return o;
}
}
