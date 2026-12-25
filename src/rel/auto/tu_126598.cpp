// main_rel unit .text 0x126598-0x12766C: one row of the post-race points table
// (rank label, two backing sprites and up to eight racer icons).
#include "rel/postrace_121024.h"

extern "C" {
s32 fn_1_1D4A40(void* h);
s32 fn_1_1D4A4C(void* h, s32 index);
s32 fn_1_12FE18(s32 index);
void* fn_1_1207BC(void* owner, f32* size, char* name);
void* fn_1_127674(void* owner, s32 a, s32 racer, void* data, void* layout, s32 c);
void fn_800A66FC(void* m);
void fn_1_1E4284(void* a, char* text, s32 c, f32 d);
f32 fn_80147CD8(void* font, void* text);
void fn_8005B9F8(void* list, void* value);
void fn_8005BAB8(void* list, s32 newCount);
void fn_8011302C(void** out, void* list, s32 index);
void* fn_1_126968(char* self, void* owner, void* rec, void* data, void* layout, s32* scores,
                  char* prev);
extern void* lbl_1_bss_53058;
extern char lbl_1_bss_482D8[];
extern char lbl_1_data_177CC[];
extern f32 lbl_1_rodata_16028;
extern f32 lbl_1_rodata_16078;
extern f32 lbl_1_rodata_160A0;
extern f32 lbl_1_rodata_160B0;
extern f32 lbl_1_rodata_160FC;
extern f32 lbl_1_rodata_16108;
extern f32 lbl_1_rodata_1610C;
extern f32 lbl_1_rodata_16110;
extern f32 lbl_1_rodata_16114;
extern f32 lbl_1_rodata_16118;
extern f32 lbl_1_rodata_1611C;
extern f32 lbl_1_rodata_16120;
extern f32 lbl_1_rodata_16124;
extern f32 lbl_1_rodata_16128;
}

typedef void (*FnMtx)(void*, f32*);

static inline void setPos(void* widget, const void* pos) {
    ((Node*)widget)->setPos(pos);
}

extern "C" void fn_1_126598(char* self, Vec3f* pos) {
    setPos(FLD(void*, self, 0x58), pos);
    Vec3f a = *pos;
    a.x += FLD(f32, FLD(void*, self, 0x58), 0x40);
    setPos(FLD(void*, self, 0x5C), &a);
    Vec3f b = *pos;
    b.x += lbl_1_rodata_1610C;
    b.y += lbl_1_rodata_160B0;
    b.z += lbl_1_rodata_16018;
    setPos(FLD(void*, self, 0x60), &b);
    Vec3f v = *pos;
    v.y -= lbl_1_rodata_160B0;
    v.x += (FLD(f32, FLD(void*, self, 0x58), 0x40) + FLD(f32, FLD(void*, self, 0x5C), 0x40)) -
           lbl_1_rodata_160B0;
    for (s32 i = 0; i < 8; i++) {
        void* w = FLD(void*, self, 0x64 + i * 4);
        if (w) {
            setPos(w, &v);
            v.x += lbl_1_rodata_16018;
            v.y += lbl_1_rodata_16108;
            v.z += lbl_1_rodata_16018;
        }
    }
}

extern "C" void fn_1_126740(char* self, Vec3f* pos) {
    Vec3f delta;
    delta.x = pos->x - FLD(f32, self, 0x30);
    delta.y = pos->y - FLD(f32, self, 0x34);
    delta.z = pos->z - FLD(f32, self, 0x38);
    char* grp = FLD(char*, FLD(void*, self, 0x28), 8);
    FLD(f32, self, 0x30) = pos->x;
    FLD(f32, self, 0x34) = pos->y;
    FLD(f32, self, 0x38) = pos->z;
    f32 m[16];
    fn_800A66FC(m);
    fn_800A6EE0(m, &delta);
    s32 n = FLD(s32, FLD(void*, grp, 0x20), 8);
    for (s32 i = 0; i < n; i++) {
        void* item = FLD(void**, FLD(void*, grp, 0x20), 0x10)[i];
        VCALL(FnMtx, item, 0x78)(item, m);
    }

    Vec3f a = *pos;
    a.x += lbl_1_rodata_16110;
    a.y += lbl_1_rodata_16114;
    a.z += lbl_1_rodata_16018;
    setPos(FLD(void*, self, 0x58), &a);
    Vec3f b = *pos;
    b.y += lbl_1_rodata_16118;
    setPos(FLD(void*, self, 0x70), &b);
    b.x += lbl_1_rodata_1611C;
    setPos(FLD(void*, self, 0x74), &b);
}

