// REL unit .text 0xF5C5C..0xF70B4 (HUD): the rest of the track-map widget of
// rel/equiv_f5720.cpp. Destructor, attribute setter, per-frame update and the
// lazy widget construction. Offsets: +0x5C marker, +0x60/+0x64/+0x68 bar
// images, +0x6C fade alpha, +0x74.. four colors, +0x94 marker height,
// +0x98 progress, +0xA0 text element, +0xA4 text offset.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
// HUD element: vtable pointer at +4.
struct HudElem {
    u32 unk0;
    virtual void v08();
    virtual void setAttribute(const char* name, const char* value); // +0xC
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void setVisible(bool visible); // +0x2C
};

// Engine objects: vtable pointer at +0, the slot +0x74 takes a vector on
// images and a value on render states.
struct Image {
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
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void setColor(f32* v); // +0x74
};

struct State {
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
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void setMode(s32 v);   // +0x74
    virtual void setSecond(s32 v); // +0x78
};

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_3AEC0;
extern "C" void* lbl_1_bss_43CDC;
extern "C" u32 lbl_802333A8;
extern "C" void* lbl_802408A8;
extern "C" void* lbl_802408D8;
extern "C" char lbl_1_data_145A8[];
extern "C" char lbl_1_data_14798[];
extern "C" f32 lbl_1_rodata_15B3C;
extern "C" f32 lbl_1_rodata_15B40;
extern "C" f32 lbl_1_rodata_15B44;
extern "C" f32 lbl_1_rodata_15B70;
extern "C" f32 lbl_1_rodata_15B74;
extern "C" f32 lbl_1_rodata_15B78;
extern "C" f32 lbl_1_rodata_15B7C;
extern "C" f32 lbl_1_rodata_15B80;
extern "C" f32 lbl_1_rodata_15B84;
extern "C" f32 lbl_1_rodata_15B88;
extern "C" f32 lbl_1_rodata_15B8C;

extern "C" int sscanf(const char* s, const char* fmt, ...);
extern "C" int strcmp(const char* a, const char* b);
extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(s32 a, void* header);
extern "C" void fn_80006FAC(void* array, void* dtor, u32 size, u32 count);
extern "C" void fn_80006E00(void* p);
extern "C" void fn_1_11228();
extern "C" void fn_1_EFC8C(void* self, s32 flag);
extern "C" void fn_1_EFDCC(void* self, const char* name, const char* value);
extern "C" void fn_1_EA59C(const char* value, f32* rgba);
extern "C" void fn_1_EA4AC(const char* value, f32* out);
extern "C" void* fn_1_4EDC8(void* list, s32 index);
extern "C" f32* fn_1_E82DC(void* hud, void* kind, s32 id);
extern "C" void fn_800A6EE0(void* matrix, f32* translation);
extern "C" void fn_800A7450(void* matrix, f32 ax, f32 ay, f32 az);
extern "C" void fn_1_1031B8(void* mgr, const char* name, f32 a, f32 b, s32 c,
                            s32 d, s32 e);
extern "C" void* fn_1_9F9C(void* dict, void* key);
extern "C" void fn_1_EDD8C(void* text, void* str);
extern "C" f32 fn_80147CD8(void* font, void* str);
extern "C" void fn_1_EE140(void* text, u32* pair);
extern "C" void fn_1_ED0E8(void* text, f32* pos);
extern "C" void* fn_80134B3C(void* pool);
extern "C" void fn_1_EFE38(void* self, void* root);
extern "C" void* fn_800F5AD0(void* pool);
extern "C" void* fn_80089144(void* pool);
extern "C" void* fn_80089F80(void* pool);
extern "C" void* fn_8008ABC0(void* pool);
extern "C" void* fn_8009ACD8(void* pool);
extern "C" void fn_8005B9F8(void* list, void* child);
extern "C" void fn_80112E94(void* parent, void* child);
extern "C" u32 fn_80046988(s32 size);
extern "C" u32 fn_8004679C(u32 table);
extern "C" void* fn_800468DC(u32 table, char* name);
extern "C" void fn_80112030(void);
extern "C" void fn_1_EFFB8(void* out, void* from, void* name, void* cls);
extern "C" u8 fn_8005A5AC(void* obj, void* cls);

static inline void addRef(void* o) {
    if (o != 0)
        HREF(o) += 1;
}

static inline void release(void* o) {
    if (o != 0) {
        HREF(o) -= 1;
        if (!(HREF(o) & 0x7FFFFF))
            fn_800590E4(o);
    }
}

