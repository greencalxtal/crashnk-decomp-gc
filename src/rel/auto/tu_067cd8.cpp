// main_rel unit .text 0x67CD8-0x67CFC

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

extern "C" void fn_1_67CD8(void* self, void* p) {
    if (p == PTR(self, 0x18)) {
        PTR(self, 0x18) = 0;
    }
}

extern "C" void fn_1_67CF0(void* self) { S32(self, 0x30) = -1; }
