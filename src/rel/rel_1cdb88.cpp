// REL unit .text 0x1CDB88..0x1CDBE0 (auto/tu_1cdb88).
// Constructor: initialises four sub-objects through fn_8014xxxx and clears
// the word at 0x08. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_1cdb88.s.
typedef unsigned int u32;

extern "C" {
void fn_80148528(void* self);
void fn_801483D8(void* self, int value);
void fn_80148448(void* self, int value);
void fn_80148368(void* self, int value);

void fn_1_1CDB88(void* self) {
    fn_80148528(self);
    fn_801483D8(self, 0);
    fn_80148448(self, 0);
    fn_80148368(self, 0);
    *(u32*)((char*)self + 8) = 0;
}
}