// Refcounted handle: count at +4, freed when the low 23 bits are zero.
struct Ref {
    void* p;
    Ref() {}
    Ref(void* o) : p(o) { addRef(p); }
    ~Ref() { release(p); }
};

// Name handle: header {data, count} 8 bytes before the pointer.
struct Name {
    s32* p;
    ~Name() {
        if (p != 0) {
            s32* h = p - 2;
            s32 n = p[-1] - 1;
            h[1] = n;
            if (n == 0)
                fn_8006BD54(h[0], h);
        }
    }
};

static inline void* castTo(void* o, void** cls) {
    if (o != 0 && fn_8005A5AC(o, *cls) != 0) {
    } else {
        o = 0;
    }
    return o;
}

static inline void* internName(char* name) {
    if (name == 0)
        return 0;
    if (lbl_802333A8 == 0) {
        u32 table = fn_80046988(0x10);
        if (table != 0)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    return fn_800468DC(lbl_802333A8, name);
}

// Looks `name` up under `parent` and stores the typed result in `out`.
static inline void findByName(Ref& out, void* parent, char* name) {
    Ref from(parent);
    Name handle;
    handle.p = (s32*)internName(name);
    if (lbl_802408A8 == 0 || !(W(lbl_802408A8, 0x24) & 4))
        fn_80112030();
    Ref found;
    fn_1_EFFB8(&found.p, &from.p, &handle.p, lbl_802408A8);
    out.p = castTo(found.p, &lbl_802408D8);
    addRef(out.p);
}

template <int Offset>
struct Member {
    u8 pad[Offset];
    Ref ref;
};

// 0xF5C5C: destructor.
extern "C" void* fn_1_F5C5C(void* self, s16 flag) {
    if (self != 0) {
        P(self, 4) = lbl_1_data_14798;
        ((Member<0x70>*)self)->ref.~Ref();
        fn_80006FAC((u8*)self + 0x64, (void*)fn_1_11228, 4, 2);
        ((Member<0x60>*)self)->ref.~Ref();
        ((Member<0x5C>*)self)->ref.~Ref();
        fn_1_EFC8C(self, 0);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}

// 0xF5D68: attribute setter.
extern "C" void fn_1_F5D68(void* self, const char* name, const char* value) {
    char* str = lbl_1_data_145A8;
    s32 index;

    fn_1_EFDCC(self, name, value);
    if (sscanf(name, str + 0x140, &index) == 1) {
        if (index < 4)
            fn_1_EA59C(value, (f32*)((u8*)self + 0x74 + index * 16));
    } else if (strcmp(name, str + 0x150) == 0) {
        fn_1_EA4AC(value, (f32*)((u8*)self + 0xA4));
    } else if (strcmp(name, str + 0x15C) == 0) {
        HudElem* text = (HudElem*)P(self, 0xA0);
        text->setAttribute(name, value);
    }
}

// 0xF5E40: per-frame update.
extern "C" void fn_1_F5E40(void* self) {
    char* str = lbl_1_data_145A8;
    void* entry = fn_1_4EDC8(lbl_1_bss_12C5C, S(self, 0x1C));

    if (entry != 0) {
        void* racer = P(entry, 8);
        f32 color[4];
        // Retail leaves f31 unset when progress > 1.
#ifdef PORT
        f32 scale = 1.0f;
#else
        f32 scale;
#endif
        f32 width;
        {
            f32* src = fn_1_E82DC(lbl_1_bss_3AEC0, P(racer, 0x24),
                                  *(u16*)((u8*)racer + 8));
            color[0] = src[0];
            color[1] = src[1];
            color[2] = src[2];
            color[3] = src[3];
        }
        F(self, 0x98) = F(racer, 0xBC);
        ((HudElem*)self)->setVisible(F(self, 0x98) > lbl_1_rodata_15B3C);
        ((HudElem*)P(self, 0xA0))->setVisible(F(self, 0x98) > lbl_1_rodata_15B3C);
        if (F(self, 0x98) <= lbl_1_rodata_15B40)
            scale = F(self, 0x98);
        if (P(self, 0x5C) != 0) {
            f32 v[3];
            v[0] = lbl_1_rodata_15B3C;
            v[1] = lbl_1_rodata_15B74;
            v[2] = scale * F(self, 0x94);
            fn_800A6EE0((u8*)P(self, 0x5C) + 0x20, v);
        }
        width = lbl_1_rodata_15B3C;
        if (P(self, 0x60) != 0) {
            void* racer2 = P(entry, 8);
            u8 show = 1;
            u8 done = show;
            if (!(W(P(racer2, 0x88), 4) & 0x200)) {
                if (!(F(self, 0x98) >= lbl_1_rodata_15B40))
                    done = 0;
            }
            if (!done) {
                if (*((u8*)P(racer2, 0x88) + 0x20) == 0)
                    show = 0;
            }
            f32 target = show ? lbl_1_rodata_15B40 : lbl_1_rodata_15B70;
            if (F(self, 0x6C) > target) {
                F(self, 0x6C) -= lbl_1_rodata_15B78 * (f32)S(P(lbl_1_bss_84C0, 4), 8);
                if (F(self, 0x6C) < target) {
                    F(self, 0x6C) = target;
                    if (F(self, 0x98) > lbl_1_rodata_15B3C)
                        fn_1_1031B8(lbl_1_bss_43CDC, str + 0x164, lbl_1_rodata_15B3C,
                                    lbl_1_rodata_15B40, 0, 0, 0);
                }
            } else if (F(self, 0x6C) < target) {
                F(self, 0x6C) += lbl_1_rodata_15B78 * (f32)S(P(lbl_1_bss_84C0, 4), 8);
                if (F(self, 0x6C) > target) {
                    F(self, 0x6C) = target;
                    if (F(self, 0x98) > lbl_1_rodata_15B3C)
                        fn_1_1031B8(lbl_1_bss_43CDC, str + 0x17C, lbl_1_rodata_15B3C,
                                    lbl_1_rodata_15B40, 0, 0, 0);
                }
            }
            color[3] = F(self, 0x6C);
            ((Image*)P(self, 0x60))->setColor(color);
            {
                f32 v[4];
                v[0] = lbl_1_rodata_15B7C;
                v[1] = lbl_1_rodata_15B7C;
                v[2] = lbl_1_rodata_15B80;
                v[3] = lbl_1_rodata_15B44 * F(self, 0x6C);
                ((Image*)P(self, 0x64))->setColor(v);
            }
            {
                f32 v[4];
                v[3] = F(self, 0x6C);
                v[0] = lbl_1_rodata_15B3C;
                v[1] = lbl_1_rodata_15B3C;
                v[2] = lbl_1_rodata_15B3C;
                ((Image*)P(self, 0x68))->setColor(v);
            }
            void* label = 0;
            if (lbl_1_rodata_15B40 == F(self, 0x98))
                label = fn_1_9F9C(str + 0x124, str + 0x194);
            else if (W(P(P(entry, 8), 0x88), 4) & 0x200)
                label = fn_1_9F9C(str + 0x124, str + 0x1A4);
            else if (!show)
                label = fn_1_9F9C(str + 0x124, str + 0x1B0);
            else if (F(self, 0x98) < lbl_1_rodata_15B40)
                label = fn_1_9F9C(str + 0x124, str + 0x130);
            if (label != 0) {
                fn_1_EDD8C(P(self, 0xA0), label);
                width = fn_80147CD8(P(P(self, 0xA0), 0x8C), label);
            }
        }
        {
            u32 pair[2];
            u32 a = (u32)(s32)(lbl_1_rodata_15B84 * color[3]) << 24;
            u32 b = (s32)(lbl_1_rodata_15B84 * color[2]);
            u32 g = (s32)(lbl_1_rodata_15B84 * color[1]);
            u32 r = (s32)(lbl_1_rodata_15B84 * color[0]);
            pair[0] = a | 0x00FFFFFF;
            pair[1] = r | (g << 8) | (b << 16) | a;
            fn_1_EE140(P(self, 0xA0), pair);
        }
        if (width > lbl_1_rodata_15B3C) {
            f32 pos[3];
            pos[0] = F(self, 0x30) + F(self, 0xA4);
            pos[1] = F(self, 0x34) + F(self, 0xA8);
            pos[2] = F(self, 0x38) + F(self, 0xAC);
            fn_1_ED0E8(P(self, 0xA0), pos);
        }
    }
}

// 0xF6384: builds the marker and the bar widgets and attaches them.
extern "C" void fn_1_F6384(void* self, void* package) {
    char* str = lbl_1_data_145A8;
    Ref root;
    root.p = fn_80134B3C(P(lbl_1_bss_730, 0x70));
    fn_800A7450((u8*)root.p + 0x20, lbl_1_rodata_15B88, lbl_1_rodata_15B3C,
                lbl_1_rodata_15B3C);
    fn_1_EFE38(self, root.p);

    Ref bars;
    bars.p = fn_800F5AD0(P(lbl_1_bss_730, 0x70));
    fn_80112E94(root.p, bars.p);
    {
        void* pool = P(lbl_1_bss_730, 0x70);
        release(P(self, 0x60));
        P(self, 0x60) = fn_8008ABC0(pool);
    }
    {
        f32 v[4];
        v[0] = v[1] = v[2] = v[3] = lbl_1_rodata_15B40;
        ((Image*)P(self, 0x60))->setColor(v);
    }
    fn_8005B9F8(P(bars.p, 0x20), P(self, 0x60));

    Ref blend;
    blend.p = fn_80089144(P(lbl_1_bss_730, 0x70));
    ((State*)blend.p)->setMode(4);
    ((State*)blend.p)->setSecond(5);
    fn_8005B9F8(P(bars.p, 0x20), blend.p);
    Ref state;
    state.p = fn_80089F80(P(lbl_1_bss_730, 0x70));
    ((State*)state.p)->setMode(1);
    fn_8005B9F8(P(bars.p, 0x20), state.p);
    Ref depth;
    depth.p = fn_8009ACD8(P(lbl_1_bss_730, 0x70));
    ((State*)depth.p)->setMode(0);
    fn_8005B9F8(P(bars.p, 0x20), depth.p);

    {
        Ref group;
        group.p = fn_800F5AD0(P(lbl_1_bss_730, 0x70));
        fn_80112E94(bars.p, group.p);
        {
            void* pool = P(lbl_1_bss_730, 0x70);
            release(P(self, 0x64));
            P(self, 0x64) = fn_8008ABC0(pool);
        }
        {
            f32 v[4];
            v[0] = lbl_1_rodata_15B7C;
            v[1] = lbl_1_rodata_15B7C;
            v[2] = lbl_1_rodata_15B80;
            v[3] = lbl_1_rodata_15B40;
            ((Image*)P(self, 0x64))->setColor(v);
        }
        fn_8005B9F8(P(group.p, 0x20), P(self, 0x64));
        Ref image;
        findByName(image, package, str + 0x1BC);
        fn_80112E94(group.p, image.p);
    }
    {
        Ref group;
        group.p = fn_800F5AD0(P(lbl_1_bss_730, 0x70));
        fn_80112E94(bars.p, group.p);
        {
            void* pool = P(lbl_1_bss_730, 0x70);
            release(P(self, 0x68));
            P(self, 0x68) = fn_8008ABC0(pool);
        }
        {
            f32 v[4];
            v[3] = lbl_1_rodata_15B40;
            v[0] = lbl_1_rodata_15B3C;
            v[1] = lbl_1_rodata_15B3C;
            v[2] = lbl_1_rodata_15B3C;
            ((Image*)P(self, 0x68))->setColor(v);
        }
        fn_8005B9F8(P(group.p, 0x20), P(self, 0x68));
        Ref image;
        findByName(image, package, str + 0x1C8);
        fn_80112E94(group.p, image.p);
    }

    Ref markerImage;
    findByName(markerImage, package, str + 0x1D0);
    {
        void* pool = P(lbl_1_bss_730, 0x70);
        release(P(self, 0x5C));
        P(self, 0x5C) = fn_80134B3C(pool);
    }
    fn_80112E94(P(self, 0x5C), markerImage.p);
    {
        f32 v[3];
        v[1] = lbl_1_rodata_15B74;
        v[0] = lbl_1_rodata_15B3C;
        v[2] = lbl_1_rodata_15B3C;
        fn_800A6EE0((u8*)P(self, 0x5C) + 0x20, v);
    }
    {
        Ref group;
        group.p = fn_800F5AD0(P(lbl_1_bss_730, 0x70));
        fn_80112E94(bars.p, group.p);
        Ref markerState;
        markerState.p = fn_80089F80(P(lbl_1_bss_730, 0x70));
        ((State*)markerState.p)->setMode(1);
        fn_8005B9F8(P(group.p, 0x20), markerState.p);
        Ref markerBlend;
        markerBlend.p = fn_80089144(P(lbl_1_bss_730, 0x70));
        fn_8005B9F8(P(group.p, 0x20), markerBlend.p);
        Ref tint;
        tint.p = fn_8008ABC0(P(lbl_1_bss_730, 0x70));
        {
            f32 v[4];
            v[0] = v[1] = v[2] = v[3] = lbl_1_rodata_15B3C;
            ((Image*)tint.p)->setColor(v);
        }
        fn_8005B9F8(P(group.p, 0x20), tint.p);
        fn_80112E94(group.p, P(self, 0x5C));
    }
    Ref frameImage;
    findByName(frameImage, package, str + 0x1E0);
    fn_80112E94(bars.p, frameImage.p);
    F(self, 0x94) = lbl_1_rodata_15B8C;
}
