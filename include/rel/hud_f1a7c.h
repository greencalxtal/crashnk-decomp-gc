// Shared types of the HUD elements in main_rel .text 0xF1A7C-0xF3FF0.
#ifndef REL_HUD_F1A7C_H
#define REL_HUD_F1A7C_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define S32AT(p, off) (*(s32*)((char*)(p) + (off)))
#define U32AT(p, off) (*(u32*)((char*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((char*)(p) + (off)))
#define U16AT(p, off) (*(u16*)((char*)(p) + (off)))
#define U8AT(p, off) (*(u8*)((char*)(p) + (off)))
#define PAT(p, off) (*(char**)((char*)(p) + (off)))

struct Vec2 {
    f32 x, y;
};
struct Vec3 {
    f32 x, y, z;
};

// vtable pointer at +4; slot N is at 8 + 4N.
class Elem {
public:
    s32 x0;
    virtual void v08();
    virtual void v0C(const char* name, const char* value);   // set property
    virtual void v10(void* mgr);                             // attach
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(s32 on);                                // show / hide
};

extern "C" void* lbl_1_bss_12C5C;   // kart list
extern "C" void* lbl_1_bss_1ED2C;   // saved records / menu state
extern "C" char* lbl_1_bss_28B0;    // race state
extern "C" void* lbl_1_bss_3AEC0;   // HUD manager
extern "C" char* lbl_1_bss_4604;    // screen
extern "C" char* lbl_1_bss_84C0;    // clock source

extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void* fn_1_4EDD8(void* list, s32 idx);
extern "C" void* fn_1_9F9C(void* a, void* b);
extern "C" void* fn_1_F765C(void* a);
extern "C" f32 fn_80147CD8(void* a, void* b);
extern "C" void fn_1_ED0E8(void* self, Vec3* pos);
extern "C" void fn_1_ED1D4(void* self, Vec2* size);
extern "C" void fn_1_ED4FC(void* self, void* mgr);
extern "C" void fn_1_ED9DC(void* self, const char* name, const char* value);
extern "C" void fn_1_EDD8C(void* text, void* str);
extern "C" void fn_1_EE140(void* self, u32* colors);
extern "C" s32 fn_8003D81C(const void* a, const void* b);
extern "C" int sprintf(char*, const char*, ...);
extern "C" unsigned long strlen(const char*);

#endif
