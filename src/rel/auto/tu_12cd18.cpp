// main_rel unit .text 0x12CD18-0x12CDEC
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct Widget {
    void* pool;
    virtual void destroy(s32 flag);
    virtual void setPos(void* pos);
    virtual void v10();
    virtual void* node();
    virtual void update(s32 time);
};

extern "C" {
void fn_1_12F47C(void* self);
void fn_1_12F360(void* self);
void fn_1_12EF0C(void* self);
void fn_1_12E8B8(void* self);
void fn_1_12DDB4(void* self);
void fn_1_12DB14(void* self);
void fn_1_12D758(void* self);
void fn_1_12CDEC(void* self);
extern void* lbl_1_bss_84C0;
}

extern "C" void fn_1_12CD18(void* self, void* a, s32 b) {
    FLD(s32, self, 0xC0) = FLD(s32, FLD(void*, lbl_1_bss_84C0, 0x4), 0x8);
    FLD(void*, self, 0xB8) = a;
    FLD(s32, self, 0xBC) = b;
    fn_1_12F47C(self);
    fn_1_12F360(self);
    fn_1_12EF0C(self);
    fn_1_12E8B8(self);
    fn_1_12DDB4(self);
    fn_1_12DB14(self);
    if (FLD(s32, self, 0x94) >= 1) {
        for (s32 i = 0; i < 8; i++) {
            Widget* w = FLD(Widget*, self, 0x98 + i * 4);
            if (w != 0) {
                w->update(FLD(s32, self, 0xC0));
            }
        }
    }
    fn_1_12D758(self);
    fn_1_12CDEC(self);
}
