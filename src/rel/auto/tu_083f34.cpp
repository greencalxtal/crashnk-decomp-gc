// main_rel unit .text 0x83F34-0x84000 (game progression and unlocks)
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

extern "C" void fn_1_8410C(void* self);
extern "C" void fn_80006E00(void* p);

// bit set of count bits: {allocator, words, count}
extern "C" void* fn_1_83F34(void* self, Alloc* alloc, s32 count) {
    FIELD(Alloc*, self, 0x0) = alloc;
    FIELD(s32, self, 0x8) = count;
    FIELD(void*, self, 0x4) = alloc->slot20((count / 32 + 1) * 4, 4);
    fn_1_8410C(self);
    return self;
}

extern "C" void* fn_1_83F9C(void* self, short flag) {
    if (self != 0) {
        FIELD(Alloc*, self, 0x0)->slot2C(FIELD(void*, self, 0x4));
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
