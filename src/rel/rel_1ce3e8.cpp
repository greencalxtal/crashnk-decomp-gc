// REL unit .text 0x1CE3E8..0x1CE440 (auto/tu_1ce3e8).
// Releases every element of a container: the count lives at
// *(self+0x24)+8, and fn_80142630(self, i) is called from count-1 down to 0.
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_1ce3e8.s.
extern "C" {
void fn_80142630(void* self, int index);

void fn_1_1CE3E8(void* self) {
    int i = *(int*)(*(char**)((char*)self + 0x24) + 8) - 1;
    while (i >= 0) {
        fn_80142630(self, i);
        i -= 1;
    }
}
}
