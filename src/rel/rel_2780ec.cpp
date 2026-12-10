// REL unit .text 0x2780EC..0x27816C (auto/tu_2780ec).
// Destroys a dynamic array of 0x18-byte elements from the end to the start
// through fn_1_2759A4(element, 0), then clears the count at +4. Reconstructed
// from build/GCNE7D/main_rel/asm/auto/tu_2780ec.s.
typedef unsigned int u32;

extern "C" {
void fn_1_2759A4(void* element, int value);

void fn_1_2780EC(void* self) {
    char* base = *(char**)((char*)self + 8);
    char* end = base + *(u32*)((char*)self + 4) * 0x18;

    while (end > base) {
        end -= 0x18;
        if (end != 0) {
            fn_1_2759A4(end, 0);
        }
    }
    *(u32*)((char*)self + 4) = 0;
}
}
