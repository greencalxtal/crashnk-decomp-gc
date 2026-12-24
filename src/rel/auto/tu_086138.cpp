// main_rel unit .text 0x86138-0x862F0
// Allocate, construct and destroy the 0x1c-byte text table.
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))

// allocator: virtual +0x1c allocates, +0x2c frees
struct Allocator {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size);
    virtual void* allocAligned(s32 size, s32 align);
    virtual void v24();
    virtual void v28();
    virtual void release(void* p);
};

// string pool: vtable pointer at +4
struct Pool {
    s32 x0;
    virtual void destroy();
};

extern "C" {
extern char lbl_1_data_F1E8[];
void fn_80006E00(void* p);
void* fn_1_7EDF0(void* alloc, s32 size);
void fn_1_83F9C(void* obj, s32 n);
void* fn_1_861E0(void* self, void* alloc);
void* fn_1_86238(void* self, s16 flags);
}

extern "C" void* fn_1_86138(void* self) {
    void* p = ((Allocator*)self)->alloc(0x1c);
    if (p != 0) {
        p = fn_1_861E0(p, self);
    }
    return p;
}

extern "C" void fn_1_8618C(void* self) {
    void* owner = FIELD(void*, self, 0);
    fn_1_86238(self, -1);
    ((Allocator*)owner)->release(self);
}

extern "C" void* fn_1_861E0(void* self, void* alloc) {
    FIELD(void*, self, 0) = alloc;
    FIELD(char*, self, 4) = lbl_1_data_F1E8;
    FIELD(s32, self, 0xc) = 0;
    FIELD(u8, self, 0x18) = 0;
    FIELD(void*, self, 8) = fn_1_7EDF0(alloc, 0x400);
    return self;
}

extern "C" void* fn_1_86238(void* self, s16 flags) {
    if (self != 0) {
        FIELD(char*, self, 4) = lbl_1_data_F1E8;
        if (FIELD(void*, self, 0xc) != 0) {
            void* alloc = FIELD(void*, self, 0);
            ((Allocator*)alloc)->release(FIELD(void*, self, 0xc));
        }
        if (FIELD(void*, self, 0x10) != 0) {
            fn_1_83F9C(FIELD(void*, self, 0x10), -1);
            void* alloc = FIELD(void*, self, 0);
            ((Allocator*)alloc)->release(FIELD(void*, self, 0x10));
        }
        ((Pool*)FIELD(void*, self, 8))->destroy();
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
