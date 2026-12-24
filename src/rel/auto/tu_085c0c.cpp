// main_rel unit .text 0x85C0C-0x85CB0
// Destructor of the object built by fn_1_85BE8.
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
extern char lbl_1_data_F0C0[];
void fn_80006E00(void* p);
void fn_1_83F9C(void* obj, s32 n);
}

extern "C" void* fn_1_85C0C(void* self, s16 flags) {
    if (self != 0) {
        FIELD(char*, self, 4) = lbl_1_data_F0C0;
        if (FIELD(void*, self, 0xc) != 0) {
            void* alloc = FIELD(void*, self, 0);
            ((Allocator*)alloc)->release(FIELD(void*, self, 0xc));
        }
        if (FIELD(void*, self, 0x10) != 0) {
            fn_1_83F9C(FIELD(void*, self, 0x10), -1);
            void* alloc = FIELD(void*, self, 0);
            ((Allocator*)alloc)->release(FIELD(void*, self, 0x10));
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
