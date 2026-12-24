// REL unit .text 0x11D5F0-0x11F264 (fn_1_11D5F0 .. fn_1_11F07C): post-race screen
// and leaderboard objects. Offsets, vtable slots and call arguments follow the retail
// asm; objects are accessed by byte offset so the layout stays the retail one.
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void* (*FnRetPtr)(void*);
typedef void (*FnObjPtr)(void*, void*);
typedef void (*FnObjInt)(void*, s32);
typedef s32 (*FnObjIntS32)(void*, s32);
typedef void (*FnIdxPtr)(void*, s32, void*);
typedef void (*FnSelfIntPtrF)(void*, s32, void*, f32);

extern "C" {
void fn_1_119E30(void* self, f32* v);
void fn_1_11A810(char* self, s32 dt);
void fn_1_11DAA8(char* self);
void* fn_1_11C7B0(void* a, char* b, char* c);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
void fn_1_13A368(char* dst, const char* src, int size);
void* fn_1_1B18D4(char* a);
void* fn_1_1B196C(void* a);
void fn_1_1E4284(void* a, char* b, s32 c, f32 d);
void* fn_1_20900(void*, s32);
char* fn_1_4B4AC(char* a, s32 b);
void* fn_1_837C0(void* a, s32 b);
void* fn_1_9F9C(void* a, void* b);
void* fn_1_E82DC(void* mgr, s32 team, s32 id);
void fn_1_E96E8(void* out, void* a, void* b);
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, void* value);
void fn_8005BAB8(void* list, s32 newCount);
void fn_800A66FC(void* p);
void fn_800A6EE0(void* m, void* v);
void fn_800A70F4(void* m, const f32* s);
void fn_800A7450(void* out, f32 ax, f32 ay, f32 az);
void fn_800AE710(void* out, void* a, void* b, f32 t);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** a, void* b, s32 c);
f32 fn_80147CD8(void* a, void* b);
void fn_8014E830(void* image, f32* uv0, f32* uv1);
char* strrchr(const char* str, int chr);
char* strstr(const char*, const char*);
}

extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_3B46C;
extern void* lbl_1_bss_7178;
extern char lbl_1_data_16DB0[];
extern f32 lbl_1_rodata_16008;   // 0.5
extern f32 lbl_1_rodata_16018;   // 0.0
extern f32 lbl_1_rodata_16054;   // 1.0
extern f32 lbl_1_rodata_16058;   // 0.001 (ms to s)
extern f32 lbl_1_rodata_16088;   // pi/2
extern f32 lbl_1_rodata_16094;   // 0.4
extern f32 lbl_1_rodata_16098;   // pi
extern f32 lbl_1_rodata_1609C;   // 3pi/2
extern f32 lbl_1_rodata_160A0;   // 0.8
extern f32 lbl_1_rodata_160A4;   // 0.2
extern f32 lbl_1_rodata_160A8;   // 350.0

// Releases a ref-counted object: the count lives at +4, the low 23 bits are the count.
static inline void release(void* p) {
    if (p) {
        u32* rc = (u32*)((char*)p + 4);
        *rc = *rc - 1;
        if (!(*rc & 0x7FFFFF)) {
            fn_800590E4(p);
        }
    }
}

// Four-float extent per item: 1.0 (flag set) or {0.4, 0.4, 0.4, 1.0}.
static inline void fill_ext(f32* ext, s32 flag) {
    if (flag) {
        ext[0] = ext[1] = ext[2] = ext[3] = lbl_1_rodata_16054;
    } else {
        ext[0] = ext[1] = ext[2] = lbl_1_rodata_16094;
        ext[3] = lbl_1_rodata_16054;
    }
}

