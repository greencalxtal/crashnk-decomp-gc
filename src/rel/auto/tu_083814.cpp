// main_rel unit .text 0x83814-0x8394C (game progression and unlocks)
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

extern u8 lbl_1_data_EF9C[];

extern "C" void* fn_1_7EDF0(void* alloc, s32 size);

// the object's release handler; its vtable pointer sits at +4
struct Pool {
    u32 x0;
    virtual void Release();
};

struct Self {
    Alloc* alloc;
    u8* table;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    void* pool;

    void* operator new(unsigned long size, Alloc* a) { return a->slot1C(size); }
    Self(Alloc* a)
        : alloc(a), table(lbl_1_data_EF9C), x8(0), xC(0), x10(0), x14(0) {
        pool = fn_1_7EDF0(a, 0xC00);
    }
};

extern "C" void* fn_1_83814(Alloc* alloc) {
    return new (alloc) Self(alloc);
}

extern "C" void fn_1_8389C(void* self) {
    Alloc* alloc = FIELD(Alloc*, self, 0x0);
    if (self != 0) {
        FIELD(u8*, self, 0x4) = lbl_1_data_EF9C;
        if (FIELD(void*, self, 0x8) != 0) {
            FIELD(Alloc*, self, 0x0)->slot2C(FIELD(void*, self, 0x8));
        }
        if (FIELD(void*, self, 0x10) != 0) {
            FIELD(Alloc*, self, 0x0)->slot2C(FIELD(void*, self, 0x10));
        }
        FIELD(Pool*, self, 0x18)->Release();
    }
    alloc->slot2C(self);
}
