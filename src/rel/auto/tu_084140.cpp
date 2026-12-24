// main_rel unit .text 0x84140-0x84288 (game progression and unlocks)
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores as retail;
// struct fields go through byte offsets because the struct is not typed yet.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))

// allocator: vtable at +0; slot 0x1C/0x20 allocate, 0x2C frees
struct Alloc {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* slot1C(s32 size);
    virtual void* slot20(s32 size, s32 align);
    virtual void v24();
    virtual void v28();
    virtual void slot2C(void* p);
};

extern void* lbl_1_bss_E78;
extern u8 lbl_1_data_EFA8[];

extern "C" void fn_80006E00(void* p);
extern "C" void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);

extern "C" void* fn_1_84140(void* self, Alloc* alloc) {
    s32 i;

    FIELD(Alloc*, self, 0x0) = alloc;
    FIELD(u8, self, 0x4) = 0;
    FIELD(u8, self, 0x5) = 0;
    FIELD(u8*, self, 0x8) = (u8*)alloc->slot20(0xBD, 1);
    for (i = 0xBC; i >= 0; i--) {
        FIELD(u8*, self, 0x8)[i] = 0;
    }
    return self;
}

extern "C" void* fn_1_841BC(void* self, short flag) {
    if (self != 0) {
        FIELD(Alloc*, self, 0x0)->slot2C(FIELD(void*, self, 0x8));
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_84220(void* self, void* arg) {
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_EFA8, arg, 0, 0, 0, 0, 0, 0);
    FIELD(u8, self, 0x4) = 1;
}
