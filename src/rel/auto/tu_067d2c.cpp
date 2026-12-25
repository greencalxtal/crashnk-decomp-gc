// main_rel unit .text 0x67D2C-0x67D3C

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" void fn_1_67CD8(void* self, void* p);
extern "C" void fn_1_67CF0(void* self);

extern "C" void fn_1_67D2C(void* self, void* p) { fn_1_67CD8((u8*)self - 4, p); }

extern "C" void fn_1_67D34(void* self) { fn_1_67CF0((u8*)self - 4); }