// Walks the node list of owner (owner+0x28 -> +8 -> +0x20) and folds each item's
// extent into out (vtable slot 0x9C, gated on the flags word of slot 0x58).
static inline void accumulate_extents(void* owner, f32* out) {
    void* node = FLD(void*, FLD(void*, owner, 0x28), 8);
    void* list = FLD(void*, node, 0x20);
    s32 count = FLD(s32, list, 8);
    for (s32 i = 0; i < count; i++) {
        void* item = *(void**)((char*)FLD(void*, list, 0x10) + i * 4);
        void* o = FLD(void*, item, 0xC);
        u32 flags = *(u32*)VCALL(FnRetPtr, o, 0x58)(o);
        if (flags & 4) {
            s32 n = FLD(s32, o, 0xC);
            for (s32 j = 0; j < n; j++) {
                VCALL(FnIdxPtr, o, 0x9C)(o, j, out);
            }
        }
    }
}

// Copies src into dst line by line; the item's +0x70 gets the widest line width
// reported by fn_80147CD8 (item+0x74 font). A newline ends a line.
static inline void set_label_text(void* item, const char* src, char* dst) {
    f32 best = lbl_1_rodata_16018;
    s32 n = 0;
    for (const char* p = src; *p; p++) {
        if (*p == '\n') {
            dst[n] = 0;
            f32 w = fn_80147CD8(FLD(void*, item, 0x74), dst);
            if (w > best) {
                best = w;
            }
            n = 0;
        } else {
            dst[n++] = *p;
        }
    }
    dst[n] = 0;
    f32 w = fn_80147CD8(FLD(void*, item, 0x74), dst);
    if (w > best) {
        best = w;
    }
    FLD(f32, item, 0x70) = best;
}

// Drops the item's list entries and its holder list, then relinks the holder.
static inline void reset_item_lists(void* item) {
    void* holder = FLD(void*, item, 0x2C);
    void* node30 = FLD(void*, FLD(void*, item, 0x28), 0x30);
    if (node30) {
        void* sub = FLD(void*, node30, 0x14);
        for (s32 k = 0; k < FLD(s32, sub, 8); k++) {
            fn_8005B9F8(FLD(void*, holder, 0x20), ((void**)FLD(void*, sub, 0x10))[k]);
        }
    }
    s32 n = 0;
    void* h1c = FLD(void*, holder, 0x1C);
    if (h1c) {
        n = FLD(s32, h1c, 8);
    }
    for (s32 k = n - 1; k >= 0; k--) {
        void* out = 0;
        fn_8011302C(&out, holder, k);
        if (out) {
            release(out);
        }
    }
    fn_80112E94(holder, FLD(void*, FLD(void*, item, 0x28), 8));
}

// Per-frame steer of the object at self towards its target (self+0x14). The step is
// speed (self+0xC) times dt in seconds. Updates self+0x24 and self+0x10.
static inline void steer(char* self, s32 dt) {
    f32 step = FLD(f32, self, 0xC) * (lbl_1_rodata_16058 * (f32)dt);
    f32 d[3];
    d[0] = FLD(f32, self, 0x14);
    d[1] = FLD(f32, self, 0x18);
    d[2] = FLD(f32, self, 0x1C);
    f32* pos = (f32*)TCALL(FnRetPtr, self, 4, 0x10)(self);
    d[0] = d[0] - pos[0];
    d[1] = d[1] - pos[1];
    d[2] = d[2] - pos[2];
    f32 d2 = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
    f32 len = sqrtf(d2);
    f32 inv = lbl_1_rodata_16054 / len;
    d[0] = d[0] * inv;
    d[1] = d[1] * inv;
    d[2] = d[2] * inv;
    if (len <= step) {
        // The target is within one step: snap to it and stop.
        FLD(u8, self, 0x24) = 1;
        TCALL(FnObjPtr, self, 4, 0xC)(self, self + 0x14);
        FLD(u8, self, 0x24) = 0;
        FLD(u8, self, 0x10) = 0;
    } else {
        FLD(u8, self, 0x24) = 1;
        f32 v[3];
        v[0] = d[0] * step;
        v[1] = d[1] * step;
        v[2] = d[2] * step;
        f32* p2 = (f32*)TCALL(FnRetPtr, self, 4, 0x10)(self);
        v[0] = v[0] + p2[0];
        v[1] = v[1] + p2[1];
        v[2] = v[2] + p2[2];
        TCALL(FnObjPtr, self, 4, 0xC)(self, v);
        FLD(u8, self, 0x24) = 0;
    }
}