extern "C" void* fn_1_1268E4(void* owner, void* rec, void* data, void* layout, s32* scores,
                             char* prev) {
    char* self = (char*)VCALL(FnAlloc, owner, 0x1C)(owner, 0x9C);
    if (self) {
        self = (char*)fn_1_126968(self, owner, rec, data, layout, scores, prev);
    }
    return self;
}

// Argument record built by fn_1_126240.
struct RowRec {
    s32 index;
    f32 color[4];
    s32 team;
};

// Builds the "<rank> <name>[ <points>]" text into lbl_1_bss_482D8.
static inline void formatLabel(char* self, char* str) {
    char* key;
    switch (FLD(s32, self, 0x94)) {
    case 0: key = str + 0x718; break;
    case 1: key = str + 0x71C; break;
    case 2: key = str + 0x720; break;
    default: key = str + 0x724; break;
    }
    void* suffix = fn_1_9F9C(str + 0x120, key);
    if (FLD(s32, self, 0x54) == 0) {
        fn_1_13A2DC(lbl_1_bss_482D8, 0x20, str + 0x7C4, FLD(s32, self, 0x94) + 1, suffix);
    } else {
        FLD(s32, self, 0x98) = 0;
        for (s32 i = 0; i < 8; i++) {
            void* w = FLD(void*, self, 0x64 + i * 4);
            if (w) {
                FLD(s32, self, 0x98) += FLD(s32, w, 0x68);
            }
        }
        fn_1_13A2DC(lbl_1_bss_482D8, 0x20, str + 0x7CC, FLD(s32, self, 0x94) + 1, suffix,
                    FLD(s32, self, 0x98));
    }
}

// Measures the widest line of the label and rebuilds the widget's glyph list.
static inline void setLabel(char* w) {
    f32 width = lbl_1_rodata_16018;
    char line[0x80];
    s32 n = 0;
    for (const char* p = lbl_1_bss_482D8; *p != 0; p++) {
        if (*p == '\n') {
            line[n] = 0;
            f32 x = fn_80147CD8(FLD(void*, w, 0x74), line);
            if (x > width) {
                width = x;
            }
            n = 0;
        } else {
            line[n++] = *p;
        }
    }
    line[n] = 0;
    f32 x = fn_80147CD8(FLD(void*, w, 0x74), line);
    if (x > width) {
        width = x;
    }
    FLD(f32, w, 0x70) = width;

    fn_1_1E4284(FLD(void*, w, 0x28), lbl_1_bss_482D8, 0, lbl_1_rodata_16054);
    fn_8005BAB8(FLD(void*, FLD(void*, w, 0x2C), 0x20), 0);
    void* src = FLD(void*, FLD(void*, w, 0x28), 0x30);
    if (src) {
        char* list = FLD(char*, src, 0x14);
        for (s32 i = 0; i < FLD(s32, list, 8); i++) {
            fn_8005B9F8(FLD(void*, FLD(void*, w, 0x2C), 0x20), FLD(void**, list, 0x10)[i]);
        }
    }
    void* old = FLD(void*, FLD(void*, w, 0x2C), 0x1C);
    for (s32 k = (old ? FLD(s32, old, 8) : 0) - 1; k >= 0; k--) {
        void* ref;
        fn_8011302C(&ref, FLD(void*, w, 0x2C), k);
        release(ref);
    }
    fn_80112E94(FLD(void*, w, 0x2C), FLD(void*, FLD(void*, w, 0x28), 8));
}

static inline void addIcon(char* self, void* owner, s32 slot, s32 racer) {
    FLD(void*, self, 0x64 + slot * 4) =
        fn_1_127674(owner, -1, racer, FLD(void*, self, 0x38), FLD(void*, self, 0x3C),
                    FLD(s32, FLD(void*, self, 0x90), 0x30));
    void* w = FLD(void*, self, 0x64 + slot * 4);
    attach(FLD(void*, self, 0x28), w);
    void* label = FLD(void*, w, 0x74);
    if (label) {
        tint(label, (f32*)(self + 0x44), (f32*)(self + 0x44));
    }
}

