// REL unit .text 0x89ED0..0x89F40 (fn_1_89ED0): releases the owned pointer at
// +0xc (vtable slot 0x2C of the owner) and frees the object when flags > 0.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char lbl_1_data_F76C[];
extern "C" void fn_80006E00(void* p);

typedef void (*FnSet)(void*, void*);

extern "C" void* fn_1_89ED0(void* obj, s32 flags) {
    char* o = (char*)obj;
    if (o == 0) return 0;
    *(char**)(o + 4) = lbl_1_data_F76C;
    void* owner = *(void**)o;
    VCALL(FnSet, owner, 0x2c)(owner, *(void**)(o + 0xc));
    if ((s16)flags > 0) fn_80006E00(o);
    return obj;
}
