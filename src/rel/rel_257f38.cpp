// REL unit .text 0x257F38..0x257F60 (Havok physics): frees the block with
// fn_1_236F64(self, self->4, 0).
// Read from build/GCNE7D/main_rel/asm/auto/tu_257f38.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void fn_1_236F64(void* self, u32 a, u32 b);

extern "C" void fn_1_257F38(void* self) {
    fn_1_236F64(self, W(self, 4), 0);
}
