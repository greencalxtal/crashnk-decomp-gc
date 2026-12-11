// REL unit .text 0x1058FC..0x1059CC (tu_104958).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): teardown of a pool.
// Releases the object owned at +0x2AC through the pool's virtual slot
// +0x2C, walks the +0x2B0 array backwards releasing every entry, then clears
// the three fields; the count is cleared even when the object is null.

typedef unsigned int u32;
typedef signed int s32;

struct Obj_1058fc {
    char pad0[0x2AC];
    u32 owned;
    u32* array;
    s32 count;
};

extern void* lbl_1_bss_730;
extern "C" void* fn_1_136A10(void*, int);
extern "C" void fn_1_106A44(u32, int);

extern "C" void fn_1_1058FC(Obj_1058fc* self) {
    if (self->owned != 0) {
        void* pool = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 1);
        for (s32 i = self->count - 1; i >= 0; i--) {
            fn_1_106A44(self->array[i], -1);
            ((void (*)(void*, u32))(*(void***)pool)[0x2C / 4])(pool, self->array[i]);
        }
        ((void (*)(void*, u32))(*(void***)pool)[0x2C / 4])(pool, self->owned);
        self->owned = 0;
        self->array = 0;
    }
    self->count = 0;
}
