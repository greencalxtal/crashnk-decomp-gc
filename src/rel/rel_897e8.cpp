// REL unit .text 0x897E8..0x8983C (fn_1_897E8): asks the virtual at +0x1c for an
// 0x18-byte object and hands it to fn_1_89AF4 when one comes back.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* fn_1_89AF4(void* obj, void* owner);

typedef void* (*FnGet)(void*, s32);

extern "C" void* fn_1_897E8(void* self) {
    void* p = VCALL(FnGet, self, 0x1c)(self, 0x18);
    if (p == 0) return 0;
    return fn_1_89AF4(p, self);
}
