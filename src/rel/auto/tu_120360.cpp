// main_rel unit .text 0x120360-0x120828: post-race screens and leaderboards
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))

typedef void* (*FnThisRet)(void*);
typedef void (*FnObjPtr)(void*, void*);
typedef f32 (*FnScale)(void*, f32);
typedef void* (*FnAlloc)(void*, u32);

extern "C" {
void* fn_1_11C7B0(void* owner, void* a, void* b);
void* fn_1_118F34(void* a, void* owner, f32* size, char* name);
void fn_1_119E30(void* self, f32* v);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
void* fn_1_1203CC(void* self, void* owner, void* entry, void* data);
void* fn_1_1207BC(void* owner, f32* size, char* name);
void* fn_801134F8(void* pool);
void fn_80112E94(void* a, void* b);
void fn_800590E4(void* p);
extern void* lbl_1_bss_730;
extern char lbl_1_bss_4818C[];
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_17A2C[];
extern char lbl_1_data_1796C[];
extern f32 lbl_1_rodata_16018;
extern f32 lbl_1_rodata_16054;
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

static inline f32 scaleOf() {
    void* o = (char*)lbl_1_bss_730 + 0x98;
    return VCALL(FnScale, o, 0x20)(o, lbl_1_rodata_16054);
}

extern "C" void* fn_1_120360(void* owner, void* entry, void* data) {
    void* r = VCALL(FnAlloc, owner, 0x1C)(owner, 0x4C);
    if (r != 0) {
        r = fn_1_1203CC(r, owner, entry, data);
    }
    return r;
}

extern "C" void* fn_1_1203CC(void* self, void* owner, void* entry, void* data) {
    char* str = lbl_1_data_16DB0;

    FLD(void*, self, 0x00) = owner;
    FLD(void*, self, 0x04) = lbl_1_data_17A2C;
    FLD(s32, self, 0x08) = 0;
    FLD(f32, self, 0x0C) = lbl_1_rodata_16054;
    FLD(u8, self, 0x10) = 0;
    FLD(f32, self, 0x14) = lbl_1_rodata_16018;
    FLD(f32, self, 0x18) = lbl_1_rodata_16018;
    FLD(f32, self, 0x1C) = lbl_1_rodata_16018;
    FLD(s32, self, 0x20) = 0;
    FLD(u8, self, 0x24) = 0;
    FLD(void*, self, 0x04) = lbl_1_data_1796C;
    FLD(f32, self, 0x28) = lbl_1_rodata_16018;
    FLD(f32, self, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, self, 0x30) = lbl_1_rodata_16018;
    FLD(s32, self, 0x34) = 0;
    FLD(void*, self, 0x38) = data;
    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x34));
    FLD(void*, self, 0x34) = fn_801134F8(pool);

    f32 size[2];
    size[0] = FLD(f32, FLD(void*, self, 0x38), 0);
    size[1] = FLD(f32, FLD(void*, self, 0x38), 0);
    char* name;
    switch (FLD(u32, entry, 0)) {
    default:
    case 0:
        name = str + 0x2C8;
        break;
    case 1:
        name = str + 0x2D4;
        break;
    case 3:
        name = str + 0x2E4;
        break;
    case 2:
        name = str + 0x2F0;
        break;
    case 4:
        name = str + 0x2FC;
        break;
    case 5:
        name = str + 0x30C;
        break;
    case 6:
        name = str + 0x318;
        break;
    case 7:
        name = str + 0x324;
        break;
    case 8:
        name = str + 0x330;
        break;
    case 9:
        name = str + 0x340;
        break;
    case 10:
        name = str + 0x350;
        break;
    case 11:
        name = str + 0x35C;
        break;
    case 12:
        name = str + 0x368;
        break;
    case 13:
        name = str + 0x374;
        break;
    case 14:
        name = str + 0x37C;
        break;
    case 15:
        name = str + 0x384;
        break;
    }
    FLD(void*, self, 0x3C) = fn_1_1207BC(owner, size, name);
    pool_put(self, 0x34, FLD(void*, self, 0x3C));

    FLD(void*, self, 0x40) = fn_1_11C7B0(owner, (char*)entry + 4, str + 0x138);
    f32 colour[4];
    f32 r = scaleOf();
    f32 g = scaleOf();
    f32 b = scaleOf();
    colour[0] = r;
    colour[1] = g;
    colour[2] = b;
    colour[3] = lbl_1_rodata_16054;
    fn_1_119E30(FLD(void*, self, 0x40), colour);
    pool_put(self, 0x34, FLD(void*, self, 0x40));

    s32 t = FLD(s32, entry, 0x14);
    fn_1_13A2DC(lbl_1_bss_4818C, 0x40, str + 0xC8, t / 60000, (t / 1000) % 60, (t / 10) % 100);
    FLD(void*, self, 0x44) = fn_1_11C7B0(owner, lbl_1_bss_4818C, str + 0x2C0);
    pool_put(self, 0x34, FLD(void*, self, 0x44));

    char rank[8];
    fn_1_13A2DC(rank, 8, str + 0x250, FLD(s32, entry, 0x1C));
    FLD(void*, self, 0x48) = fn_1_11C7B0(owner, rank, str + 0x2C0);
    pool_put(self, 0x34, FLD(void*, self, 0x48));

    f32 zero[3];
    zero[0] = lbl_1_rodata_16018;
    zero[1] = lbl_1_rodata_16018;
    zero[2] = lbl_1_rodata_16018;
    TCALL(FnObjPtr, self, 4, 0xC)(self, zero);
    return self;
}

extern "C" void* fn_1_1207BC(void* owner, f32* size, char* name) {
    void* r = VCALL(FnAlloc, owner, 0x1C)(owner, 0x48);
    if (r != 0) {
        r = fn_1_118F34(r, owner, size, name);
    }
    return r;
}
