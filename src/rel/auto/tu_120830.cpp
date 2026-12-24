// main_rel unit .text 0x120830-0x120AB4: post-race screens and leaderboards
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))

typedef void* (*FnThisRet)(void*);
typedef void (*FnObjPtr)(void*, void*);

typedef void* (*FnRetPtr)(void*);
typedef void (*FnIdxPtr)(void*, s32, f32*);

// Sets the 4-float colour on every entry of each geometry (flag 4) of obj's model.
static inline void colourAll(void* obj, f32* c) {
    void* b = FLD(void*, FLD(void*, obj, 0x28), 8);
    s32 count = FLD(s32, FLD(void*, b, 0x20), 8);
    for (s32 i = 0; i < count; i++) {
        void* node = *(void**)((char*)FLD(void*, FLD(void*, b, 0x20), 0x10) + i * 4);
        void* o = FLD(void*, node, 0xC);
        u32 flags = *(u32*)VCALL(FnRetPtr, o, 0x58)(o);
        if (flags & 4) {
            s32 n = FLD(s32, o, 0xC);
            for (s32 j = 0; j < n; j++) {
                VCALL(FnIdxPtr, o, 0x9C)(o, j, c);
            }
        }
    }
}

extern "C" void fn_1_120830(void* self, f32* v) {
    colourAll(FLD(void*, self, 0x4C), v);
    colourAll(FLD(void*, self, 0x50), v);
    colourAll(FLD(void*, self, 0x54), v);
    colourAll(FLD(void*, self, 0x58), v);
}
