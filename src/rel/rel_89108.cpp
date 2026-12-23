// REL unit .text 0x89108..0x8913C (fn_1_89108): row pointer = base(kind, sub) + idx*24.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char* fn_1_8931C(char* self, s32 kind, s32 sub);

extern "C" char* fn_1_89108(char* self, s32 kind, s32 sub, s32 idx) {
    return fn_1_8931C(self, kind, sub) + idx * 0x18;
}
