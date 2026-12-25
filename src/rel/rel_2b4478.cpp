// REL unit .text 0x2B4478..0x2B456C (carved from auto/tu_2b4478):
// small accessors/copy helpers of the 0x2B0000 subsystem.  fn_1_2B4478 calls
// vtable slot 3 of its argument and combines the result with this->f8 into a
// 0x1B4000-based address.
typedef unsigned char u8;
typedef float f32;
typedef signed int s32;
typedef unsigned int u32;

struct Obj78 {
    void **vt;   // 0x00
    s32 f4;      // 0x04
    s32 f8;      // 0x08
};

struct Src4C8 {
    f32 x;       // 0x00
    f32 y;       // 0x04
    f32 z;       // 0x08
    s32 fC;      // 0x0C
    f32 a;       // 0x10
    f32 b;       // 0x14
    f32 c;       // 0x18
    f32 d;       // 0x1C
    s32 f20;     // 0x20
};

struct Dst4C8 {
    u8 pad0[0x30];
    f32 x;       // 0x30
    f32 y;       // 0x34
    f32 z;       // 0x38
    s32 pad3C;
    f32 a;       // 0x40
    f32 b;       // 0x44
    f32 c;       // 0x48
    f32 d;       // 0x4C
    s32 f50;     // 0x50
};

struct Dst50C {
    u8 pad0[0x18];
    f32 v[6];    // 0x18
};

extern "C" {
s32 fn_1_2B4478(Obj78 *o, Obj78 *arg);
void fn_1_2B44C8(Dst4C8 *d, Src4C8 *s);
void fn_1_2B450C(Dst50C *d, f32 *s);
void fn_1_2B4540(void *d, void *s);
}

s32 fn_1_2B4478(Obj78 *o, Obj78 *arg) {
    s32 n = ((s32(*)(Obj78 *))arg->vt[3])(arg);
    return ((o->f8 + n) << 4) + 0x1B4000;
}

void fn_1_2B44C8(Dst4C8 *d, Src4C8 *s) {
    f32 x = s->x;
    f32 y = s->y;
    d->x = x;
    x = s->z;
    d->y = y;
    y = s->a;
    d->z = x;
    x = s->b;
    d->a = y;
    y = s->c;
    d->b = x;
    x = s->d;
    d->c = y;
    d->d = x;
    d->f50 = s->f20;
}

void fn_1_2B450C(Dst50C *d, f32 *s) {
    d->v[0] = s[0];
    d->v[1] = s[1];
    d->v[2] = s[2];
    d->v[3] = s[3];
    d->v[4] = s[4];
    d->v[5] = s[5];
}

void fn_1_2B4540(void *dp, void *sp) {
    s32 *d = (s32 *)dp;
    s32 *s = (s32 *)sp;
    *(f32 *)(d + 1) = *(f32 *)s;
    d[2] = s[1];
    d[3] = s[2];
    d[4] = s[3];
    d[5] = s[4];
}
