// REL unit fn_1_132C8..fn_1_13E8C (.text 0x132C8..0x13EA0).
// Name/texture table loader (fn_1_132C8..fn_1_13684) and a 4-viewport
// camera/HUD set (fn_1_13754..fn_1_13E8C). Names are placeholders; offsets and
// call targets are from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef float f32;

#define P(p, o) (*(void**)((char*)(p) + (o)))
#define I(p, o) (*(s32*)((char*)(p) + (o)))
#define U8(p, o) (*(u8*)((char*)(p) + (o)))
#define F(p, o) (*(f32*)((char*)(p) + (o)))

extern "C" {
void* fn_8005BF04(void* file, s32 key, const char* name);
u8 fn_8005A5AC(void* obj, s32 type);
void fn_800590E4(void* obj);
void* memset(void*, int, unsigned);
char* strncpy(char*, const char*, unsigned);
s32 fn_1_8D54(void);
void* fn_1_8D8C(s32 size);
void fn_1_8E10(void* p);
void* fn_1_8E94(void*);
void* fn_1_136A10(void* pools, s32 idx);
void* fn_1_13EA0(void* p);
void* fn_1_10BB0(void* a, s32 i);
void* fn_1_10B98(void* a, s32 i);
void fn_800A7A00(void* out, f32, f32, f32, f32, f32);
void fn_1_21A8AC(void* out, f32, f32, f32, f32, f32);
void fn_80007024(void* arr, void* ctor, void* dtor, s32 size, s32 count);
void fn_80006FAC(void* arr, void* dtor, s32 size, s32 count);
void fn_80006E00(void* p);
void fn_1_141B4(void);
void fn_1_141F8(void);
void fn_1_14290(void* v, void* alloc);
void fn_1_14298(void* v);
void fn_1_144D0(void* v);
void fn_1_14548(void* v, s32 i);
void fn_1_147A4(void* v, s32 mode);
void* fn_1_147AC(void* v, s32* p, s32 n);
void fn_1_14B30(void* v, void* alloc);
void fn_1_14B78(void* v, s32 flag);
void fn_1_14C38(void* v);
void fn_1_164F8(void*);
void* fn_1_2011C(void* alloc, void* obj);
void fn_1_20180(void* o, s32 v);
u8 fn_1_20350(void* o);
void fn_1_1D350(void* track, void* o);
void fn_1_13D38(void* self, s32 mode);
void fn_1_13AD8(void* self, s32 mode);
void fn_1_13B8C(void* self, s32 idx, s32 mode, f32 fov);
void* fn_1_13E8C(void* self, s32 i);

extern const char lbl_1_data_2230[];
extern const char lbl_1_data_2238[];
extern const f32 lbl_1_data_2248;
extern const f32 lbl_1_rodata_13DD0;
extern const f32 lbl_1_rodata_13DD4;
extern const f32 lbl_1_rodata_13DD8;
extern const f32 lbl_1_rodata_13DDC;
extern const f32 lbl_1_rodata_13DE0;
extern const f32 lbl_1_rodata_13DE4;
extern f32 lbl_1_bss_460C;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_730;
extern s32 lbl_802336B8;
extern s32 lbl_802336C4;
extern s32 lbl_80239730;
}

