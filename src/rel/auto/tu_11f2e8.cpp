// main_rel unit .text 0x11F2E8-0x11F594: post-race screens and leaderboards
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))

typedef void* (*FnThisRet)(void*);
typedef void (*FnObjPtr)(void*, void*);
typedef void (*FnMix)(void*, void*, void*, f32);

extern "C" {
void* fn_1_9F9C(void* a, void* b);
void* fn_1_11C7B0(void* owner, void* a, void* b);
void fn_1_11C764(void* o, s32 n);
void* fn_801134F8(void* pool);
void fn_80112E94(void* a, void* b);
void fn_800A6EE0(void* m, void* v);
void fn_800590E4(void* p);
extern void* lbl_1_bss_730;
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_17A2C[];
extern char lbl_1_data_179AC[];
extern f32 lbl_1_rodata_16018;
extern f32 lbl_1_rodata_16024;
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

// Feeds the 3-float vector into item->mat+0x20 and copies it to item+0x34..+0x3C.
static inline void place(void* item, f32* v) {
    fn_800A6EE0((char*)FLD(void*, item, 0x30) + 0x20, v);
    FLD(f32, item, 0x34) = v[0];
    FLD(f32, item, 0x38) = v[1];
    FLD(f32, item, 0x3C) = v[2];
}

extern "C" void* fn_1_11F2E8(void* self, void* owner, u8 show0, u8 show1, u8 show2, void* data) {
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
    FLD(void*, self, 0x04) = lbl_1_data_179AC;
    FLD(f32, self, 0x28) = lbl_1_rodata_16018;
    FLD(f32, self, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, self, 0x30) = lbl_1_rodata_16018;
    FLD(s32, self, 0x34) = 0;
    FLD(void*, self, 0x38) = data;
    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x34));
    FLD(void*, self, 0x34) = fn_801134F8(pool);
    FLD(s32, self, 0x44) = 0;
    FLD(s32, self, 0x40) = 0;
    FLD(s32, self, 0x3C) = 0;

    // n counts only the items shown; the text in the entry still follows i.
    s32 n = 0;
    for (s32 i = 0; i < 3; i++) {
        void* name = 0;
        if (i == 0 && show0) {
            name = fn_1_9F9C(str + 0x120, str + 0x12C);
        } else if (i == 1 && show1) {
            name = fn_1_9F9C(str + 0x120, str + 0x254);
        } else if (i == 2 && show2) {
            name = fn_1_9F9C(str + 0x120, str + 0x268);
        }
        if (name != 0) {
            FLD(void*, self, 0x3C + n * 4) = fn_1_11C7B0(owner, name, str + 0x138);
            void* item = FLD(void*, self, 0x3C + n * 4);
            FLD(f32, item, 0x40) = lbl_1_rodata_16054;
            FLD(f32, item, 0x44) = lbl_1_rodata_16054;
            FLD(f32, item, 0x48) = lbl_1_rodata_16018;
            FLD(f32, item, 0x4C) = lbl_1_rodata_16054;
            FLD(f32, item, 0x50) = lbl_1_rodata_16054;
            FLD(f32, item, 0x54) = lbl_1_rodata_16018;
            FLD(f32, item, 0x58) = lbl_1_rodata_16018;
            FLD(f32, item, 0x5C) = lbl_1_rodata_16054;
            fn_1_11C764(FLD(void*, self, 0x3C + n * 4), 0x32);
            FLD(s32, FLD(void*, self, 0x3C + n * 4), 0x6C) = 1;
            item = FLD(void*, self, 0x3C + n * 4);
            place(item, (f32*)((char*)FLD(void*, self, 0x38) + 0x4C0 + n * 0xC));

            item = FLD(void*, self, 0x3C + n * 4);
            char* entry = (char*)FLD(void*, self, 0x38) + n * 0x14;
            TCALL(FnMix, item, 4, 0x1C)(item, FLD(char*, entry, 0x4E4) + i * 0x12C, entry + 0x4EC,
                                        lbl_1_rodata_16024);

            pool_put(self, 0x34, FLD(void*, self, 0x3C + n * 4));
            n++;
        }
    }
    return self;
}
