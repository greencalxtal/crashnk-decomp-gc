#ifndef REL_HUD_WIDGET_H
#define REL_HUD_WIDGET_H
// Shared by the HUD place indicator (0xFC1A4..0xFCBC4) and the HUD icon
// column (0xFCC48..0xFD17C).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

// Reference-counted resource (fonts, models): count in the low 23 bits.
struct RefObj {
    s32 unk0;
    u32 refCount;
};

// Child widget: the vtable pointer sits at +4.
class HudWidget {
public:
    s32 unk0;
    virtual void v08();
    virtual void setProperty(const char* name, const char* value); // 0x0C
    virtual void attach(void* pool);                               // 0x10
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void setColor(const f32* rgba);  // 0x28
    virtual void setVisible(s32 visible);    // 0x2C
    virtual void v30();
    virtual void setFont(RefObj* font);      // 0x34
};

extern "C" void* lbl_1_bss_3AEC0; // widget pool
extern "C" void* lbl_1_bss_3B46C; // font table

extern "C" HudWidget* fn_1_E56D0(void* pool, const char* typeName);
extern "C" void fn_1_EDD8C(HudWidget* text, const char* str);
extern "C" void fn_800590E4(RefObj* obj);
extern "C" s32 strcmp(const char* a, const char* b);
extern "C" void fn_1_EA3EC(const char* value, f32* out);
extern "C" u8 fn_1_EA444(const char* value, f32* out2);
extern "C" void fn_1_EA4AC(const char* value, Vec3* out);
extern "C" void fn_1_EA52C(const char* value, Vec3* out);

#endif
