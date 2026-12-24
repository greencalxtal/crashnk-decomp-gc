// main_rel unit .text 0x844D0-0x8468C
// Object owning two bit arrays (15 entries per group from index 2).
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

extern "C" {
void fn_80006E00(void* p);
s32 fn_1_83F34(s32 obj, void* alloc, s32 count);
void fn_1_83F9C(void* obj, s32 n);
s32 fn_1_84040(void* self, s32 bit);
}

extern "C" void* fn_1_844D0(void* self, void* alloc) {
    FIELD(void*, self, 0) = alloc;
    FIELD(s32, self, 8) = 0;
    FIELD(s32, self, 0xc) = -1;
    s32 p = (s32)((Allocator*)alloc)->alloc(0xc);
    if (p != 0) {
        p = fn_1_83F34(p, alloc, 0x195);
    }
    FIELD(s32, self, 4) = p;
    return self;
}

extern "C" void* fn_1_84550(void* self, s16 flags) {
    if (self != 0) {
        fn_1_83F9C(FIELD(void*, self, 4), -1);
        void* alloc = FIELD(void*, self, 0);
        ((Allocator*)alloc)->release(FIELD(void*, self, 4));
        if (FIELD(void*, self, 8) != 0) {
            fn_1_83F9C(FIELD(void*, self, 8), -1);
            alloc = FIELD(void*, self, 0);
            ((Allocator*)alloc)->release(FIELD(void*, self, 8));
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_845EC(void* self, s32 count) {
    FIELD(s32, self, 0xc) = count;
    void* alloc = FIELD(void*, self, 0);
    s32 p = (s32)((Allocator*)alloc)->alloc(0xc);
    if (p != 0) {
        p = fn_1_83F34(p, FIELD(void*, self, 0), count << 1);
    }
    FIELD(s32, self, 8) = p;
}

static inline s32 groupBase(s32 group) {
    return (group - 2) * 0xf - 1;
}

extern "C" void fn_1_84658(void* self, s32 group, s32 entry) {
    fn_1_84040(FIELD(void*, self, 4), entry + groupBase(group));
}
