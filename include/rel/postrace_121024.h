// Shared pieces of the post-race widgets at REL 0x121024-0x122CD0. Offsets,
// vtable slots and call arguments follow the retail asm.
#ifndef REL_POSTRACE_121024_H
#define REL_POSTRACE_121024_H

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void* (*FnAlloc)(void*, u32);
typedef u32* (*FnFlags)(void*);
typedef void (*FnSetColor)(void*, s32, const f32*);
typedef void (*FnSetInt)(void*, s32);

struct Vec3f {
    f32 x, y, z;
};

// vtable pointer at +4.
struct Node {
    u32 f0;
    virtual void v08();
    virtual void setPos(const void* pos);
    virtual Vec3f* getPos();
    virtual void* sceneNode();
    virtual void v18();
    virtual void slideTo(s32 delay, f32 speed, const Vec3f* to);
};

// Layout record: a widget starts at `from` and slides to `to`.
struct Slide {
    Vec3f from;
    s32 delay;
    f32 speed;
    Vec3f to;
};

extern "C" {
void fn_1_119C44(void* self, void* a, void* b);
void fn_1_11C764(void* o, s32 n);
void* fn_1_11C7B0(void* owner, void* name, void* font);
void* fn_1_122A84(void* owner, void* name);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
s32 fn_1_4B37C(void* a, s32 b);
s32 fn_1_4B4AC(void* a, s32 b);
u8 fn_1_4B5BC(void* a, s32 b);
void* fn_1_9F9C(void* dict, void* key);
void fn_800590E4(void* p);
void fn_800A6EE0(void* m, void* v);
void fn_80112E94(void* group, void* node);
void* fn_801134F8(void* pool);

extern void* lbl_1_bss_730;
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_17A2C[];
extern f32 lbl_1_rodata_16008; // 0.5
extern f32 lbl_1_rodata_16018; // 0.0
extern f32 lbl_1_rodata_16040;
extern f32 lbl_1_rodata_16048;
extern f32 lbl_1_rodata_16054; // 1.0
}

static inline void release(void* p) {
    if (p) {
        u32* rc = (u32*)((char*)p + 4);
        *rc = *rc - 1;
        if (!(*rc & 0x7FFFFF)) {
            fn_800590E4(p);
        }
    }
}

// Fields common to every widget class here (vtable lbl_1_data_17A2C).
static inline void initWidget(char* self, void* owner) {
    FLD(void*, self, 0) = owner;
    FLD(void*, self, 4) = lbl_1_data_17A2C;
    FLD(s32, self, 8) = 0;
    FLD(f32, self, 0xC) = lbl_1_rodata_16054;
    FLD(u8, self, 0x10) = 0;
    FLD(f32, self, 0x14) = lbl_1_rodata_16018;
    FLD(f32, self, 0x18) = lbl_1_rodata_16018;
    FLD(f32, self, 0x1C) = lbl_1_rodata_16018;
    FLD(s32, self, 0x20) = 0;
    FLD(u8, self, 0x24) = 0;
}

static inline void startSlide(void* self, s32 delay, f32 speed, f32 x, f32 y, f32 z) {
    FLD(u8, self, 0x10) = 0;
    FLD(s32, self, 8) = delay;
    FLD(f32, self, 0xC) = speed;
    FLD(f32, self, 0x14) = x;
    FLD(f32, self, 0x18) = y;
    FLD(f32, self, 0x1C) = z;
}

static inline void attach(void* group, void* widget) {
    fn_80112E94(group, ((Node*)widget)->sceneNode());
}

// Text widgets keep their transform at +0x30 and position at +0x34.
static inline void placeText(void* widget, Vec3f* from) {
    fn_800A6EE0(FLD(char*, widget, 0x30) + 0x20, from);
    FLD(f32, widget, 0x34) = from->x;
    FLD(f32, widget, 0x38) = from->y;
    FLD(f32, widget, 0x3C) = from->z;
}

// Recolours every drawable (flag 4) under a widget's +0x28 text node; entries
// 1, 2 and 5 take `alt`.
static inline void tint(void* widget, const f32* color, const f32* alt) {
    char* node = FLD(char*, FLD(void*, widget, 0x28), 8);
    s32 n = FLD(s32, FLD(void*, node, 0x20), 8);
    for (s32 i = 0; i < n; i++) {
        void* item = FLD(void*, FLD(void**, FLD(void*, node, 0x20), 0x10)[i], 0xC);
        u32* flags = VCALL(FnFlags, item, 0x58)(item);
        if (*flags & 4) {
            s32 count = FLD(s32, item, 0xC);
            for (s32 j = 0; j < count; j++) {
                const f32* c = (j == 1 || j == 2 || j == 5) ? alt : color;
                VCALL(FnSetColor, item, 0x9C)(item, j, c);
            }
        }
    }
}

#endif