// Ticks the countdown at self+8; reaching zero arms the steer flag at self+0x10.
static inline void tick_timer(char* self, s32 dt) {
    if (FLD(s32, self, 8) > 0) {
        FLD(s32, self, 8) = FLD(s32, self, 8) - dt;
        if (FLD(s32, self, 8) <= 0) {
            FLD(u8, self, 0x10) = 1;
            FLD(s32, self, 8) = 0;
        }
    }
}

extern "C" void fn_1_11DA70(char* self) {
    if (FLD(s32, self, 0xB8) > 0) {
        FLD(s32, self, 0xB8)--;
        fn_1_11DAA8(self);
    }
}

extern "C" void fn_1_11DAA8(char* self) {
    char* data = lbl_1_data_16DB0;
    void* r29 = fn_1_9F9C(data + 0x120, data + 0x184);
    for (s32 i = 0; i < FLD(s32, self, 0xB0); i++) {
        char text[0x20];
        char label[0x80];
        fn_1_13A2DC(text, 0x20, data + 0x194, r29, FLD(s32, self, 0xB8) + 1 + i);
        void* item = FLD(void*, self, 0x60 + i * 4);
        set_label_text(item, text, label);
        fn_1_1E4284(FLD(void*, item, 0x28), text, 0, lbl_1_rodata_16054);
        fn_8005BAB8(FLD(void*, FLD(void*, item, 0x2C), 0x20), 0);
        reset_item_lists(item);

        char text2[0x20];
        fn_1_13A2DC(text2, 0x20, data + 0x19C, FLD(s32, self, 0x20) + 1, FLD(s32, self, 0xB8) + 1 + i);
        char* s = fn_1_4B4AC(text2, 0);
        void* item2 = FLD(void*, self, 0x84 + i * 4);
        set_label_text(item2, s, label);
        fn_1_1E4284(FLD(void*, item2, 0x28), s, 0, lbl_1_rodata_16054);
        fn_8005BAB8(FLD(void*, FLD(void*, item2, 0x2C), 0x20), 0);
        reset_item_lists(item2);
    }
}

extern "C" void fn_1_11DE68(char* self) {
    if (FLD(s32, self, 0xB8) + 3 < FLD(s32, self, 0xB4)) {
        FLD(s32, self, 0xB8)++;
        fn_1_11DAA8(self);
    }
}

extern "C" void fn_1_11D5F0(char* self, s32 dt) {
    fn_1_11A810(self, dt);
    for (s32 i = 0; i < 9; i++) {
        void* a = FLD(void*, self, 0x60 + i * 4);
        if (a) {
            TCALL(FnObjInt, a, 4, 0x18)(a, dt);
        }
        void* b = FLD(void*, self, 0x84 + i * 4);
        TCALL(FnObjInt, b, 4, 0x18)(b, dt);
    }
    void* w = FLD(void*, self, 0xA8);
    if (w) {
        TCALL(FnObjInt, w, 4, 0x18)(w, dt);
    }

    void* A = FLD(void*, self, 0xC8);
    if (A) {
        s32 flag = FLD(s32, self, 0xB8) > 0;
        f32 ext[4];
        fill_ext(ext, flag);
        accumulate_extents(A, ext);
        FLD(u8, A, 0x50) = (u8)flag;
        TCALL(FnObjInt, A, 4, 0x18)(A, dt);
    }

    void* B = FLD(void*, self, 0xCC);
    if (B) {
        s32 flag = FLD(s32, self, 0xB8) + 3 < FLD(s32, self, 0xB4);
        f32 ext[4];
        fill_ext(ext, flag);
        accumulate_extents(B, ext);
        FLD(u8, B, 0x50) = (u8)flag;
        TCALL(FnObjInt, B, 4, 0x18)(B, dt);
    }

    s32 cnt = FLD(s32, self, 0xB4);
    if (cnt > FLD(s32, self, 0xB0)) {
        void* p = fn_1_20900(lbl_1_bss_7178, FLD(s32, self, 0xBC));
        s32 v = VCALL(FnObjIntS32, p, 0x34)(p, 0xC);
        if (v > 0) {
            fn_1_11DE68(self);
        } else {
            p = fn_1_20900(lbl_1_bss_7178, FLD(s32, self, 0xBC));
            v = VCALL(FnObjIntS32, p, 0x34)(p, 0xB);
            if (v > 0) {
                fn_1_11DA70(self);
            }
        }
    }
}

