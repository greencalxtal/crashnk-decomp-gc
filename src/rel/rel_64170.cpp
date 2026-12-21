// REL unit .text 0x64170..0x646C8: per-frame update and reset of the AI
// driver object (layout in include/rel/drv_64170.h; helpers in rel_64730).
//
// fn_1_64170 advances the driver along its path: every iteration it asks
// fn_1_64B48 whether the kart reached the current node, and if so shifts the
// node window (the next node becomes current, a new next node is fetched, the
// squared segment length is refreshed). When any step happened it rebuilds the
// plane and the direction to the old next node (+0x210). Then it runs the
// steering/obstacle helpers, tracks the "stuck" timer (+0x220..+0x22C) from
// the kart input bit 6, and finally submits the pad.
//
// EQUIVALENT, not matching (see the EQUIVALENT doc): same calls, field offsets
// and constants as retail; mwcc keeps different stack temporaries.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"
#include "rel/drv_64170.h"

// Sub-object at +0x98 of the global lbl_1_bss_730; vtable slot 0x20 returns a
// float for a scale argument.
struct Rate {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual f32 scale(f32 t);
};

struct Glob730 {
    u8 _00[0x98];
    Rate rate; // 0x98
};

struct TimeRec {
    u8 _00[0xC];
    u32 now; // 0x0C
};

struct TimeHolder {
    u8 _00[4];
    TimeRec* rec; // 0x04
};

struct Glob27C0 {
    u8 _00[0x54];
    int a54;
    int a58;
};

extern "C" {
void fn_1_53D84(Drv* self);
void fn_1_57614(Drv* self, int arg, u32 now, f32 f);
void fn_1_64994(Drv* self);
u8 fn_1_64B48(Drv* self);
void fn_1_64C58(Drv* self);
void fn_1_64F4C(Drv* self);
void fn_1_653A8(Drv* self);
void fn_1_6581C(Drv* self);
void fn_1_65970(Drv* self);
void fn_1_65A50(Drv* self);
void fn_1_755AC(DrvPath* path, DrvVec* out, int node, f32 t);
int fn_1_757EC(DrvPath* path, int node);
f32 fn_1_80264(void* a, int b, int c, f32* d);
void fn_1_91FA8(DrvKart* kart, int arg);
u8 fn_1_C15BC(void* self, int bit);
void fn_800A9D7C(void* plane, DrvVec* point, DrvVec* dir);

extern TimeHolder* lbl_1_bss_84C0;
extern Glob730* lbl_1_bss_730;
extern Glob27C0* lbl_1_bss_27C0;
extern void* lbl_1_bss_1ED2C;
extern f32 lbl_1_rodata_147F8;
}

static inline f32 len2(const DrvVec& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static inline f32 len3(const DrvVec& v) {
    return sqrtf(len2(v));
}

extern "C" {

void fn_1_64170(Drv* self) {
    if (self->path != 0) {
        u32 now = lbl_1_bss_84C0->rec->now;
        if (self->t234 < now) {
            fn_1_91FA8(self->kart, 1);
            self->t234 = now + 0x3A98;
        }
        self->f1F8 = self->kart->holder->body->speed;
        fn_1_64994(self);
        int oldNode = self->node;
        u8 moved = 0;
        u8 again;
        do {
            again = fn_1_64B48(self);
            if (again != 0) {
                moved = 1;
                self->node = self->node2;
                self->nodePos = self->nextPos;
                self->node2 = fn_1_757EC(self->path, self->node);
                fn_1_755AC(self->path, &self->nextPos, self->node2, self->pathT);
                DrvVec d;
                d.x = self->nextPos.x - self->nodePos.x;
                d.y = self->nextPos.y - self->nodePos.y;
                d.z = self->nextPos.z - self->nodePos.z;
                self->segLen2 = len2(d);
                self->t234 = now + 0x3A98;
            }
        } while (again != 0);
        if (moved != 0) {
            self->node3 = oldNode;
            self->b209 = 1;
            self->nrm = self->kart->holder->body->up;
            self->nrm.x *= -1.0f;
            self->nrm.y *= -1.0f;
            self->nrm.z *= -1.0f;
            DrvVec dir = self->nrm;
            DrvVec p = self->nodePos;
            fn_800A9D7C(self->plane, &p, &dir);
            DrvVec out;
            fn_1_755AC(self->path, &out, self->node3, self->pathT);
            self->dirTo = out;
            self->dirTo.x -= self->nodePos.x;
            self->dirTo.y -= self->nodePos.y;
            self->dirTo.z -= self->nodePos.z;
            f32 l2 = len2(self->dirTo);
            f32 inv = 1.0f / len3(self->dirTo);
            (void)l2;
            self->dirTo.x *= inv;
            self->dirTo.y *= inv;
            self->dirTo.z *= inv;
        }
        fn_1_64F4C(self);
        fn_1_653A8(self);
        fn_1_6581C(self);
        u8 bit = fn_1_C15BC(self->p88, 6);
        if (bit != 0) {
            if (self->b220 == 0) {
                self->b230 = 1;
                if (self->f224 > lbl_1_bss_730->rate.scale(1.0f)) {
                    self->i22C = 0x2BC;
                } else {
                    self->i22C = 0x4B0;
                }
                self->t228 = now + self->i22C;
            }
        } else {
            self->b230 = 0;
        }
        self->b220 = bit;
        if (self->b230 != 0 && self->t228 < now) {
            self->b204 = 1;
            self->b206 = 0;
            self->t228 = now + self->i22C;
        }
        DrvKart* kart = self->kart;
        u8 hit = 0;
        if (kart->state == 4 && kart->bump > 0.0f) hit = 1;
        if (hit != 0) self->b204 = 0;
        fn_1_65970(self);
        if (self->b208 != 0 && self->p80->v == 0) self->b208 = 0;
        fn_1_64C58(self);
        fn_1_65A50(self);
    }
    fn_1_53D84(self);
}

// Resets the driver flags and timers, then hands over to fn_1_57614.
void fn_1_645F8(Drv* self, int arg) {
    self->b204 = 0;
    self->b205 = 0;
    self->b206 = 0;
    self->b207 = 0;
    self->b208 = 0;
    self->b209 = 0;
    self->f21C = 0.0f;
    self->b220 = 0;
    self->b230 = 0;
    f32 r = fn_1_80264(lbl_1_bss_1ED2C, lbl_1_bss_27C0->a54, lbl_1_bss_27C0->a58,
                       &lbl_1_rodata_147F8);
    self->f224 = r * 0.6f + 0.2f;
    u32 now = lbl_1_bss_84C0->rec->now;
    self->t234 = now + 0x3A98;
    fn_1_57614(self, arg, now, 0.6f);
}
}
