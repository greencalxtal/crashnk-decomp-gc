// main_rel unit .text 0x860D8-0x86108
// True while the entry's bit is clear.
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((u8*)*(void**)(obj) + (off)))

typedef void* (*FnAlloc)(void*, s32);
typedef void (*FnFree)(void*, void*);

extern "C" u8 fn_1_84000(void* obj, s32 index);

extern "C" s32 fn_1_860D8(void* self, s32 index) {
    return fn_1_84000(FIELD(void*, self, 0x10), index) == 0;
}
