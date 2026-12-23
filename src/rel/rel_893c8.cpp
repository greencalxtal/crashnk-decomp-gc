// REL unit .text 0x893C8..0x8941C (fn_1_893C8): asks the virtual at +0x1c for a
// 0x20-byte object; if one is returned it is initialised by fn_1_89740.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* fn_1_89740(void* obj, void* owner);

typedef void* (*FnGet)(void*, s32);

extern "C" void* fn_1_893C8(void* self) {
    void* p = VCALL(FnGet, self, 0x1c)(self, 0x20);
    if (p == 0) return 0;
    return fn_1_89740(p, self);
}