extern "C" void fn_1_11DEA8(char* self, s32 dt) {
    tick_timer(self, dt);
    if (FLD(u8, self, 0x10) != 0) {
        steer(self, dt);
    }

    switch (FLD(s32, self, 0x4C)) {
    case 0:
        fn_800A7450((char*)FLD(void*, self, 0x48) + 0x20, lbl_1_rodata_16018, lbl_1_rodata_16018,
                    lbl_1_rodata_16098);
        break;
    case 1:
        fn_800A7450((char*)FLD(void*, self, 0x48) + 0x20, lbl_1_rodata_16018, lbl_1_rodata_16018,
                    lbl_1_rodata_16088);
        break;
    case 2:
        fn_800A7450((char*)FLD(void*, self, 0x48) + 0x20, lbl_1_rodata_16018, lbl_1_rodata_16018,
                    lbl_1_rodata_1609C);
        break;
    case 3:
        fn_800A7450((char*)FLD(void*, self, 0x48) + 0x20, lbl_1_rodata_16018, lbl_1_rodata_16018,
                    lbl_1_rodata_16018);
        break;
    }

    if (FLD(u8, self, 0x50) != 0) {
        if (!(FLD(f32, self, 0x54) <= FLD(f32, self, 0x5C))) {
            FLD(f32, self, 0x54) = FLD(f32, self, 0x5C);
        }
        if (!(FLD(f32, self, 0x54) >= FLD(f32, self, 0x60))) {
            FLD(f32, self, 0x54) = FLD(f32, self, 0x60);
        }
        f32 dts = lbl_1_rodata_16058 * (f32)dt;
        if (FLD(u8, self, 0x51) != 0) {
            FLD(f32, self, 0x54) = FLD(f32, self, 0x54) + FLD(f32, self, 0x58) * dts;
            if (FLD(f32, self, 0x54) >= FLD(f32, self, 0x5C)) {
                FLD(f32, self, 0x54) = FLD(f32, self, 0x5C);
                FLD(u8, self, 0x51) = 0;
            }
        } else {
            FLD(f32, self, 0x54) = FLD(f32, self, 0x54) - FLD(f32, self, 0x58) * dts;
            if (FLD(f32, self, 0x54) <= FLD(f32, self, 0x60)) {
                FLD(f32, self, 0x54) = FLD(f32, self, 0x60);
                FLD(u8, self, 0x51) = 1;
            }
        }
        f32 tri[3];
        tri[0] = FLD(f32, self, 0x54);
        tri[1] = FLD(f32, self, 0x54);
        tri[2] = lbl_1_rodata_16018;
        fn_800A70F4((char*)FLD(void*, self, 0x48) + 0x20, tri);
    } else {
        FLD(f32, self, 0x54) = lbl_1_rodata_16054;
    }
}

