// main_rel unit .text 0x120B18-0x121024: post-race screens and leaderboards
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))

typedef void* (*FnThisRet)(void*);
typedef void (*FnObjPtr)(void*, void*);
extern "C" {
void* fn_1_118F34(void* a, void* owner, f32* size, char* name);
void* fn_1_1207BC(void* owner, f32* size, char* name);
void* fn_801134F8(void* pool);
void fn_80112E94(void* a, void* b);
void fn_800590E4(void* p);
extern void* lbl_1_bss_730;
extern char lbl_1_data_16EA0[];
extern char lbl_1_data_1794C[];
extern f32 lbl_1_rodata_16018;
extern f32 lbl_1_rodata_160A0;
extern f32 lbl_1_rodata_160BC;
extern f32 lbl_1_rodata_160C0;
extern f32 lbl_1_rodata_160C4;
}

static inline void release(void* p) {
    if (p != 0) {
        u32 rc = FLD(u32, p, 4) - 1;
        FLD(u32, p, 4) = rc;
        if ((rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Hands the result of item's vtable slot 0x14 to the pool.
static inline void pool_put(void* e, s32 off, void* item) {
    void* res = TCALL(FnThisRet, item, 4, 0x14)(item);
    fn_80112E94(FLD(void*, e, off), res);
}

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

static inline void part(void* self, s32 off, void* owner, f32* size, f32* c) {
    FLD(void*, self, off) = fn_1_1207BC(owner, size, lbl_1_data_16EA0);
    colourAll(FLD(void*, self, off), c);
    pool_put(self, 0x48, FLD(void*, self, off));
}

extern "C" void* fn_1_120B18(void* self, void* owner, f32* dims) {
    fn_1_118F34(self, owner, dims, lbl_1_data_16EA0);
    FLD(void*, self, 4) = lbl_1_data_1794C;
    FLD(s32, self, 0x48) = 0;

    f32 black[4];
    black[0] = lbl_1_rodata_16018;
    black[1] = lbl_1_rodata_16018;
    black[2] = lbl_1_rodata_16018;
    black[3] = lbl_1_rodata_160BC;
    colourAll(self, black);

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x48));
    FLD(void*, self, 0x48) = fn_801134F8(pool);
    fn_80112E94(FLD(void*, self, 0x48), FLD(void*, self, 0x2C));

    f32 size[2];
    f32 c[4];
    size[0] = dims[0];
    c[0] = lbl_1_rodata_160C0;
    c[1] = lbl_1_rodata_160A0;
    c[2] = lbl_1_rodata_160A0;
    c[3] = lbl_1_rodata_160BC;
    size[1] = dims[1];
    size[0] = lbl_1_rodata_160C4;
    part(self, 0x4C, owner, size, c);
    part(self, 0x50, owner, size, c);

    f32 size2[2];
    size2[1] = dims[1];
    size2[0] = dims[0];
    size2[1] = lbl_1_rodata_160C4;
    part(self, 0x54, owner, size2, c);
    part(self, 0x58, owner, size2, c);
    return self;
}
