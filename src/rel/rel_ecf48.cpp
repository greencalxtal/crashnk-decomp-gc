// REL unit .text 0xECF48..0xED320: HUD element attributes, colour, position and
// scale. Element vtable is at +4.
//
// Offsets and call targets are verified from the retail disassembly. Names
// are placeholders.

typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define NULL 0

struct Vec2 {
    float x, y;
};

struct Vec3 {
    float x, y, z;
};

struct Mtx44 {
    float m[16];
};

struct Elem {
    void* mgr;
    void** vtbl;
    char pad8[0x18];
    char* node; // +0x20: matrix at +0x20
    char pad24[0xC];
    Vec3 pos;
    float scaleX;
    float scaleY;
    u8 soundOn;
    char pad45[3];
    float col[4];
};

extern "C" void fn_1_EA2F4(void* self, const char* name, const char* value);
extern "C" u8 fn_1_EA59C(const char* value, float* rgba);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int sscanf(const char* s, const char* fmt, ...);
extern "C" void fn_800A66FC(Mtx44* m);                       // identity
extern "C" void fn_800A68D8(Mtx44* m, Mtx44* b);             // multiply
extern "C" void fn_800A6E3C(Mtx44* dst, const void* src);    // copy
extern "C" void fn_800A6EE0(Mtx44* m, const Vec3* t);        // set translation
extern "C" void fn_800A7088(Mtx44* m, const Vec3* scale);    // scale matrix
extern "C" void fn_800A70D8(Mtx44* m, const Vec3* diagonal); // set diagonal

extern "C" char lbl_1_data_13930[]; // attribute names and formats

extern "C" void fn_1_ED0E8(Elem* self, const Vec3* pos);
extern "C" void fn_1_ED1D4(Elem* self, const Vec2* scale);

static inline void set_color(Elem* self, const float* rgba) {
    ((void (*)(Elem*, const float*))self->vtbl[0x28 / 4])(self, rgba);
}

static inline void set_matrix(Elem* self, Mtx44* m) {
    ((void (*)(Elem*, Mtx44*))self->vtbl[0x30 / 4])(self, m);
}

extern "C" void fn_1_ECF48(Elem* self, const char* name, const char* value) {
    char* str = lbl_1_data_13930;
    fn_1_EA2F4(self, name, value);
    if (strcmp(name, str + 0xBC) == 0) {
        Vec3 pos;
        if (sscanf(value, str + 0xC0, &pos.x, &pos.y) == 2) {
            pos.z = 0.0f;
            fn_1_ED0E8(self, &pos);
        }
    } else if (strcmp(name, str + 0xC8) == 0) {
        Vec2 scale;
        if (sscanf(value, str + 0xC0, &scale.x, &scale.y) == 2) {
            fn_1_ED1D4(self, &scale);
        }
    } else if (strcmp(name, str + 0xD0) == 0) {
        float rgba[4];
        if (fn_1_EA59C(value, rgba)) {
            set_color(self, rgba);
        }
    }
}

extern "C" void fn_1_ED064(Elem* self, const float* rgba) {
    self->col[0] = rgba[0];
    self->col[1] = rgba[1];
    self->col[2] = rgba[2];
    self->col[3] = rgba[3];
}

extern "C" void fn_1_ED088(Elem* self) {
    fn_1_ED0E8(self, &self->pos);
    if (self->col[0] >= 0.0f) {
        set_color(self, self->col);
    }
}

extern "C" void fn_1_ED0E8(Elem* self, const Vec3* pos) {
    Mtx44 m;
    self->pos.x = pos->x;
    self->pos.y = pos->y;
    self->pos.z = pos->z;
    fn_800A6E3C(&m, self->node + 0x20);
    fn_800A6EE0(&m, &self->pos);
    set_matrix(self, &m);
}

extern "C" void fn_1_ED15C(Elem* self, const Vec2* pos) {
    Mtx44 m;
    self->pos.x = pos->x;
    self->pos.y = pos->y;
    self->pos.z = 0.0f;
    fn_800A6E3C(&m, self->node + 0x20);
    fn_800A6EE0(&m, &self->pos);
    set_matrix(self, &m);
}

extern "C" void fn_1_ED1D4(Elem* self, const Vec2* scale) {
    float oldX = self->scaleX;
    float oldY = self->scaleY;
    self->scaleX = scale->x;
    self->scaleY = scale->y;
    Vec3 v;
    v.x = self->scaleX;
    v.y = self->scaleY;
    v.z = 1.0f;
    Mtx44 m;
    fn_800A6E3C(&m, self->node + 0x20);
    if (oldX != 0.0f && oldY != 0.0f) {
        Mtx44 s;
        fn_800A66FC(&s);
        Vec3 ratio;
        ratio.x = v.x / oldX;
        ratio.y = v.y / oldY;
        ratio.z = v.z / 1.0f;
        fn_800A7088(&s, &ratio);
        fn_800A68D8(&m, &s);
    } else {
        fn_800A70D8(&m, &v);
    }
    set_matrix(self, &m);
}

extern "C" void fn_1_ED2F0(Elem* self) {
    void* node = self->node;
    ((void (*)(void*))(*(void***)node)[0x88 / 4])(node);
}
