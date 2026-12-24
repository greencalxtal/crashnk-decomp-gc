// REL unit .text 0x75ED8..0x768DC (auto/tu_075ed8, AI difficulty).
//
// fn_1_75ED8 (self): reads the AI tuning table through the reader from
// fn_1_6EE4 (global at lbl_1_bss_E78, name from fn_1_76AE8) into the object
// (rows 0x9E..0xD5 of the reader, columns 2..0x28, with the 20 blocks at
// self+0x4C.. stepping by 0x20/0x24/0x50/0x58), squares three entries, closes
// the reader and sets the ready flag at +8 after the 0x767A0 fills.
// fn_1_76258 (self, p, flag): scores candidate p against the object and
// returns the index 0..0x13 (or 4 / 0x10 when the score is low).
// fn_1_767A0 (self, k): stores 0.0 at self+4k+0x1C84.
// fn_1_767B8 (self, key): walks the list in lbl_1_bss_967C and returns the bit
// mask of matching entries.
//
// Retail constants: lbl_1_rodata_148F8 = 1.0, lbl_1_rodata_148FC = 0.0,
// lbl_1_rodata_14900 = 20.0, lbl_1_rodata_14904 = 0.99,
// lbl_1_rodata_14908 = 5e-7.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct AiIter {          // 16 bytes, returned through a hidden pointer
    void* list;          // 0x0
    void* node;          // 0x4
    u32 filter;          // 0x8
    u8 kind;             // 0xC
};

struct AiRef {           // NodeRef: first word is the list position
    void* first;
    void* second;
};

