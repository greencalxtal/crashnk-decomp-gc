// ig unit (fn_8012E6F8..fn_8012EC78): a flip-book texture animation (field setup, apply, time
// to frame, and the texture matrices of the two blended frames).
#include "global.h"

extern "C" {
extern void* lbl_802420A8;
extern char lbl_8021C940[];
struct FlipContext {
    u8 _00[8];
    char* state;  // +8
};
extern FlipContext* lbl_8023973C;
extern const f32 lbl_801E7E50;  // 0
extern const f32 lbl_801E7E54;  // 1
extern const f32 lbl_801E7E60;
extern const f32 lbl_801E7E64;

s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 index);
void fn_80045A94(void* field, s32 value);
void fn_8001F2FC(void* field, s32 n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
double fn_800821E8(double, double);  // fmod
void fn_800A7088(void* m, const f32* scale);
void fn_800A6EE0(void* m, const f32* translation);
}

struct TimeSource {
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
    virtual s64 time();  // +0x5C
};

struct FlipBook {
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
    virtual void evaluate(const s64* now, s32* frame, s32* next, f32* blend);  // +0x60

    u32 refCount;
    f32 rate;        // +8
    s32 columns;     // +0xC
    s32 rows;        // +0x10
    s32 frames;      // +0x14
    u32 matrix0;     // +0x18: offset into the context state
    u32 matrix1;     // +0x1C
    u8 blendOn;      // +0x20
    u8* blendColor;  // +0x24
    f32 period;      // +0x28
    f32 duration;    // +0x2C
    f32 scaleU;      // +0x30
    f32 scaleV;      // +0x34
    f32 position;    // +0x38
    u32 _3C;
    s64 lastTime;    // +0x40
    s32 lastFrame;   // +0x48
    f32 lastBlend;   // +0x4C
};

extern "C" {
void fn_8012EB88(FlipBook* self, s32 frame, void* matrix);
void fn_8012EC54(FlipBook* self, s32 n, s32* column, s32* row);
void fn_8012EC78(FlipBook* self);

void fn_8012E6F8() {
    void* meta = lbl_802420A8;
    char* const base = lbl_8021C940;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 3);
    fn_80045A94(fn_80056674(meta, n + 1), 0x32);
    fn_8001F2FC(fn_80056674(meta, n + 2), 1);
    fn_80056738(meta, base + 0x48, base + 0x54, base + 0x60, n);
}

void fn_8012E798(FlipBook* self, void* unused, TimeSource* source) {
    (void)unused;
    s64 now = source->time();
    s32 frame = 0;
    s32 next = 0;
    f32 blend = lbl_801E7E50;
    self->evaluate(&now, &frame, &next, &blend);
    fn_8012EB88(self, frame, lbl_8023973C->state + self->matrix0);
    if (self->blendOn) {
        fn_8012EB88(self, next, lbl_8023973C->state + self->matrix1);
        f32* color = (f32*)(self->blendColor + 0xC);
        color[0] = blend;
        color[1] = blend;
        color[2] = blend;
        color[3] = lbl_801E7E54;
    }
}

int fn_8012E884(FlipBook* self) {
    fn_8012EC78(self);
    self->scaleU = lbl_801E7E54 / (f32)self->columns;
    self->scaleV = lbl_801E7E54 / (f32)self->rows;
    f32 v[3];
    v[0] = self->scaleU;
    v[1] = self->scaleV;
    v[2] = lbl_801E7E54;
    fn_800A7088(lbl_8023973C->state + self->matrix0, v);
    if (self->matrix1 != 0) {
        f32 w[3];
        w[0] = self->scaleU;
        w[1] = self->scaleV;
        w[2] = lbl_801E7E54;
        fn_800A7088(lbl_8023973C->state + self->matrix1, w);
    }
    self->lastTime = 0;
    self->position = lbl_801E7E50;
    self->lastFrame = 0;
    self->lastBlend = lbl_801E7E50;
    return 1;
}

void fn_8012E9A0(FlipBook* self, const s64* now, s32* frame, s32* next, f32* blend) {
    f32 pos = self->position;
    if (self->lastTime > 0) {
        s32 ticks = (s32)((*now - self->lastTime) / 0x40000);
        pos += lbl_801E7E60 * (lbl_801E7E64 * (f32)ticks);
        pos = (f32)fn_800821E8(pos, self->duration);
    }
    if (lbl_801E7E50 == self->period) {
        *frame = self->lastFrame;
        *blend = self->lastBlend;
    } else {
        *frame = (s32)(pos / self->period);
        *blend = (f32)fn_800821E8(pos, self->period) / self->period;
    }
    if (*frame < 0)
        *frame += self->frames;
    if (pos >= lbl_801E7E50) {
        *next = *frame + 1;
        if (*next >= self->frames)
            *next = 0;
    } else {
        *next = *frame - 1;
        if (*next < 0)
            *next = self->frames - 1;
    }
    self->lastTime = *now;
    self->position = pos;
    self->lastFrame = *frame;
    self->lastBlend = *blend;
}

void fn_8012EB88(FlipBook* self, s32 frame, void* matrix) {
    s32 column = 0;
    s32 row = 0;
    fn_8012EC54(self, frame, &column, &row);
    f32 v[3];
    v[0] = (f32)column * self->scaleU;
    v[1] = self->scaleV * (f32)(self->rows - 1 - row);
    v[2] = lbl_801E7E50;
    fn_800A6EE0(matrix, v);
}

void fn_8012EC54(FlipBook* self, s32 n, s32* column, s32* row) {
    *column = n % self->columns;
    *row = n / self->columns;
}

void fn_8012EC78(FlipBook* self) {
    if (lbl_801E7E50 == self->rate) {
        self->period = lbl_801E7E50;
        self->duration = lbl_801E7E50;
    } else {
        self->period = lbl_801E7E54 / self->rate;
        self->duration = self->period * (f32)self->frames;
    }
}
}
