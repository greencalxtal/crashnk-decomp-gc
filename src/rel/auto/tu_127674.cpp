// main_rel unit .text 0x127674-0x12877C: the racer icon of the post-race points
// table, the team rows and the wait before the screen closes.
#include "rel/postrace_121024.h"

extern "C" {
void* fn_1_127674(void* owner, s32 a, s32 racer, void* data, void* layout, s32 c);
void* fn_1_1276F8(char* self, void* owner, s32 a, s32 racer, void* data, void* layout, s32 c);
void fn_1_127AAC(char* self);
void fn_1_127F48(char* self);
void fn_1_128784(char* self, s32 i);
void fn_1_1073C(void* self, s32 value);
void fn_1_10B60(void* obj);
s32 fn_1_1159D4(s32 index, void* table);
void* fn_1_118F34(char* self, void* owner, f32* size, char* name);
void fn_1_119E30(void* self, f32* color);
void* fn_1_1207BC(void* owner, f32* size, char* name);
void fn_1_120830(void* self, f32* color);
void* fn_1_120AB4(void* owner, f32* pos);
void* fn_1_1268E4(void* owner, void* rec, void* data, void* layout, s32* scores, void* prev);
s32 fn_1_12FDA4(s32 index);
void fn_1_13A368(char* dst, const char* src, int size);
void fn_1_13D38(void* self, s32 mode);
u8 fn_1_1A2EDC(u8 a, u8 b, u8 c);
void* fn_1_1B18D4(char* name);
void* fn_1_1B196C(char* name);
s32 fn_1_1D4A40(void* h);
s32 fn_1_1D4A4C(void* h, s32 index);
s32 fn_1_1D4AA8(void* h, s32 index);
void fn_1_1E4284(void* a, char* text, s32 c, f32 d);
s32 fn_1_1F28EC(s32 arg0);
void* fn_1_20900(void* mgr, s32 index);
f32* fn_1_E82DC(void* mgr, s32 team, s32 id);
void fn_1_E96E8(void** out, void* mgr, char* name);
void fn_8005B9F8(void* list, void* value);
void fn_8005BAB8(void* list, s32 newCount);
void fn_8011302C(void** out, void* list, s32 index);
void fn_8011318C(void* group, void* node);
f32 fn_80147CD8(void* font, void* text);
void fn_8014E830(void* self, const f32* a, const f32* b);
char* strrchr(const char* str, int chr);

extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_3B46C;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_4AD4;
extern void* lbl_1_bss_53058;
extern void* lbl_1_bss_7178;
extern char lbl_1_bss_482C8[];
extern char lbl_1_data_177AC[];
extern f32 lbl_1_rodata_1604C;
extern f32 lbl_1_rodata_1607C;
extern f32 lbl_1_rodata_16094;
extern f32 lbl_1_rodata_160AC;
extern f32 lbl_1_rodata_160B0;
extern f32 lbl_1_rodata_160EC;
extern f32 lbl_1_rodata_16104;
extern f32 lbl_1_rodata_16108;
extern f32 lbl_1_rodata_1612C;
extern f32 lbl_1_rodata_16130;
extern f32 lbl_1_rodata_16134;
}

typedef void (*FnAdd)(void*, s32, void*);
typedef void (*FnSetPtr)(void*, void*);

// Argument record of the row factory fn_1_1268E4.
struct RowRec {
    s32 index;
    f32 color[4];
    s32 team;
};

struct Answer {
    s32 value;
    s32 extra;
};
typedef Answer (*FnAsk)(void*, s32);

// Recolours every drawable (flag 4) under a widget's +0x28 text node.
static inline void tintAll(void* widget, const f32* color) {
    tint(widget, color, color);
}

extern "C" void* fn_1_127674(void* owner, s32 a, s32 racer, void* data, void* layout, s32 c) {
    char* self = (char*)VCALL(FnAlloc, owner, 0x1C)(owner, 0x78);
    if (self) {
        self = (char*)fn_1_1276F8(self, owner, a, racer, data, layout, c);
    }
    return self;
}

