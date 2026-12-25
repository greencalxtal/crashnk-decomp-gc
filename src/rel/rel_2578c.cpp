// REL unit .text 0x2578C..0x258D0 (auto/tu_02578c).
// Destructor pair: releases the four element pointers at +4..+0x10, then the
// two sub-objects at +0x14 and +0x18 (finish with -1, then slot 0x2C
// of the allocator at +0), and frees when the size argument is positive. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_02578c.s.
extern "C" {
extern void* lbl_1_bss_28B0;
void fn_1_25A64(void* object, int value);
void fn_1_25F10(void* object, int value);
void fn_1_25CF4(void* object);
void fn_1_26078(void* object);
void fn_80006E00(void* self);

void* fn_1_2578C(void* self, int size) {
    int i;
    void* object;
    void* allocator;

    if (self != 0) {
        for (i = 0; i < 4; i++) {
            object = *(void**)((char*)self + i * 4 + 4);
            if (object != 0) {
                (*(void (**)(void*, int))(*(char**)((char*)object + 4) +
                                          0xC))(object, 0);
                *(void**)((char*)self + i * 4 + 4) = 0;
            }
        }
        object = *(void**)((char*)self + 0x14);
        fn_1_25A64(object, -1);
        allocator = *(void**)object;
        (*(void (**)(void*, void*))(*(char**)allocator + 0x2C))(allocator, object);
        object = *(void**)((char*)self + 0x18);
        fn_1_25F10(object, -1);
        allocator = *(void**)object;
        (*(void (**)(void*, void*))(*(char**)allocator + 0x2C))(allocator, object);
        if ((short)size > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

void fn_1_25868(void* self) {
    void* object = *(void**)((char*)self + 0xC);
    (*(void (**)(void*))(*(char**)((char*)object + 4) + 0x14))(object);
    if (*(unsigned char*)((char*)lbl_1_bss_28B0 + 0x80) != 0) {
        fn_1_26078(*(void**)((char*)self + 0x18));
    } else {
        fn_1_25CF4(*(void**)((char*)self + 0x14));
    }
}
}
