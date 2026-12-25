// main_rel unit .text 0x12593C-0x126590: the post-race points table (per-team
// totals and ranks) and the slide updates of its widgets.
#include "rel/postrace_121024.h"

typedef double f64;
typedef void (*FnAdd)(void*, s32, void*);

extern "C" {
s32 fn_1_1159D4(s32 index, void* table);
s32 fn_1_1D4A40(void* h);
s32 fn_1_1D4A4C(void* h, s32 index);
s32 fn_1_1D4AA8(void* h, s32 index);
s32 fn_1_12FDA4(s32 index);
f32* fn_1_E82DC(void* mgr, s32 team, s32 id);
void* fn_1_120AB4(void* owner, f32* pos);
void fn_1_120830(void* self, f32* color);
void* fn_1_1268E4(void* owner, void* rec, void* data, void* layout, s32* scores, void* prev);
void fn_1_12C978(void* self);
void fn_1_12C71C(void* self);
void fn_1_12BFBC(void* self);
void fn_1_12B5C0(void* self);
void fn_1_129FB8(void* self);
void fn_1_1285A0(void* self);
void fn_1_128200(void* self);
void fn_1_125BB0(char* self);
void fn_1_126240(char* self);
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_84C0;
extern f32 lbl_1_rodata_1604C;
extern f32 lbl_1_rodata_16058; // 0.001 (ms to s)
extern f64 lbl_1_rodata_16060; // 0.5
extern f64 lbl_1_rodata_16068; // 3.0
extern f32 lbl_1_rodata_160AC;
extern f32 lbl_1_rodata_160B0;
extern f32 lbl_1_rodata_160EC;
extern f32 lbl_1_rodata_16104;
extern f32 lbl_1_rodata_16108;
}

extern "C" void fn_1_12593C(char* self, s32 a, s32 b) {
    FLD(s32, self, 0x14) = FLD(s32, FLD(void*, lbl_1_bss_84C0, 4), 8);
    FLD(s32, self, 0xC) = a;
    FLD(s32, self, 0x10) = b;
    if (FLD(s32, self, 0x1B0) == -1) {
        FLD(s32, self, 0x1B0) = 2000;
    }
    if (FLD(u8, self, 0x1B4) != 0) {
        FLD(u8, self, 0x1EC) = FLD(s32, lbl_1_bss_28B0, 0x184) == 13;
        if (FLD(u32, lbl_1_bss_28B0, 0x18C) != 0) {
            s32* score = (s32*)(self + 0x1B8);
            s32* rank = (s32*)(self + 0x1D0);
            s32 i;
            for (i = 0; i < 6; i++) {
                score[i] = -1;
                rank[i] = -1;
            }
            for (i = 0; i < fn_1_1D4A40(lbl_1_bss_53058); i++) {
                s32 team = fn_1_1D4A4C(lbl_1_bss_53058, i);
                if (score[team] == -1) {
                    score[team] = 0;
                }
                void* h = lbl_1_bss_53058;
                s32 pts = fn_1_1159D4(i, FLD(char*, self, 8));
                team = fn_1_1D4A4C(h, i);
                score[team] += pts;
            }
            for (i = 0; i < 6; i++) {
                s32 r = -1;
                if (score[i] != -1) {
                    for (s32 j = 0; j < 6; j++) {
                        if (i != j && score[j] != -1) {
                            if (r == -1) {
                                r = 0;
                            }
                            if (score[i] < score[j]) {
                                r++;
                            }
                        }
                    }
                    rank[i] = r;
                }
            }
            // Break ties: every entry gets a distinct rank.
            for (i = 0; i < 6; i++) {
                if (rank[i] != -1) {
                    for (s32 j = 0; j < 6; j++) {
                        if (j != i && rank[j] != -1 && rank[i] == rank[j]) {
                            rank[i]++;
                        }
                    }
                }
            }
        }
        FLD(u8, self, 0x1B4) = 0;
    }
    fn_1_12C978(self);
    fn_1_12C71C(self);
    fn_1_12BFBC(self);
    fn_1_12B5C0(self);
    fn_1_129FB8(self);
    fn_1_1285A0(self);
    fn_1_125BB0(self);
}

static inline void update(void* o, s32 dt) {
    VCALL(FnSetInt, (char*)o + 4, 0x18)(o, dt);
}

extern "C" void fn_1_125BB0(char* self) {
    if (FLD(s32, self, 0x18C) >= 1) {
        if (FLD(u8, self, 0x194) == 0) {
            if (FLD(u32, lbl_1_bss_28B0, 0x18C) != 0) {
                fn_1_128200(self);
            } else {
                fn_1_126240(self);
            }
        }
        for (s32 i = 0; i < fn_1_1D4A40(lbl_1_bss_53058); i++) {
            void* w = FLD(void*, self, 0x16C + i * 4);
            if (w) {
                update(w, FLD(s32, self, 0x14));
            }
        }
    }
}

