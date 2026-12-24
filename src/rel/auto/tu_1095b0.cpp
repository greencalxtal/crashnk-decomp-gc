// main_rel unit .text 0x1095B0-0x10A078 (HUD). Two elements:
// - the track-model bar (1095B0, 109A28): up to 10 "trkN" model nodes stacked
//   along y; slot i is {node, height, translation} at self+0x5C+i*0x14, the
//   slot count is at +0x124 and the total height at +0x128.
// - the speedometer (109BA8..109FE4): +0x5C rotation speed, +0x68 rotation,
//   +0x74 max rotation (Vec3 each), +0x80 needle max angle, +0x84 needle node.
// Refcounts are at +4 (low 23 bits); pooled strings have {block, count} at -8.
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Slot {
    void* node;
    f32 height;
    Vec3 pos;
};

struct TrackBar {
    u8 pad[0x5C];
    Slot slots[10];
    s32 count;  // +0x124
    f32 total;  // +0x128
};

#define S32AT(p, off) (*(s32*)((char*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((char*)(p) + (off)))
#define PAT(p, off) (*(char**)((char*)(p) + (off)))
#define SLOTS(p) (((TrackBar*)(p))->slots)

extern "C" u32 lbl_802333A8; // string pool
extern "C" char* lbl_802408A8;
extern "C" char* lbl_802408D8;
extern "C" char* lbl_802422C8;
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_84C0; // clock source
extern "C" void* lbl_1_bss_12C5C; // kart list
extern "C" char lbl_1_data_16158[];
extern "C" char lbl_1_data_16228[];
extern "C" char lbl_1_data_16234[];
extern "C" char lbl_1_data_16264[];

extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void fn_1_EA3EC(const char* value, f32* out);
extern "C" void fn_1_EA52C(const char* value, Vec3* out);
extern "C" void fn_1_EFC8C(void* self, s32 flag);
extern "C" void fn_1_EFDCC(void* self, const char* name, const char* value);
extern "C" void fn_1_EFE38(void* a, void* b);
extern "C" void fn_1_EFFB8(void* out, void* node, void* name, void* meta);
extern "C" void fn_1_F032C(void* out, void* node, void* arg, char* name, void* meta);
extern "C" void fn_80006E00(void* p);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* pool, const char* text);
extern "C" u32 fn_80046988(s32 size);
extern "C" void fn_800590E4(void* p);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" void fn_800A6EE0(void* m, void* v);
extern "C" void fn_800A6EFC(void* matrix, float* out);
extern "C" void fn_800A7450(void* out, f32 ax, f32 ay, f32 az);
extern "C" void* fn_801134F8(void* pool);
extern "C" void fn_801136D0();
extern "C" void fn_80134DAC(void);
extern "C" int sscanf(const char* str, const char* fmt, ...);
extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strncpy(char* dst, const char* src, unsigned long n);

extern "C" void fn_1_109E90(char* self, f32 speed);
extern "C" void fn_1_109ED8(char* self, s32 i);

static inline void addRef(char* p) {
    if (p != 0) {
        S32AT(p, 4) += 1;
    }
}

