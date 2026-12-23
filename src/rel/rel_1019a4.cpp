// REL unit .text 0x1019A4..0x101C60 (HUD): property setter ("??" string at
// lbl_1_data_157C8) and transform update of two HUD element types that scale
// their position by the screen size.

typedef signed int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Mtx44 {
    f32 m[16];
};

struct Screen {
    char pad00[8];
    s32 width;  // 0x08
    s32 height; // 0x0C
};

struct App {
    char pad00[4];
    Screen* screen; // 0x04
};

// Scene node: only the vtable offset 0x88 and the matrix at 0x20 are used.
class SceneNode {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void setMatrix(const Mtx44* m); // 0x88
};

struct TextElem {
    char pad00[0x20];
    SceneNode* node;    // 0x20
    char pad24[0x30 - 0x24];
    Vec3 rotation;      // 0x30
    f32 scale[2];       // 0x3C
    char pad44[0x5C - 0x44];
    Vec3 pos;           // 0x5C
};

struct ModelElem {
    char pad00[0x20];
    char* node;         // 0x20
    char pad24[0xE4 - 0x24];
    Vec3 pos;           // 0xE4
};

extern "C" App* lbl_1_bss_84C0;
extern "C" char lbl_1_data_157C8[];

extern "C" int strcmp(const char* a, const char* b);
extern "C" void fn_1_EFDCC(void* self, const char* name, const char* value);
extern "C" void fn_1_EA8D8(void* self, const char* name, const char* value);
extern "C" void fn_1_EA52C(const char* value, void* field);
extern "C" void fn_1_EA9AC(void* self);
extern "C" void fn_800A66FC(Mtx44* m);
extern "C" void fn_800A72A0(Mtx44* m, f32 x, f32 y, f32 z);
extern "C" void fn_800A7194(Mtx44* m, const Vec3* v);
extern "C" void fn_800A6EE0(Mtx44* m, const Vec3* v);
extern "C" void fn_800A68D8(void* dst, const Mtx44* m);

extern "C" void fn_1_1019A4(TextElem* self, const char* name, const char* value) {
    fn_1_EFDCC(self, name, value);
    if (strcmp(name, lbl_1_data_157C8) == 0)
        fn_1_EA52C(value, &self->pos);
}

extern "C" void fn_1_101A04(TextElem* self) {
    f32 s = 0.001f * lbl_1_bss_84C0->screen->height;
    f32 x, y, z;
    z = self->pos.z * s;
    y = self->pos.y * s;
    x = self->pos.x * s;
    Mtx44 m;
    fn_800A66FC(&m);
    fn_800A72A0(&m, x, y, z);
    Vec3 scale;
    f32 sy = self->scale[1];
    f32 sx = self->scale[0];
    scale.x = sx;
    scale.y = sy;
    scale.z = 1.0f;
    fn_800A7194(&m, &scale);
    fn_800A6EE0(&m, &self->rotation);
    self->node->setMatrix(&m);
}

extern "C" void fn_1_101B20(ModelElem* self, const char* name, const char* value) {
    fn_1_EA8D8(self, name, value);
    if (strcmp(name, lbl_1_data_157C8) == 0)
        fn_1_EA52C(value, &self->pos);
}

extern "C" void fn_1_101B80(ModelElem* self) {
    fn_1_EA9AC(self);
    f32 s = 0.001f * lbl_1_bss_84C0->screen->width;
    f32 x, y, z;
    z = self->pos.z * s;
    y = self->pos.y * s;
    x = self->pos.x * s;
    Mtx44 m;
    fn_800A66FC(&m);
    fn_800A72A0(&m, x, y, z);
    fn_800A68D8(self->node + 0x20, &m);
}
