// main_rel unit .text 0x85B34-0x85B88
// Allocate and construct a 0x14-byte object.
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

extern "C" void* fn_1_85BE8(void* self, void* owner);

extern "C" void* fn_1_85B34(void* self) {
    void* p = ((Allocator*)self)->alloc(0x14);
    if (p != 0) {
        p = fn_1_85BE8(p, self);
    }
    return p;
}