extern "C" void fn_1_11E324(char* self, s32 dt) {
    char* data = lbl_1_data_16DB0;
    tick_timer(self, dt);
    if (FLD(u8, self, 0x10) != 0) {
        steer(self, dt);
    }

    void* o58 = FLD(void*, self, 0x58);
    if (o58) {
        TCALL(FnObjInt, o58, 4, 0x18)(o58, dt);
    }

    if (FLD(u8, self, 0x5C) != 0 && FLD(void*, self, 0x58) == 0) {
        s32 go;
        if (FLD(u8, self, 0x10) != 0) {
            go = FLD(u8, self, 0x5D) != 0;
        } else {
            go = FLD(s32, self, 8) <= 0 || FLD(u8, self, 0x5D) != 0;
        }
        if (go) {
            char text[0x20];
            void* a = fn_1_837C0(lbl_1_bss_1ED2C, FLD(s32, self, 0x60));
            fn_1_13A2DC(text, 0x20, data + 0x1AC, a);
            FLD(void*, self, 0x58) = fn_1_11C7B0(FLD(void*, self, 0), text, data + 0x138);
            TCALL(FnObjPtr, self, 4, 0xC)(self, self + 0x30);
            void* n58 = FLD(void*, self, 0x58);
            void* r = TCALL(FnRetPtr, n58, 4, 0x14)(n58);
            fn_80112E94(FLD(void*, self, 0x48), r);
            FLD(u8, self, 0x7D) = 1;
            FLD(f32, self, 0x80) = lbl_1_rodata_16018;
            f32 v[4];
            v[0] = lbl_1_rodata_160A0;
            v[1] = lbl_1_rodata_160A4;
            v[2] = lbl_1_rodata_16018;
            v[3] = lbl_1_rodata_16054;
            fn_1_119E30(FLD(void*, self, 0x54), v);
        }
    }

    if (FLD(u8, self, 0x7D) != 0 && FLD(void*, self, 0x58) != 0) {
        f32 dts = lbl_1_rodata_16058 * (f32)dt;
        FLD(f32, self, 0x80) = lbl_1_rodata_16008 * dts + FLD(f32, self, 0x80);
        if (FLD(f32, self, 0x80) >= lbl_1_rodata_16054) {
            FLD(u8, self, 0x7D) = 0;
            FLD(f32, self, 0x80) = lbl_1_rodata_16054;
        }
        f32 v[4];
        v[0] = lbl_1_rodata_16054;
        v[1] = lbl_1_rodata_16054;
        v[2] = lbl_1_rodata_16054;
        v[3] = FLD(f32, self, 0x80);
        fn_1_119E30(FLD(void*, self, 0x58), v);
    }

    if (FLD(u8, self, 0x5D) != 0 && FLD(u8, self, 0x10) == 0 && FLD(s32, self, 8) <= 0) {
        s32 mode60 = FLD(s32, self, 0x60);
        char t100[0x40];
        fn_1_13A2DC(t100, 0x40, data + 0x1B0, mode60 + 1);
        char* r25 = fn_1_4B4AC(t100, 0);
        char* r26 = 0;
        void* found = fn_1_1B18D4(r25);
        char name[0x80];
        char b280[0x80];
        char b300[0x80];
        char b380[0x80];
        if (found) {
            r26 = r25;
        } else {
            fn_1_13A368(name, r25, 0x80);
            char* dot = strrchr(name, '.');
            if (dot) {
                *dot = 0;
            }
            fn_1_13A2DC(b280, 0x80, data + 0xF8, name, data + 0x100);
            fn_1_13A2DC(b300, 0x80, data + 0xF8, name, data + 0x104);
            found = fn_1_1B18D4(b280);
            if (found) {
                r26 = b280;
            } else {
                found = fn_1_1B18D4(b300);
                if (found) {
                    r26 = b300;
                }
            }
        }
        if (found) {
            VCALL(FnObjPtr, FLD(void*, self, 0x3C), 0x78)(FLD(void*, self, 0x3C), FLD(void*, found, 0xC));
        } else {
            void* out = 0;
            fn_1_E96E8(&out, lbl_1_bss_3B46C, r25);
            if (out) {
                release(out);
            }
            VCALL(FnObjPtr, FLD(void*, self, 0x3C), 0x78)(FLD(void*, self, 0x3C), out);
            r26 = r25;
        }

        char* sep = strrchr(r26, 0x5C);
        if (!sep) {
            sep = strrchr(r26, 0x2F);
        }
        if (sep) {
            fn_1_13A2DC(b380, 0x80, data + 0x108, sep + 1);
            r26 = b380;
        }
        void* img = fn_1_1B196C(r26);
        f32 uv0[2];
        f32 uv1[2];
        if (img) {
            uv0[0] = FLD(f32, img, 0);
            uv0[1] = FLD(f32, img, 0xC);
            uv1[0] = FLD(f32, img, 8);
            uv1[1] = FLD(f32, img, 4);
        } else {
            uv0[0] = lbl_1_rodata_16018;
            uv0[1] = lbl_1_rodata_16054;
            uv1[0] = lbl_1_rodata_16054;
            uv1[1] = lbl_1_rodata_16018;
        }
        fn_8014E830(FLD(void*, self, 0x28), uv0, uv1);

        char t140[0x40];
        fn_1_13A2DC(t140, 0x40, data + 0x1B0, mode60 + 1);
        char* r25b = fn_1_4B4AC(t140, 0);
        s32 mode;
        if (strstr(r25b, data + 0x1C4) ||
                   strstr(r25b, data + 0x1CC) ||
                   strstr(r25b, data + 0x1D4) ||
                   strstr(r25b, data + 0x1DC)) {
            mode = 2;
        } else if (strstr(r25b, data + 0x1E8) ||
                   strstr(r25b, data + 0x1F0) ||
                   strstr(r25b, data + 0x1FC) ||
                   strstr(r25b, data + 0x204)) {
            mode = 1;
        } else if (strstr(r25b, data + 0x20C) ||
                   strstr(r25b, data + 0x218) ||
                   strstr(r25b, data + 0x220) ||
                   strstr(r25b, data + 0x228)) {
            mode = 3;
        } else if (strstr(r25b, data + 0x234) ||
                   strstr(r25b, data + 0x238) ||
                   strstr(r25b, data + 0x23C) ||
                   strstr(r25b, data + 0x244)) {
            mode = 4;
        } else {
            mode = 5;
        }
        FLD(s32, self, 0x74) = mode;

        f32* e1 = (f32*)fn_1_E82DC(lbl_1_bss_3AEC0, FLD(s32, self, 0x74), -1);
        f32 acc[4];
        acc[0] = e1[0];
        acc[1] = e1[1];
        acc[2] = e1[2];
        acc[3] = e1[3];
        accumulate_extents(FLD(void*, self, 0x70), acc);

        s32 v60 = FLD(s32, self, 0x60);
        s32 k = (v60 < 4) ? (3 - v60) : (v60 - 4);
        TCALL(FnSelfIntPtrF, self, 4, 0x1C)(self, k * 500 + 1500, self + 0x64, lbl_1_rodata_160A8);

        FLD(u8, self, 0x5D) = 0;
        char b140[0x40];
        fn_1_13A2DC(b140, 0x40, data + 0x250, FLD(s32, (char*)FLD(void*, self, 0x50) + v60 * 4, 8));
        void* o58b = FLD(void*, self, 0x58);
        char b180[0x80];
        set_label_text(o58b, b140, b180);
        fn_1_1E4284(FLD(void*, o58b, 0x28), b140, 0, lbl_1_rodata_16054);
        fn_8005BAB8(FLD(void*, FLD(void*, o58b, 0x2C), 0x20), 0);
        reset_item_lists(o58b);
    }

    s32 mode = FLD(s32, self, 0x74);
    f32* a1 = (f32*)fn_1_E82DC(lbl_1_bss_3AEC0, mode, -1);
    f32 v50[4];
    v50[0] = a1[0];
    v50[1] = a1[1];
    v50[2] = a1[2];
    v50[3] = a1[3];
    f32 sc = *(f32*)(data + 0xD8);
    f32* a2 = (f32*)fn_1_E82DC(lbl_1_bss_3AEC0, mode, -1);
    f32 v40[4];
    v40[0] = a2[0] * sc;
    v40[1] = a2[1] * sc;
    v40[2] = a2[2] * sc;
    v40[3] = a2[3] * sc;

    if (FLD(u8, self, 0x7C) != 0) {
        FLD(f32, self, 0x78) = FLD(f32, self, 0x78) + lbl_1_rodata_16058 * (f32)dt;
        if (FLD(f32, self, 0x78) >= lbl_1_rodata_16054) {
            FLD(u8, self, 0x7C) = 0;
            FLD(f32, self, 0x78) = lbl_1_rodata_16054;
        }
    } else {
        FLD(f32, self, 0x78) = FLD(f32, self, 0x78) - lbl_1_rodata_16058 * (f32)dt;
        if (FLD(f32, self, 0x78) <= lbl_1_rodata_16018) {
            FLD(u8, self, 0x7C) = 1;
            FLD(f32, self, 0x78) = lbl_1_rodata_16018;
        }
    }
    f32 out90[4];
    fn_800AE710(out90, v50, v40, FLD(f32, self, 0x78));
    void* o70 = FLD(void*, self, 0x70);
    accumulate_extents(o70, out90);
    TCALL(FnObjInt, o70, 4, 0x18)(o70, dt);
}

