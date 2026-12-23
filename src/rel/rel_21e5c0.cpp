// REL unit .text 0x21E5C0..0x21E788: fn_1_21E5C0, setup of a VV effect from its
// init block: interpolates the key colours and configures the two sub-objects.

typedef unsigned char u8;
typedef long s32;
typedef unsigned long u32;

struct Vec4 {
    float x, y, z, w;
};

struct VvKeyInit {
    Vec4 start;   // 0x00
    Vec4 end;     // 0x10
    s32 count;    // 0x20
    s32 f24;      // 0x24
    float f28;    // 0x28
    float f2C;    // 0x2C
    float f30;    // 0x30
    u32 f34;      // 0x34
    u32 f38;      // 0x38
};

struct VvKeyBody {
    u8 pad0[0x18];
    float f18;  // 0x18
    u8 pad1C[8];
    float f24;  // 0x24
    float f28;  // 0x28
};

struct VvKeyObj {
    u8 pad0[0xC];
    u8 ready;          // 0x0C
    u8 padD[3];
    s32 count;         // 0x10
    Vec4 keys[2];      // 0x14
    s32 f34;           // 0x34
    void* mesh;        // 0x38
    void* f3C;         // 0x3C
    VvKeyBody* body;   // 0x40
};

extern "C" {
extern u8 lbl_1_bss_5E598;
extern u8 lbl_1_bss_5E599;
extern char lbl_1_data_31BD8[];
extern char lbl_1_data_31C28[];
extern const float lbl_1_rodata_178A0;
int fn_80064508(const char* fmt, ...);
int fn_80064468(const char* fmt, ...);
void fn_1_220F5C(s32 a, s32 b, s32 c, void** d, void** e);
void fn_1_22110C(void* obj, u32 a, u32 b, float c);
void fn_800AE710(Vec4* out, Vec4* a, Vec4* b, float t);
}

extern "C" int fn_1_21E5C0(VvKeyObj* self, VvKeyInit* init) {
    if (init->count != 1) {
        if (!lbl_1_bss_5E598) {
            int r = fn_80064508(lbl_1_data_31BD8);
            if (r != 1 && r == 2) lbl_1_bss_5E598 = 1;
        }
        init->count = 1;
    }
    self->count = init->count;
    if (&self->keys[0] == 0) {
        if (!lbl_1_bss_5E599) {
            int r = fn_80064468(lbl_1_data_31C28);
            if (r != 1 && r == 2) lbl_1_bss_5E599 = 1;
        }
        return 0;
    }
    self->f34 = init->f24;
    fn_1_220F5C(self->f34, (self->count + 1) * 2, 2, &self->mesh, &self->f3C);
    fn_1_22110C(self->body, init->f34, init->f38, lbl_1_rodata_178A0);
    self->body->f18 = init->f28;
    self->body->f24 = init->f2C;
    self->body->f28 = init->f30;
    for (s32 i = 0; i <= self->count; i++) {
        fn_800AE710(&self->keys[i], &init->start, &init->end, (float)i / (float)self->count);
    }
    self->ready = 1;
    return 1;
}
