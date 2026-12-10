// REL unit .text 0x138CF0..0x138D58 (auto/tu_138cf0).
// Lazily fetches a value through a virtual slot (0x98): when the flag byte at
// +9 is set, it calls the method with an 8-byte result buffer, clears the flag
// and returns the out word at spC. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_138cf0.s.
typedef unsigned int u32;

extern "C" {
int fn_1_138CF0(void* self) {
    int out;
    int buf[2];
    void* obj;
    typedef int (*Method)(void* ret, void* self, int size, int* out);

    if (*(unsigned char*)((char*)self + 9) == 0) {
        return 0;
    }
    obj = *(void**)((char*)self + 4);
    out = 0;
    ((Method)(*(char**)*(char**)obj + 0x98))(buf, obj, 1, &out);
    *(unsigned char*)((char*)self + 9) = 0;
    return out;
}
}