extern "C" void fn_1_11F07C(char* self, f32* arg) {
    f32 d[3];
    d[0] = arg[0] - FLD(f32, self, 0x30);
    d[1] = arg[1] - FLD(f32, self, 0x34);
    d[2] = arg[2] - FLD(f32, self, 0x38);
    FLD(f32, self, 0x30) = arg[0];
    FLD(f32, self, 0x34) = arg[1];
    FLD(f32, self, 0x38) = arg[2];

    f32 mat[16];
    fn_800A66FC(mat);
    fn_800A6EE0(mat, d);
    void* node = FLD(void*, FLD(void*, self, 0x28), 8);
    void* list = FLD(void*, node, 0x20);
    s32 count = FLD(s32, list, 8);
    for (s32 i = 0; i < count; i++) {
        void* item = *(void**)((char*)FLD(void*, list, 0x10) + i * 4);
        VCALL(FnObjPtr, item, 0x78)(item, mat);
    }

    f32 p[3];
    p[0] = arg[0] + FLD(f32, FLD(void*, self, 0x4C), 0x1C);
    p[1] = arg[1];
    p[2] = arg[2];
    void* o54 = FLD(void*, self, 0x54);
    TCALL(FnObjPtr, o54, 4, 0xC)(o54, p);

    void* o58 = FLD(void*, self, 0x58);
    if (o58) {
        f32* pp = (f32*)TCALL(FnRetPtr, self, 4, 0x10)(self);
        void* o4c = FLD(void*, self, 0x4C);
        f32 q[3];
        q[0] = pp[0] + FLD(f32, o4c, 0x3B8);
        q[1] = pp[1] + FLD(f32, o4c, 0x3BC);
        q[2] = pp[2] + FLD(f32, o4c, 0x3C0);
        TCALL(FnObjPtr, o58, 4, 0xC)(o58, q);
    }

    void* o70 = FLD(void*, self, 0x70);
    void* o4c2 = FLD(void*, self, 0x4C);
    f32 a0 = FLD(f32, o4c2, 0);
    f32 e[3];
    e[0] = arg[0] - lbl_1_rodata_16008 * (FLD(f32, o70, 0x40) - a0);
    e[1] = arg[1] - lbl_1_rodata_16008 * (FLD(f32, o70, 0x44) - a0);
    e[2] = arg[2];
    TCALL(FnObjPtr, o70, 4, 0xC)(o70, e);
}