extern "C" void* fn_1_1276F8(char* self, void* owner, s32 a, s32 racer, void* data, void* layout,
                             s32 c) {
    char* str = lbl_1_data_16DB0;
    f32 size[2];
    size[0] = lbl_1_rodata_16108;
    size[1] = lbl_1_rodata_16108;
    fn_1_118F34(self, owner, size, str + 0xF0);
    FLD(void*, self, 4) = lbl_1_data_177AC;
    FLD(void*, self, 0x48) = 0;
    FLD(void*, self, 0x4C) = layout;
    FLD(void*, self, 0x50) = data;
    FLD(u8, self, 0x54) = 0;
    FLD(s32, self, 0x5C) = racer;
    FLD(s32, self, 0x60) = 0;
    FLD(s32, self, 0x64) = a;
    FLD(s32, self, 0x68) = 0;
    FLD(s32, self, 0x6C) = c;

    f32 size2[2];
    size2[0] = lbl_1_rodata_1607C;
    size2[1] = lbl_1_rodata_1612C;
    FLD(void*, self, 0x70) = fn_1_1207BC(owner, size2, str + 0x7D8);
    f32 black[4];
    black[0] = lbl_1_rodata_16018;
    black[1] = lbl_1_rodata_16018;
    black[2] = lbl_1_rodata_16018;
    black[3] = lbl_1_rodata_16054;
    tintAll(FLD(void*, self, 0x70), black);

    f32 size3[2];
    size3[0] = lbl_1_rodata_1612C;
    size3[1] = lbl_1_rodata_1612C;
    FLD(void*, self, 0x74) = fn_1_1207BC(owner, size3, str + 0x7F0);
    f32 red[4];
    red[0] = lbl_1_rodata_16054;
    red[1] = lbl_1_rodata_16018;
    red[2] = lbl_1_rodata_16018;
    red[3] = lbl_1_rodata_16054;
    tintAll(FLD(void*, self, 0x74), red);

    fn_1_127F48(self);
    fn_1_13A2DC(lbl_1_bss_482C8, 0x10, str + 0x250, FLD(s32, self, 0x68));
    FLD(void*, self, 0x58) = fn_1_11C7B0(FLD(void*, self, 0), lbl_1_bss_482C8, str + 0x2C0);
    f32 color[4];
    color[0] = lbl_1_rodata_16130;
    color[1] = lbl_1_rodata_16130;
    color[2] = lbl_1_rodata_16134;
    color[3] = lbl_1_rodata_16054;
    fn_1_119E30(FLD(void*, self, 0x58), color);

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x48));
    FLD(void*, self, 0x48) = fn_801134F8(pool);
    attach(FLD(void*, self, 0x48), FLD(void*, self, 0x70));
    attach(FLD(void*, self, 0x48), FLD(void*, self, 0x74));
    fn_80112E94(FLD(void*, self, 0x48), FLD(void*, self, 0x2C));
    attach(FLD(void*, self, 0x48), FLD(void*, self, 0x58));
    ((Node*)self)->setPos(self + 0x30);
    fn_1_127AAC(self);
    return self;
}