static inline void addRef(void* o) {
    if (o != 0) I(o, 4) = I(o, 4) + 1;
}
static inline void release(void* o) {
    if (o != 0) {
        I(o, 4) = I(o, 4) - 1;
        if ((I(o, 4) & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

typedef void* (*AllocFn)(void*, s32);
typedef void (*FreeFn)(void*, void*);
typedef void (*TickFn)(void*, void*, void*);

static inline void* poolAlloc(s32 size) {
    void* h = fn_1_136A10(P(lbl_1_bss_730, 0x54), fn_1_8D54());
    return ((AllocFn)(*(void***)h)[0x1C / 4])(h, size);
}

struct Ref {
    void* p;
    Ref(void* o) : p(o) { addRef(o); }
    ~Ref() { release(p); }
};

static inline void* lookup(void* file, const char* name, const s32& chk) {
    void* o = fn_8005BF04(file, lbl_802336C4, name);
    if (o != 0 && fn_8005A5AC(o, chk) != 0) return o;
    return 0;
}

extern "C" void* fn_1_132C8(void* self, void* file) {
    s32 i, off4, off28;
    I(self, 8) = 0x54444943;
    Ref names(lookup(file, lbl_1_data_2230, lbl_802336B8));
    Ref tex(lookup(file, lbl_1_data_2238, lbl_80239730));
    I(self, 0x10) = I(P(tex.p, 0x14), 8);
    if (I(self, 0x10) > 0) {
        P(self, 0xC) = poolAlloc(I(self, 0x10) * 0x28);
        memset(P(self, 0xC), 0, I(self, 0x10) * 0x28);
    } else {
        P(self, 0xC) = 0;
    }
    off28 = 0;
    off4 = 0;
    for (i = 0; i < I(self, 0x10); i++) {
        char* base = (char*)P(self, 0xC);
        void* t = ((void**)P(P(tex.p, 0x14), 0x10))[off4 / 4];
        addRef(t);
        release(*(void**)(base + off28));
        *(void**)(base + off28) = t;
        ((char*)P(self, 0xC))[off28 + 0x24] = 0;
        strncpy((char*)P(self, 0xC) + off28 + 4, (char*)P(((void**)P(P(names.p, 0x14), 0x10))[off4 / 4], 8), 0x20);
        off28 += 0x28;
        off4 += 4;
    }
    return self;
}

extern "C" void* fn_1_13538(void* file) {
    void* r = fn_1_8D8C(0x14);
    if (r != 0) r = fn_1_132C8(r, file);
    release(file);
    return r;
}

extern "C" void fn_1_135B0(void* self) {
    if (self != 0) {
        if (I(self, 0x10) > 0) {
            s32 i, off = 0;
            for (i = 0; i < I(self, 0x10); i++) {
                char* base = (char*)P(self, 0xC);
                release(*(void**)(base + off));
                *(void**)(base + off) = 0;
                off += 0x28;
            }
            {
                void* h = fn_1_136A10(P(lbl_1_bss_730, 0x54), fn_1_8D54());
                ((FreeFn)(*(void***)h)[0x2C / 4])(h, P(self, 0xC));
            }
            P(self, 0xC) = 0;
            I(self, 0x10) = 0;
        }
        fn_1_8E10(self);
    }
}

extern "C" s32 fn_1_13684(void* self) {
    void* o = fn_1_8E94(self);
    if (o != 0) return I(o, 0x10);
    return -1;
}

extern "C" s32 fn_1_136B8(void* self, s32 idx, void** outTex, void** outName) {
    void* o = fn_1_8E94(self);
    if (o != 0) {
        s32 r;
        if (idx >= 0 && idx < I(o, 0x10)) {
            s32 off = idx * 0x28;
            r = 1;
            ((char*)P(o, 0xC))[off + 0x24] = 1;
            *outTex = *(void**)((char*)P(o, 0xC) + off);
            *outName = (char*)P(o, 0xC) + off + 4;
        } else {
            r = 0;
        }
        return r;
    }
    return 0;
}

extern "C" void* fn_1_13754(void* self, void* alloc) {
    s32 i, off;
    void* a;
    void* r;
    P(self, 0) = alloc;
    fn_80007024((char*)self + 8, (void*)fn_1_141B4, (void*)fn_1_141F8, 0x3C, 4);
    fn_1_14B30((char*)self + 0xF8, alloc);
    P(self, 0x244) = 0;
    I(self, 4) = 0;
    I(self, 0x240) = 0;
    fn_1_14C38((char*)self + 0xF8);
    off = 0;
    for (i = 0; i < 4; i++) {
        fn_1_14290((char*)self + off + 8, P(self, 0));
        off += 0x3C;
    }
    a = P(self, 0);
    r = ((AllocFn)(*(void***)a)[0x1C / 4])(a, 0x10);
    if (r != 0) r = fn_1_2011C(r, a);
    P(self, 0x244) = r;
    return self;
}

extern "C" void* fn_1_13830(void* self, s16 flags) {
    if (self != 0) {
        void* o = P(self, 0x244);
        fn_1_20180(o, -1);
        ((FreeFn)(*(void***)*(void**)o)[0x2C / 4])(*(void**)o, o);
        fn_1_14B78((char*)self + 0xF8, -1);
        fn_80006FAC((char*)self + 8, (void*)fn_1_141F8, 0x3C, 4);
        if (flags > 0) fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_138C8(void* self) {
    s32 i, off = 0, n, mode;
    void* cfg;
    for (i = 0; i < 4; i++) {
        void* v = (char*)self + off + 8;
        fn_1_14298(v);
        fn_1_144D0(v);
        off += 0x3C;
    }
    fn_1_13AD8(self, 1);
    n = I(lbl_1_bss_28B0, 0x4C);
    fn_1_13D38(self, n);
    cfg = lbl_1_bss_28B0;
    if (U8(cfg, 0x8C) != 0 || I(cfg, 0x180) == 5 || I(cfg, 0x180) == 7 ||
        (I(cfg, 0x180) == 0 && I(cfg, 0x184) == 0)) {
        mode = 1;
    } else {
        mode = 4;
    }
    for (i = 0; i < n; i++) {
        void* v = fn_1_13E8C(self, i);
        fn_1_14548(v, i);
        fn_1_147A4(v, mode);
    }
}

extern "C" void fn_1_139D4(void* self) {
    s32 m;
    if (fn_1_20350(P(self, 0x244)) != 0) {
        m = 4;
        fn_1_147A4((char*)self + 8, 4);
        fn_1_1D350(fn_1_147AC((char*)self + 8, &m, 1), P(self, 0x244));
    } else {
        fn_1_147A4((char*)self + 8, 1);
    }
    fn_1_13AD8(self, 1);
}

extern "C" void fn_1_13A54(void* self) {
    s32 m = 1, i, off = 0;
    for (i = 0; i < 4; i++) {
        void* v = (char*)self + off + 8;
        fn_1_147A4(v, m);
        fn_1_164F8(fn_1_147AC(v, &m, 1));
        off += 0x3C;
    }
    fn_1_13AD8(self, I(self, 4));
}

extern "C" void fn_1_13AD8(void* self, s32 mode) {
    void* cam = P(fn_1_13EA0(self), 0x140);
    s32 i;
    for (i = 0; i < 4; i++) fn_1_13B8C(self, i, mode, F(cam, 8));
}

extern "C" void fn_1_13B38(void* self, s32 idx) {
    void* cam = P(fn_1_13EA0(self), 0x140);
    fn_1_13B8C(self, idx, -1, F(cam, 8));
}

extern "C" void fn_1_13B8C(void* self, s32 idx, s32 mode, f32 fov) {
    void* cam = P(fn_1_13EA0(self), 0x140);
    f32 aspect;
    void* m;
    if (mode == -1) mode = I(self, 4);
    aspect = F(cam, 0xC) * lbl_1_bss_460C;
    if (mode == 2) aspect *= lbl_1_rodata_13DD0;
    m = fn_1_10BB0(lbl_1_bss_4604, idx);
    fn_800A7A00(m, lbl_1_rodata_13DD4 * (fov * lbl_1_bss_460C), lbl_1_rodata_13DD8, aspect, F(cam, 0x10),
                F(cam, 0x14) * lbl_1_data_2248);
    fn_1_21A8AC(m, fov * lbl_1_bss_460C, lbl_1_rodata_13DDC, aspect, lbl_1_rodata_13DE0, lbl_1_rodata_13DE4);
}

extern "C" void fn_1_13CA0(void* self) {
    s32 i, off = 0;
    for (i = 0; i < I(self, 4); i++) {
        void* a = lbl_1_bss_4604;
        void* p = fn_1_10BB0(a, i);
        void* q = fn_1_10B98(a, i);
        void* v = (char*)self + off + 8;
        ((TickFn)(*(void***)*(void**)v)[8 / 4])(v, q, p);
        off += 0x3C;
    }
}

extern "C" void fn_1_13D38(void* self, s32 mode) {
    s32 i;
    void* cam;
    I(self, 4) = mode;
    cam = P(fn_1_13EA0(self), 0x140);
    for (i = 0; i < 4; i++) fn_1_13B8C(self, i, mode, F(cam, 8));
}

extern "C" void* fn_1_13E8C(void* self, s32 i) {
    return (char*)self + i * 0x3C + 8;
}
