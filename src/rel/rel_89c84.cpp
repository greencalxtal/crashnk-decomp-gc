// REL unit .text 0x89C84..0x89CD8 (fn_1_89C84): asks the virtual at +0x1c for a
// 0x10-byte object and hands it to fn_1_89E68 when one comes back.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* fn_1_89E68(void* obj, void* owner);

typedef void* (*FnGet)(void*, s32);

extern "C" void* fn_1_89C84(void* self) {
    void* p = VCALL(FnGet, self, 0x1c)(self, 0x10);
    if (p == 0) return 0;
    return fn_1_89E68(p, self);
}
