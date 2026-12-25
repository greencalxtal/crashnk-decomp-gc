// main_rel unit .text 0x6754C-0x675CC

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

extern "C" void* fn_1_67C58();
extern "C" u8 fn_1_67B1C(void* self, void* drv);
extern "C" s32 fn_1_67994(void* self, void* drv);
extern "C" char* fn_1_67728(void* object);
extern "C" void fn_1_6776C(void* self, char* name);

extern "C" void fn_1_6754C(void* self) {
    if (U8(self, 0x1C)) {
        void* drv = fn_1_67C58();
        if (!fn_1_67B1C(self, drv)) {
            fn_1_67994(self, drv);
        }
    } else {
        fn_1_6776C(self, fn_1_67728(PTR(self, 0x10)));
    }
}