// +8 delay (ms), +0xC speed, +0x10 moving, +0x14 target, +0x24 guard flag.
static inline void slide(char* self, s32 dt) {
    if (FLD(s32, self, 8) > 0) {
        FLD(s32, self, 8) = FLD(s32, self, 8) - dt;
        if (FLD(s32, self, 8) <= 0) {
            FLD(u8, self, 0x10) = 1;
            FLD(s32, self, 8) = 0;
        }
    }
    if (FLD(u8, self, 0x10) != 0) {
        f32 speed = FLD(f32, self, 0xC);
        Vec3f v;
        v.x = FLD(f32, self, 0x14);
        v.y = FLD(f32, self, 0x18);
        v.z = FLD(f32, self, 0x1C);
        f32 dtf = (f32)dt;
        f32 step = speed * (lbl_1_rodata_16058 * dtf);
        Vec3f* pos = ((Node*)self)->getPos();
        v.x -= pos->x;
        v.y -= pos->y;
        v.z -= pos->z;
        f32 d2 = v.x * v.x + v.y * v.y + v.z * v.z;
        f32 d = d2;
        if (d2 > lbl_1_rodata_16018) {
            f64 r = __frsqrte(d2);
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            volatile f32 root = (f32)(d2 * r);
            d = root;
        }
        f32 inv = lbl_1_rodata_16054 / d;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
        if (d <= step) {
            FLD(u8, self, 0x24) = 1;
            ((Node*)self)->setPos(self + 0x14);
            FLD(u8, self, 0x24) = 0;
            FLD(u8, self, 0x10) = 0;
        } else {
            FLD(u8, self, 0x24) = 1;
            v.x *= step;
            v.y *= step;
            v.z *= step;
            Vec3f* p = ((Node*)self)->getPos();
            v.x += p->x;
            v.y += p->y;
            v.z += p->z;
            ((Node*)self)->setPos(&v);
            FLD(u8, self, 0x24) = 0;
        }
    }
}

extern "C" void fn_1_125C6C(char* self, s32 dt) {
    slide(self, dt);
    update(FLD(void*, self, 0x58), dt);
    update(FLD(void*, self, 0x5C), dt);
    update(FLD(void*, self, 0x60), dt);
    for (s32 i = 0; i < 8; i++) {
        void* w = FLD(void*, self, 0x64 + i * 4);
        if (w) {
            update(w, dt);
        }
    }
}

extern "C" void fn_1_125F74(char* self, s32 dt) {
    slide(self, dt);
    update(FLD(void*, self, 0x58), dt);
    update(FLD(void*, self, 0x70), dt);
    update(FLD(void*, self, 0x74), dt);
}

// Argument record of the row factory fn_1_1268E4.
struct RowRec {
    s32 index;
    f32 color[4];
    s32 team;
};

extern "C" void fn_1_126240(char* self) {
    f32 n = (f32)fn_1_1D4A40(lbl_1_bss_53058);
    f32 pos2[2];
    pos2[0] = lbl_1_rodata_1604C;
    pos2[1] = lbl_1_rodata_160AC;
    Vec3f pos;
    pos.x = lbl_1_rodata_16008 * (lbl_1_rodata_16040 - lbl_1_rodata_1604C);
    f32 top = lbl_1_rodata_16008 * (lbl_1_rodata_16104 - lbl_1_rodata_16108 * n) +
              lbl_1_rodata_160EC;
    pos.y = top;
    pos.z = lbl_1_rodata_16018;

    for (s32 i = 0; i < fn_1_1D4A40(lbl_1_bss_53058); i++) {
        if (FLD(void*, self, 0x16C + i * 4) == 0) {
            s32 racer = fn_1_12FDA4(i);
            RowRec rec;
            rec.index = i;
            s32 team = fn_1_1D4A4C(lbl_1_bss_53058, racer);
            f32* c;
            if (team == 0) {
                c = fn_1_E82DC(lbl_1_bss_3AEC0, 0, fn_1_1D4AA8(lbl_1_bss_53058, racer));
            } else {
                c = fn_1_E82DC(lbl_1_bss_3AEC0, team, -1);
            }
            rec.color[0] = c[0];
            rec.color[1] = c[1];
            rec.color[2] = c[2];
            rec.color[3] = c[3];
            rec.team = 0;
            void* prev = i == 0 ? 0 : FLD(void*, self, 0x168 + i * 4);
            FLD(void*, self, 0x16C + i * 4) =
                fn_1_1268E4(FLD(void*, self, 0), &rec, FLD(void*, self, 8), FLD(void*, self, 4),
                            (s32*)(self + 0x1B8), prev);
            ((Node*)FLD(void*, self, 0x16C + i * 4))->setPos(&pos);
            attach(FLD(void*, self, 0xC), FLD(void*, self, 0x16C + i * 4));
            pos.x += lbl_1_rodata_16018;
            pos.y += lbl_1_rodata_16108;
            pos.z += lbl_1_rodata_16018;
            pos2[0] += lbl_1_rodata_16018;
            pos2[1] += lbl_1_rodata_16108;
        }
    }

    FLD(void*, self, 0x198) = fn_1_120AB4(FLD(void*, self, 0), pos2);
    f32 color[4];
    color[3] = lbl_1_rodata_16054;
    color[0] = lbl_1_rodata_16018;
    color[1] = lbl_1_rodata_16018;
    color[2] = lbl_1_rodata_16018;
    fn_1_120830(FLD(void*, self, 0x198), color);

    Vec3f at;
    at.x = lbl_1_rodata_16008 * (lbl_1_rodata_16040 - pos2[0]) - lbl_1_rodata_160B0;
    at.y = top - lbl_1_rodata_160AC;
    at.z = lbl_1_rodata_16018;
    ((Node*)FLD(void*, self, 0x198))->setPos(&at);
    void* node = ((Node*)FLD(void*, self, 0x198))->sceneNode();
    VCALL(FnAdd, FLD(void*, self, 0xC), 0x80)(FLD(void*, self, 0xC), 0, node);
    FLD(u8, self, 0x194) = 1;
}
