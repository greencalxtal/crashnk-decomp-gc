// REL unit .text 0x382F8..0x38368 (auto/tu_0382f8).
// Destroys a dynamic array of 0x80-byte elements from the end to the start
// through vtable slot 8 with -1, then clears the count at +4. Reconstructed
// from build/GCNE7D/main_rel/asm/auto/tu_0382f8.s.
typedef unsigned int u32;

extern "C" {
void fn_1_382F8(void* self) {
    char* base = *(char**)((char*)self + 8);
    char* end = base + (*(u32*)((char*)self + 4) << 7);

    while (end > base) {
        end -= 0x80;
        (*(void (**)(void*, int))(*(char**)end + 8))(end, -1);
    }
    *(u32*)((char*)self + 4) = 0;
}
}