template <class T>
inline T& fld(void* p, s32 off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

extern "C" {
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_1E0A4;
extern const f32 lbl_1_rodata_148F8;
extern const f32 lbl_1_rodata_148FC;
extern const f32 lbl_1_rodata_14900;
extern const f32 lbl_1_rodata_14904;
extern const f32 lbl_1_rodata_14908;

char* fn_1_76AE8();
void* fn_1_6EE4(void* g, char* name);
f32 fn_1_1798B0(void* reader, s32 row, s32 col);
void fn_1_179630(void* reader, s32 flags);
s32 fn_1_75AC4();
s32 fn_1_75BA4();
void fn_1_767A0(void* self, s32 k);
u32 fn_1_767B8(void* self, void* key);
u32 fn_1_768DC(void* self, void* p);
void fn_1_768E8(void* self, void* p, s32* a, s32* b);
AiIter fn_1_2D79C(void* manager, s32 a, s32 b);
AiRef fn_1_2B4A0(void* list);
s32 fn_1_57474(void* p);
f32 fn_1_5754C(void* p);
s32 fn_1_57B34(void* p, s32 k);
f32 fn_1_57EC4(void* p, s32 k);
s32 fn_1_275A0(void* mgr);
f32 fn_1_7C768(void* v);

void fn_1_75ED8(void* self) {
    void* reader = fn_1_6EE4(lbl_1_bss_E78, fn_1_76AE8());
    fld<u8>(self, 9) = 1;
    s32 r17 = fn_1_75AC4();
    if (r17 < 0) fld<u8>(self, 9) = 0;
    s32 r3v = fn_1_75BA4();
    if (r3v < 0) fld<u8>(self, 9) = 0;
    s32 r21 = r3v + 0x24;
    s32 r20 = r17 + 0xB;

    for (s32 j = 0; j < 20; j++) {
        s32 col = 0x28 - 2 * j;          // reader column
        s32 r23 = 0x4C - 4 * j;
        s32 r24 = 0x260 - 0x20 * j;
        s32 r25 = 0x5F0 - 0x50 * j;
        s32 r26 = 0x688 - 0x58 * j;
        s32 r27 = 0x2AC - 0x24 * j;

        f32 f31 = fn_1_1798B0(reader, r21, col);
        fld<f32>(self, r23 + 0x10) = fn_1_1798B0(reader, r20, col) * f31;

        for (s32 m = 0; m < 8; m++)
            fld<f32>(self, r24 + 0x60 + 4 * m) = fn_1_1798B0(reader, 0x38 + m, col);
        for (s32 m = 0; m < 20; m++)
            fld<f32>(self, r25 + 0x2E0 + 4 * m) = fn_1_1798B0(reader, 0x47 + m, col);
        for (s32 m = 0; m < 20; m++)
            fld<f32>(self, r25 + 0x920 + 4 * m) = fn_1_1798B0(reader, 0x65 + m, col);
        for (s32 m = 0; m < 22; m++)
            fld<f32>(self, r26 + 0xF60 + 4 * m) = fn_1_1798B0(reader, 0x83 + m, col);
        for (s32 m = 0; m < 9; m++)
            fld<f32>(self, r27 + 0x1644 + 4 * m) = fn_1_1798B0(reader, 0xA1 + m, col);
        for (s32 m = 0; m < 9; m++)
            fld<f32>(self, r27 + 0x1918 + 4 * m) = fn_1_1798B0(reader, 0xB5 + m, col);

        fld<f32>(self, r23 + 0x1BE8) = fn_1_1798B0(reader, 0xC9, col);
        fld<f32>(self, r23 + 0x1C38) = fn_1_1798B0(reader, 0xCA, col);
        fld<f32>(self, r23 + 0x1CDC) = fn_1_1798B0(reader, 0xD3, col);
        fld<f32>(self, r23 + 0x1D2C) = fn_1_1798B0(reader, 0xD4, col);
        fld<f32>(self, r23 + 0x1D7C) = fn_1_1798B0(reader, 0xD5, col);
    }

    f32 v;
    v = fn_1_1798B0(reader, 0x9E, 0);
    fld<f32>(self, 0x1640) = v * v;
    v = fn_1_1798B0(reader, 0xB2, 0);
    fld<f32>(self, 0x1914) = v * v;
    v = fn_1_1798B0(reader, 0xD0, 0);
    fld<f32>(self, 0x1CD8) = v * v;

    fn_1_179630(reader, -1);
    void* obj = *(void**)reader;
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[11])(obj, reader);

    void* g = lbl_1_bss_27C0;
    s32 st = fld<s32>(g, 0x54);
    if (st == 7 || st == 3 || st == 4) {
        for (s32 k = 1; k < 21; k++) {
            if ((fld<u32>(g, 0x80) & (1u << k)) == 0) fn_1_767A0(self, k);
        }
    }
    fld<u8>(self, 8) = 1;
}

s32 fn_1_76258(void* self, void* p, s32 flag) {
    if (fld<u8>(self, 9) == 0) return 0;

    void* g = lbl_1_bss_27C0;
    s32 st = fld<s32>(g, 0x54);
    s32 r26 = (st == 0 && fld<s32>(g, 0x58) == 5) ? 1 : 0;
    s32 a22 = (st == 4) ? 1 : 0;

    s32 r18;
    f32 frac;
    if (a22) {
        s32 r14 = fld<s32>(g, 0x58);
        r18 = fn_1_57B34(p, r14);
        frac = fn_1_57EC4(p, r14);
    } else if (r26) {
        r18 = 1;
        frac = fn_1_57EC4(p, 0x11);
    } else if (st == 3) {
        r18 = fn_1_57474(p);
        if (r18 != 1) {
            s32 d = fn_1_275A0(lbl_1_bss_8904) + fld<s32>(g, 0x5C);
            r18 = (r18 * 8) / d;
        }
        frac = fn_1_5754C(p);
    } else {
        r18 = fn_1_57474(p);
        frac = fn_1_5754C(p);
    }

    // ci = clamp(count - 1, 0, 7)
    s32 ci = r18 - 1;
    if (ci > 7) ci = 7;
    if (ci < 0) ci = 0;

    // frac clamped to [0, 0.99]
    f32 f2 = (frac < lbl_1_rodata_14904) ? frac : lbl_1_rodata_14904;
    f32 f1x;
    if (f2 > lbl_1_rodata_148FC) {
        f1x = (frac >= lbl_1_rodata_14904) ? lbl_1_rodata_14904 : frac;
    } else {
        f1x = lbl_1_rodata_148FC;
    }
    s32 idx0 = (s32)(lbl_1_rodata_14900 * f1x);

    u32 mask1 = fn_1_767B8(self, p);
    u32 mask2 = fn_1_768DC(self, p);
    s32 vc = 0, vb = 0;
    fn_1_768E8(self, p, &vc, &vb);

    void* other = fld<void*>(p, 0x158);
    s32 near = 0;
    if (other != 0) {
        f32 dx = fld<f32>(p, 0x14) - fld<f32>(other, 0x14);
        f32 dy = fld<f32>(p, 0x10) - fld<f32>(other, 0x10);
        f32 dz = fld<f32>(p, 0x18) - fld<f32>(other, 0x18);
        f32 d2 = dz * dz + (dy * dy + dx * dx);
        near = (d2 < fld<f32>(self, 0x1CD8)) ? 1 : 0;
    }

    s32 r20, r19;
    if ((flag & 0xFF) != 0) {
        r20 = 0x13;
        r19 = 0xE;
    } else {
        r20 = 0xD;
        r19 = 0;
    }

    f32 tmp[20];
    f32 sum = lbl_1_rodata_148FC;
    for (s32 idx = r20; idx >= r19; idx--) {
        f32 t = fld<f32>(self, 4 * idx0 + 0x50 * idx + 0x2E0) * fld<f32>(self, 4 * idx + 0x10);
        t = fld<f32>(self, 4 * idx + 0x1C88) * t;

        for (s32 bit = 19; bit >= 0; bit--) {
            if (mask1 & (1u << bit)) t = t * fld<f32>(self, 0x50 * idx + 0x920 + 4 * bit);
        }
        for (s32 bit = 21; bit >= 0; bit--) {
            if (mask2 & (1u << bit)) t = t * fld<f32>(self, 0x58 * idx + 0xF60 + 4 * bit);
        }

        if (!a22 && !r26) {
            f32 gv = fn_1_7C768(lbl_1_bss_1E0A4);
            f32 f3 = fld<f32>(self, 4 * idx + 0x1BE8);
            f32 f2b = fld<f32>(self, 4 * idx + 0x1C38) - f3;
            f32 b1 = gv * f2b + f3;
            f32 u = b1 * fld<f32>(self, 4 * ci + 0x20 * idx + 0x60);
            u = fld<f32>(self, 0x24 * idx + 4 * vc + 0x1644) * u;
            u = fld<f32>(self, 0x24 * idx + 4 * vb + 0x1918) * u;
            t = t * u;
        } else if (a22) {
            t = t * fld<f32>(self, 4 * ci + 0x20 * idx + 0x60);
        }

        if (other != 0) {
            s32 a = fn_1_57474(p);
            s32 b = fn_1_57474(other);
            if (b >= a) t = t * fld<f32>(self, 4 * idx + 0x1D2C);
            else t = t * fld<f32>(self, 4 * idx + 0x1CDC);
            if (near) t = t * fld<f32>(self, 4 * idx + 0x1D7C);
        }

        tmp[idx] = t;
        sum = sum + t;
    }

    void* obj = fld<void*>(self, 0xC);
    void** vt = *(void***)obj;
    f32 total = ((f32 (*)(void*, f32))vt[8])(obj, sum);
    if (total < lbl_1_rodata_14908) {
        return (flag & 0xFF) != 0 ? 0x10 : 4;
    }

    // search from the top index down for the first entry that makes the
    // remaining total drop below the epsilon
    s32 r6 = r20;
    if (r20 >= r19) {
        for (s32 n = r20 + 1 - r19; n > 0; n--) {
            f32 t = tmp[r6];
            if (lbl_1_rodata_148FC < t) {
                total = total - t;
                if (total < lbl_1_rodata_14908) break;
            }
            r6--;
        }
    }
    return r6 + 1;
}

void fn_1_767A0(void* self, s32 k) {
    fld<f32>(self, 4 * k + 0x1C84) = lbl_1_rodata_148FC;
}

u32 fn_1_767B8(void* self, void* key) {
    (void)self;
    // the key is the object pointer's word value (retail compares the word)
    u32 keyWord = (u32)(long)key;
    AiIter it = fn_1_2D79C(lbl_1_bss_967C, 8, 0xFF);
    void* list = it.list;
    void* node = it.node;
    u32 filter = it.filter;
    u8 kind = it.kind;
    u32 mask = 0;

    while (fn_1_2B4A0(list).first != node) {
        void* payload = fld<void*>(node, 8);
        if (fld<u32>(payload, 0x40) == keyWord) {
            u32 sh = (fld<u32>(payload, 0x3C) - 1) & 63;   // slw semantics
            if (sh < 32) mask |= 1u << sh;
        }
        node = fld<void*>(node, 0);

        while (fn_1_2B4A0(list).first != node) {
            if (filter == 0xFFFFFFFFu) break;
            void* p2 = fld<void*>(node, 8);
            if (fld<u32>(p2, 0x38) & filter) break;
            if (kind == fld<u8>(p2, 8)) break;
            node = fld<void*>(node, 0);
        }
    }
    return mask;
}
}