// Measures the widest line of the number and rebuilds the widget's glyph list.
static inline void setLabel(char* w) {
    f32 width = lbl_1_rodata_16018;
    char line[0x80];
    s32 n = 0;
    for (const char* p = lbl_1_bss_482C8; *p != 0; p++) {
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

    fn_1_1E4284(FLD(void*, w, 0x28), lbl_1_bss_482C8, 0, lbl_1_rodata_16054);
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

// Racer i's score in this icon's row of the results table.
static inline s32 score(char* self, s32 i) {
    if (FLD(u8, self, 0x54) != 0) {
        return FLD(s32*, self, 0x50)[FLD(s32, self, 0x64) * 8 + i];
    }
    return FLD(s32*, self, 0x50)[FLD(s32, self, 0x64) * 8 + i + 64];
}

extern "C" void fn_1_127AAC(char* self) {
    char* str = lbl_1_data_16DB0;
    FLD(u8, self, 0x54) = !FLD(u8, self, 0x54);
    fn_1_127F48(self);
    if (FLD(s32, self, 0x64) == -1) {
        FLD(s32, self, 0x68) = fn_1_1159D4(FLD(s32, self, 0x60), FLD(void*, self, 0x50));
    } else {
        FLD(s32, self, 0x68) = score(self, FLD(s32, self, 0x60));
    }

    char key[0x40];
    fn_1_13A2DC(key, 0x40, str + 0x604, FLD(s32, self, 0x60) + 1);
    s32 id = fn_1_4B37C(key, 0);
    fn_1_13A2DC(key, 0x40, str + 0x1B0, id);
    char* name = (char*)fn_1_4B4AC(key, 0);

    char base[0x80];
    char first[0x80];
    char second[0x80];
    char leaf[0x80];
    char* found = 0;
    void* tex = fn_1_1B18D4(name);
    if (tex) {
        found = name;
    } else {
        fn_1_13A368(base, name, 0x80);
        char* dot = strrchr(base, '.');
        if (dot) {
            *dot = 0;
        }
        fn_1_13A2DC(first, 0x80, str + 0xF8, base, str + 0x100);
        fn_1_13A2DC(second, 0x80, str + 0xF8, base, str + 0x104);
        tex = fn_1_1B18D4(first);
        if (tex) {
            found = first;
        } else {
            tex = fn_1_1B18D4(second);
            if (tex) {
                found = second;
            }
        }
    }
    if (tex) {
        void* target = FLD(void*, self, 0x3C);
        VCALL(FnSetPtr, target, 0x78)(target, FLD(void*, tex, 0xC));
    } else {
        void* loaded;
        fn_1_E96E8(&loaded, lbl_1_bss_3B46C, name);
        release(loaded);
        void* target = FLD(void*, self, 0x3C);
        VCALL(FnSetPtr, target, 0x78)(target, loaded);
        found = name;
    }

    char* slash = strrchr(found, '\\');
    if (!slash) {
        slash = strrchr(found, '/');
    }
    if (slash) {
        fn_1_13A2DC(leaf, 0x80, str + 0x108, slash + 1);
        found = leaf;
    }

    // Texture coordinates of the icon inside its sheet.
    f32* uv = (f32*)fn_1_1B196C(found);
    if (uv) {
        f32 hi[2];
        hi[0] = uv[2];
        hi[1] = uv[1];
        f32 lo[2];
        lo[0] = uv[0];
        lo[1] = uv[3];
        fn_8014E830(FLD(void*, self, 0x28), lo, hi);
    } else {
        f32 hi[2];
        hi[0] = lbl_1_rodata_16054;
        hi[1] = lbl_1_rodata_16018;
        f32 lo[2];
        lo[0] = lbl_1_rodata_16018;
        lo[1] = lbl_1_rodata_16054;
        fn_8014E830(FLD(void*, self, 0x28), lo, hi);
    }

    fn_1_13A2DC(lbl_1_bss_482C8, 0x10, str + 0x250, FLD(s32, self, 0x68));
    setLabel(FLD(char*, self, 0x58));
}

// Picks the racer shown by this icon: the one at place +0x5C in row +0x64.
extern "C" void fn_1_127F48(char* self) {
    FLD(s32, self, 0x60) = -1;
    if (FLD(s32, self, 0x64) == -1) {
        FLD(s32, self, 0x60) = fn_1_12FDA4(FLD(s32, self, 0x5C));
        return;
    }
    s32 seen = 0;
    for (s32 i = 0; i < fn_1_1D4A40(lbl_1_bss_53058); i++) {
        s32 mine = score(self, i);
        s32 same = 0;
        s32 better = 0;
        for (s32 j = 0; j < fn_1_1D4A40(lbl_1_bss_53058); j++) {
            if (j != i) {
                s32 other = score(self, j);
                if (mine < other) {
                    better++;
                } else if (mine == other) {
                    same++;
                }
            }
        }
        if (FLD(s32, self, 0x5C) >= better) {
            s32 tie = FLD(s32, self, 0x5C) - better;
            if (tie <= same && seen++ == tie) {
                FLD(s32, self, 0x60) = i;
                s32 racer = FLD(s32, self, 0x60);
                s32 team = fn_1_1D4A4C(lbl_1_bss_53058, racer);
                f32 color[4];
                f32* c;
                if (team == 0) {
                    c = fn_1_E82DC(lbl_1_bss_3AEC0, 0, fn_1_1D4AA8(lbl_1_bss_53058, racer));
                } else {
                    c = fn_1_E82DC(lbl_1_bss_3AEC0, team, -1);
                }
                color[0] = c[0];
                color[1] = c[1];
                color[2] = c[2];
                color[3] = c[3];
                if (FLD(void*, self, 0x74)) {
                    tintAll(FLD(void*, self, 0x74), color);
                }
                return;
            }
        }
    }
}

// Team game: one row per team, best rank first.
extern "C" void fn_1_128200(char* self) {
    f32 n = (f32)fn_1_1D4A40(lbl_1_bss_53058);
    f32 pos2[2];
    pos2[0] = lbl_1_rodata_1604C;
    pos2[1] = lbl_1_rodata_160AC;
    Vec3f pos;
    pos.x = lbl_1_rodata_16008 * (lbl_1_rodata_16040 - lbl_1_rodata_1604C);
    pos.y = lbl_1_rodata_16008 * (lbl_1_rodata_16104 - lbl_1_rodata_16108 * n) +
            lbl_1_rodata_160EC;
    pos.z = lbl_1_rodata_16018;

    s32 placed = 0;
    for (s32 rank = 0; rank < 6; rank++) {
        for (s32 i = 0; i < fn_1_1D4A40(lbl_1_bss_53058); i++) {
            if (FLD(s32, self, 0x1D0 + fn_1_1D4A4C(lbl_1_bss_53058, i) * 4) != rank) {
                continue;
            }
            RowRec rec;
            rec.index = rank;
            rec.team = fn_1_1D4A4C(lbl_1_bss_53058, i);
            f32* c = fn_1_E82DC(lbl_1_bss_3AEC0, rec.team, -1);
            rec.color[0] = c[0];
            rec.color[1] = c[1];
            rec.color[2] = c[2];
            rec.color[3] = c[3];
            void* prev = placed == 0 ? 0 : FLD(void*, self, 0x168 + placed * 4);
            FLD(void*, self, 0x16C + placed * 4) =
                fn_1_1268E4(FLD(void*, self, 0), &rec, FLD(void*, self, 8), FLD(void*, self, 4),
                            (s32*)(self + 0x1B8), prev);
            ((Node*)FLD(void*, self, 0x16C + placed * 4))->setPos(&pos);
            attach(FLD(void*, self, 0xC), FLD(void*, self, 0x16C + placed * 4));

            f32 height = FLD(f32, FLD(void*, self, 0x16C + placed * 4), 0x88);
            pos2[1] = height;
            FLD(void*, self, 0x198 + placed * 4) = fn_1_120AB4(FLD(void*, self, 0), pos2);
            f32 black[4];
            black[3] = lbl_1_rodata_16054;
            black[0] = lbl_1_rodata_16018;
            black[1] = lbl_1_rodata_16018;
            black[2] = lbl_1_rodata_16018;
            fn_1_120830(FLD(void*, self, 0x198 + placed * 4), black);
            Vec3f at;
            at.x = pos.x - lbl_1_rodata_160B0;
            at.y = pos.y - lbl_1_rodata_160B0;
            at.z = pos.z;
            ((Node*)FLD(void*, self, 0x198 + placed * 4))->setPos(&at);
            f32 faint[4];
            faint[0] = lbl_1_rodata_16018;
            faint[1] = lbl_1_rodata_16018;
            faint[2] = lbl_1_rodata_16018;
            faint[3] = lbl_1_rodata_16094;
            tintAll(FLD(void*, self, 0x198 + placed * 4), faint);
            void* node = ((Node*)FLD(void*, self, 0x198 + placed * 4))->sceneNode();
            VCALL(FnAdd, FLD(void*, self, 0xC), 0x80)(FLD(void*, self, 0xC), 0, node);

            pos.y += lbl_1_rodata_160AC + height;
            placed++;
            break;
        }
    }
    FLD(u8, self, 0x194) = 1;
}

// Waits for every player to confirm, then 1.5 s, then leaves the screen.
extern "C" void fn_1_1285A0(char* self) {
    if (FLD(s32, self, 0x18C) > 0) {
        return;
    }
    if (FLD(s32, self, 0x1B0) > 0) {
        FLD(s32, self, 0x1B0) -= FLD(s32, self, 0x14);
        if (FLD(s32, self, 0x1B0) <= 0) {
            FLD(s32, self, 0x1B0) = 0;
        }
        return;
    }
    s32 ready = 0;
    for (s32 i = 0; i < FLD(s32, self, 0x18); i++) {
        if (FLD(u8, self, 0x58 + i * 0x54) == 0) {
            void* pad = fn_1_20900(lbl_1_bss_7178, i);
            Answer answer = VCALL(FnAsk, pad, 0x34)(pad, 0xF);
            if (answer.value > 0) {
                fn_1_128784(self, i);
                ready++;
            }
        } else {
            ready++;
        }
    }
    if (ready == FLD(s32, self, 0x18) && FLD(s32, self, 0x18C) == 0) {
        if (FLD(s32, self, 0x190) == 0) {
            FLD(s32, self, 0x190) = 1500;
        } else {
            FLD(s32, self, 0x190) -= FLD(s32, self, 0x14);
            if (FLD(s32, self, 0x190) <= 0) {
                fn_1_10B60(lbl_1_bss_4604);
                fn_1_1073C(lbl_1_bss_4604, 1);
                fn_1_1F28EC(1);
                fn_1_13D38(lbl_1_bss_4AD4, 1);
                if (FLD(void*, self, 0x1F0)) {
                    void* node = ((Node*)FLD(void*, self, 0x1F0))->sceneNode();
                    fn_8011318C(FLD(void*, self, 0xC), node);
                }
                if (FLD(void*, self, 0x1F4)) {
                    void* node = ((Node*)FLD(void*, self, 0x1F4))->sceneNode();
                    fn_8011318C(FLD(void*, self, 0xC), node);
                }
                fn_1_1A2EDC(0, 1, 1);
                FLD(s32, self, 0x18C) = 1;
            }
        }
    }
}
