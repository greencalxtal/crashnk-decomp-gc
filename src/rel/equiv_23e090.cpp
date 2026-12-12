// REL unit .text 0x23E090..0x23E1B4 (Havok physics): shutdown/update of the
// global Havok world object at lbl_1_bss_65944.
// fn_1_23E090 calls fn_801DEF8C(world), then world slot 0x28 with 1, returns 1.
// fn_1_23E0E0(self) polls world slot 0x20; when the state is non-zero it calls
// slot 0x1C, then loops (slot 0x20 again) while the state is non-zero and not
// 4, calling self's second vtable (+4) slot 0x18 each round; returns 1.
// Read from build/GCNE7D/main_rel/asm/auto/tu_23e090.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8* lbl_1_bss_65944;
extern "C" void fn_801DEF8C(void* p);

static inline void** vtable(void* p) { return *(void***)p; }

extern "C" s32 fn_1_23E090(void) {
    void* world = (void*)lbl_1_bss_65944;
    fn_801DEF8C(world);
    world = (void*)lbl_1_bss_65944;
    ((void (*)(void*, s32))vtable(world)[10])(world, 1);
    return 1;
}

extern "C" s32 fn_1_23E0E0(void* self) {
    void* world = (void*)lbl_1_bss_65944;
    s32 st = ((s32 (*)(void*))vtable(world)[8])(world);
    if (st != 0)
        ((void (*)(void*))vtable(world)[7])(world);
    for (;;) {
        world = (void*)lbl_1_bss_65944;
        st = ((s32 (*)(void*))vtable(world)[8])(world);
        if (st == 0 || st == 4)
            break;
        ((void (*)(void*))vtable((void*)W(self, 4))[6])(self);
    }
    return 1;
}