static inline s32 points(char* row) {
    if (FLD(s32, row, 0x54) == 0) {
        return FLD(s32, FLD(void*, row, 0x64), 0x68);
    }
    return FLD(s32, row, 0x98);
}

extern "C" void* fn_1_126968(char* self, void* owner, void* recp, void* data, void* layout,
                             s32* scores, char* prev) {
    RowRec* rec = (RowRec*)recp;
    char* str = lbl_1_data_16DB0;
    initWidget(self, owner);
    FLD(void*, self, 4) = lbl_1_data_177CC;
    FLD(s32, self, 0x28) = 0;
    FLD(f32, self, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, self, 0x30) = lbl_1_rodata_16018;
    FLD(f32, self, 0x34) = lbl_1_rodata_16018;
    FLD(void*, self, 0x38) = data;
    FLD(void*, self, 0x3C) = layout;
    FLD(s32*, self, 0x90) = scores;
    *(RowRec*)(self + 0x40) = *rec;
    FLD(s32, self, 0x94) = FLD(s32, self, 0x40);
    s32 i;
    for (i = 0; i < 8; i++) {
        FLD(void*, self, 0x64 + i * 4) = 0;
    }

    f32 full[4];
    f32 half[4];
    f32 faint[4];
    for (i = 0; i < 3; i++) {
        full[i] = half[i] = faint[i] = FLD(f32, self, 0x44 + i * 4);
    }
    full[3] = lbl_1_rodata_160A0;
    half[3] = lbl_1_rodata_160FC;
    faint[3] = lbl_1_rodata_16120;

    f32 size[2];
    size[0] = lbl_1_rodata_16124;
    size[1] = lbl_1_rodata_16028;
    FLD(void*, self, 0x58) = fn_1_1207BC(owner, size, str + 0xF0);
    f32 size2[2];
    size2[0] = lbl_1_rodata_16078;
    size2[1] = lbl_1_rodata_16028;
    FLD(void*, self, 0x5C) = fn_1_1207BC(owner, size2, str + 0xF0);
    tint(FLD(void*, self, 0x58), full, half);
    tint(FLD(void*, self, 0x5C), half, faint);

    formatLabel(self, str);
    FLD(void*, self, 0x60) = fn_1_11C7B0(owner, lbl_1_bss_482D8, str + 0x138);
    fn_1_119C44(FLD(void*, self, 0x60), FLD(char*, self, 0x3C) + 0xD0,
                FLD(char*, self, 0x3C) + 0xC0);

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x28));
    FLD(void*, self, 0x28) = fn_801134F8(pool);

    if (FLD(s32, self, 0x54) == 0) {
        addIcon(self, owner, 0, FLD(s32, self, 0x40));
        FLD(f32, self, 0x84) = lbl_1_rodata_16128;
        FLD(f32, self, 0x88) = lbl_1_rodata_16108;
        FLD(f32, self, 0x8C) = lbl_1_rodata_16018;
    } else {
        s32 count = 0;
        for (i = 0; i < fn_1_1D4A40(lbl_1_bss_53058); i++) {
            s32 team = fn_1_1D4A4C(lbl_1_bss_53058, i);
            if (FLD(s32, self, 0x54) == team) {
                addIcon(self, owner, count, fn_1_12FE18(i));
                count++;
            }
        }
        FLD(f32, self, 0x84) = lbl_1_rodata_16128;
        FLD(f32, self, 0x88) = lbl_1_rodata_16108 * (f32)count;
        FLD(f32, self, 0x8C) = lbl_1_rodata_16018;
    }

    formatLabel(self, str);
    char* label = FLD(char*, self, 0x60);
    setLabel(label);

    // Equal points share the previous row's rank.
    if (prev && points(prev) == points(self)) {
        FLD(s32, self, 0x94) = FLD(s32, prev, 0x94);
        formatLabel(self, str);
        setLabel(FLD(char*, self, 0x60));
    }

    attach(FLD(void*, self, 0x28), FLD(void*, self, 0x58));
    attach(FLD(void*, self, 0x28), FLD(void*, self, 0x5C));
    attach(FLD(void*, self, 0x28), FLD(void*, self, 0x60));
    return self;
}
