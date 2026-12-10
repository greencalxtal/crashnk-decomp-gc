// REL unit .text 0x1449E8..0x144A54 (auto/tu_1449e8).
// Allocates 0x13C bytes through the allocator slot 0x1C and constructs the
// result with fn_1_144AA8(object, self, a, b). Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_1449e8.s.
extern "C" {
void* fn_1_144AA8(void* object, void* self, void* a, void* b);

void* fn_1_1449E8(void* self, void* a, void* b) {
    void* object;
    object = (*(void* (*)(void*, int))(*(char**)self + 0x1C))(self, 0x13C);
    if (object != 0) {
        object = fn_1_144AA8(object, self, a, b);
    }
    return object;
}
}