static inline void release(char* p) {
    if (p != 0) {
        S32AT(p, 4) -= 1;
        if ((S32AT(p, 4) & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline char* dynCast(char* p, char* meta) {
    if (p != 0 && fn_8005A5AC(p, meta) != 0) {
        return p;
    }
    return 0;
}

static inline void* internOrNull(const char* name) {
    if (name == 0) {
        return 0;
    }
    if (lbl_802333A8 == 0) {
        u32 v = fn_80046988(0x10);
        if (v != 0) {
            v = (u32)fn_8004679C((void*)v);
        }
        lbl_802333A8 = v;
    }
    return fn_800468DC((void*)lbl_802333A8, name);
}

// Collects the "trk0".."trk9" children of the track model and measures them.
extern "C" void fn_1_1095B0(char* self, char* node) {
    char* data = lbl_1_data_16158;
    Vec3 max;
    Vec3 min;
    char buf[0x14];
    s32 num;
    s32 i;

    fn_1_EFE38(self, node);
    ((TrackBar*)self)->count = 0;
    for (i = 0; i < 10; i++) {
        SLOTS(self)[i].node = 0;
    }
    ((TrackBar*)self)->total = 0.0f;

    char* root = node;
    addRef(root);
    char* name = (char*)internOrNull(data + 0xC8);
    if (lbl_802422C8 == 0 || !(*(u32*)(lbl_802422C8 + 0x24) & 4)) {
        fn_80134DAC();
    }
    char* found;
    fn_1_EFFB8(&found, &root, &name, lbl_802422C8);
    char* list = dynCast(found, lbl_802422C8);
    release(found);
    if (name != 0) {
        char* h = name - 8;
        s32 c = S32AT(h, 4) - 1;
        S32AT(h, 4) = c;
        if (c == 0) {
            fn_8006BD54(PAT(h, 0), h);
        }
    }
    release(root);
    if (list == 0) {
        return;
    }

    for (i = 0; i < (PAT(list, 0x1C) != 0 ? S32AT(PAT(list, 0x1C), 8) : 0); i++) {
        char* elem = dynCast(((char**)PAT(PAT(list, 0x1C), 0x10))[i], lbl_802422C8);
        if (elem != 0) {
            s32 idx;
            strncpy(buf, PAT(elem, 8), 0x14);
            buf[3] = 0;
            if (strcmp(buf, data + 0xC0) != 0) {
                idx = -1;
            } else if (sscanf(PAT(elem, 8) + 3, data + 0xC4, &num) != 1) {
                idx = -1;
            } else {
                idx = num;
            }
            if (idx >= 0 && idx < 10) {
                SLOTS(self)[idx].node = elem;
                fn_800A6EFC(elem + 0x20, &SLOTS(self)[idx].pos.x);
            }
        }
    }

    for (((TrackBar*)self)->count = 0;
         ((TrackBar*)self)->count < 10 && SLOTS(self)[((TrackBar*)self)->count].node != 0;
         ((TrackBar*)self)->count++) {
    }

    for (i = 0; i < ((TrackBar*)self)->count; i++) {
        char* obj = (char*)SLOTS(self)[i].node;
        f32 height;
        if (obj == 0) {
            height = 0.0f;
        } else {
            // descend through first children until a geometry node
            obj = dynCast(obj, lbl_802408D8);
            while (obj != 0 && dynCast(obj, lbl_802408A8) == 0) {
                obj = dynCast(obj, lbl_802408D8);
                obj = *(char**)PAT(PAT(obj, 0x1C), 0x10);
            }
            if (obj == 0) {
                height = 0.0f;
            } else {
                obj = dynCast(obj, lbl_802408A8);
                char* geom = *(char**)PAT(PAT(obj, 0x20), 0x10);
                if (geom == 0) {
                    height = 0.0f;
                } else {
                    void** vt = *(void***)geom;
                    ((void (*)(void*, Vec3*, Vec3*))vt[0x7C / 4])(geom, &min, &max);
                    height = max.y - min.y;
                }
            }
        }
        SLOTS(self)[i].height = height;
        ((TrackBar*)self)->total += SLOTS(self)[i].height;
    }
}

// Fills the bar up to speed/32.56 of its height; the slots above the split
// are pushed out by their own height.
extern "C" void fn_1_109A28(char* self) {
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart == 0) {
        return;
    }
    f32 level = F32AT(PAT(kart, 8), 0x3C) / 32.56f * ((TrackBar*)self)->total;
    f32 sum = 0.0f;
    s32 i;
    for (i = 0; i < ((TrackBar*)self)->count; i++) {
        sum += SLOTS(self)[i].height;
        if (sum < level) {
            fn_800A6EE0((char*)SLOTS(self)[i].node + 0x20, &SLOTS(self)[i].pos);
        } else {
            Vec3 v;
            v.y = SLOTS(self)[i].pos.y + (sum - level);
            v.z = SLOTS(self)[i].pos.z + 0.0f;
            v.x = SLOTS(self)[i].pos.x + 0.0f;
            fn_800A6EE0((char*)SLOTS(self)[i].node + 0x20, &v);
            break;
        }
    }
    for (i++; i < ((TrackBar*)self)->count; i++) {
        Vec3 v;
        v.z = SLOTS(self)[i].pos.z + 0.0f;
        v.x = SLOTS(self)[i].pos.x + 0.0f;
        v.y = SLOTS(self)[i].pos.y + SLOTS(self)[i].height;
        fn_800A6EE0((char*)SLOTS(self)[i].node + 0x20, &v);
    }
}

// Attaches the "Speedometer" model and remembers its needle node.
extern "C" void fn_1_109BA8(char* self, void* arg) {
    char* model = (char*)fn_801134F8(PAT(lbl_1_bss_730, 0x70));
    fn_1_EFE38(self, model);

    char* m = model;
    if (lbl_802408D8 == 0 || !(*(u32*)(lbl_802408D8 + 0x24) & 4)) {
        fn_801136D0();
    }
    char* found;
    fn_1_F032C(&found, m, arg, lbl_1_data_16228, lbl_802408D8);
    release(found);

    m = model;
    if (lbl_802422C8 == 0 || !(*(u32*)(lbl_802422C8 + 0x24) & 4)) {
        fn_80134DAC();
    }
    char* needle;
    fn_1_F032C(&needle, m, arg, lbl_1_data_16234, lbl_802422C8);
    char* n = dynCast(needle, lbl_802422C8);
    addRef(n);
    release(PAT(self, 0x84));
    PAT(self, 0x84) = n;
    release(needle);
    release(model);
}

extern "C" void fn_1_109D80(char* self) {
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, S32AT(self, 0x1C));
    if (kart == 0) {
        return;
    }
    fn_1_109E90(self, F32AT(PAT(kart, 8), 0x3C) / 38.0f);
    f32 dt = (f32)S32AT(PAT(lbl_1_bss_84C0, 4), 8);
    Vec3* speed = (Vec3*)(self + 0x5C);
    Vec3* angle = (Vec3*)(self + 0x68);
    f32 x = speed->x * dt;
    f32 y = speed->y * dt;
    f32 z = speed->z * dt;
    angle->x += x;
    angle->y += y;
    angle->z += z;
    for (s32 i = 0; i < 3; i++) {
        fn_1_109ED8(self, i);
    }
    fn_800A7450(PAT(self, 0x20) + 0x20, F32AT(self, 0x68), F32AT(self, 0x6C), F32AT(self, 0x70));
}

extern "C" void fn_1_109E90(char* self, f32 speed) {
    char* needle = PAT(self, 0x84);
    if (needle != 0) {
        fn_800A7450(needle + 0x20, 0.0f, 0.0f, speed * F32AT(self, 0x80));
    }
}

// Ping-pong of one rotation axis: reverses at the limit.
extern "C" void fn_1_109ED8(char* self, s32 i) {
    f32* v = (f32*)(self + i * 4);
    if ((v[0x5C / 4] < 0.0f) != (v[0x68 / 4] >= v[0x74 / 4])) {
        v[0x68 / 4] = v[0x74 / 4];
        v[0x5C / 4] = -v[0x5C / 4];
        v[0x74 / 4] = -v[0x74 / 4];
    }
}

extern "C" void fn_1_109F38(char* self, const char* name, const char* value) {
    char* data = lbl_1_data_16158;
    fn_1_EFDCC(self, name, value);
    if (strcmp(name, data + 0xE4) == 0) {
        fn_1_EA52C(value, (Vec3*)(self + 0x5C));
    } else if (strcmp(name, data + 0xF4) == 0) {
        fn_1_EA52C(value, (Vec3*)(self + 0x74));
    } else if (strcmp(name, data + 0x100) == 0) {
        fn_1_EA3EC(value, (f32*)(self + 0x80));
    }
}

extern "C" void* fn_1_109FE4(char* self, s32 flag) {
    if (self != 0) {
        *(void**)(self + 4) = lbl_1_data_16264;
        if (self + 0x84 != 0) {
            release(PAT(self, 0x84));
        }
        fn_1_EFC8C(self, 0);
        if ((s16)flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
