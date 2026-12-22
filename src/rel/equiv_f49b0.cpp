// REL unit .text 0xF49B0..0xF5720 (hot census function, HUD): fn_1_F49B0,
// the per-frame HUD meter/bar update. It lazily creates the bar widgets
// through the resource manager (fn_1_F032C with the "EmptyBar",
// "MeterArrow", "CullingPlane", "GreenBar", "RedBar", "MeterFrame" and
// "BarCurve" names), holds them in refcounted handles (count at +4,
// released through fn_800590E4; name handles carry their header at -8 and
// release through fn_8006BD54), positions them with fn_800A6E80, then wires
// the green/red bars into the owned object at +0x70 and feeds the track map
// (fn_1_F5720) before the virtual teardown at vtable +0x2C.
// Every field offset, call argument and string symbol below was read from
// the retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0f49b0.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, field offsets,
// handle refcount sequences and vtable slot; only register allocation and
// instruction scheduling differ.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))

typedef void (*VFn)(void*, s32);
#define VFN(o, slot) (*(VFn*)((u8*)(o) + (slot)))

extern "C" void* lbl_1_bss_730;
extern "C" u32 lbl_802333A8;
extern "C" void* lbl_802408A8;
extern "C" void* lbl_802422C8;
extern "C" char lbl_1_rodata_15AE8[];
extern "C" char lbl_1_rodata_15AF4[];
extern "C" char lbl_1_rodata_15B04[];
extern "C" char lbl_1_rodata_15B10[];
extern "C" char lbl_1_rodata_15B18[];
extern "C" char lbl_1_rodata_15B24[];
extern "C" char lbl_1_rodata_15B30[];
extern "C" f32 lbl_1_rodata_15B3C;

extern "C" void* fn_801134F8(void* a, void* b);
extern "C" void fn_1_EFE38(void* a, void* b);
extern "C" void fn_1_F032C(void* out, void* a, s32 b, char* name, void* c);
extern "C" u8 fn_8005A5AC(void* a, void* b);
extern "C" void fn_800590E4(void*);
extern "C" void fn_8006BD54(s32 a, void* chunk);
extern "C" void fn_800A6E80(void* obj, f32* v, f32* zero, f32 w);
extern "C" void fn_80134DAC(void);
extern "C" void fn_80112030(void);
extern "C" u32 fn_80046988(s32 size);
extern "C" u32 fn_8004679C(u32);
extern "C" void* fn_800468DC(u32 table, char* name, u32* tableOut);
extern "C" void fn_1_EFFB8(void* out, void* a, void* b, void* c);
extern "C" void* fn_8012DE5C(void* a);
extern "C" void fn_80112E94(void* a, void* b);
extern "C" void fn_8012DD04(void* a, void* b);
extern "C" void fn_8012DC70(void* a);
extern "C" void fn_1_F5720(void* self, void* handle, void* pos);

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

// Refcounted handle: count at +4, freed when the low 23 bits are zero. The
// reference is dropped when it goes out of scope.
struct Ref {
    void* p;
    Ref() {}
    Ref(void* o) : p(o) { addRef(p); }
    ~Ref() {
        if (p != 0) {
            HREF(p) -= 1;
            if (!(HREF(p) & 0x7FFFFF))
                fn_800590E4(p);
        }
    }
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

static inline void loadBarClass() {
    if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
        fn_80134DAC();
}

static inline void* castTo(void* o, void** cls) {
    if (o != 0 && fn_8005A5AC(o, *cls) != 0) {
    } else {
        o = 0;
    }
    return o;
}

static inline void setMember(void** slot, void* o) {
    addRef(o);
    release(*slot);
    *slot = o;
}

static inline void place(void* o, f32* v, f32 z) {
    f32 zero = lbl_1_rodata_15B3C;
    v[0] = zero;
    v[1] = zero;
    v[2] = z;
    fn_800A6E80((u8*)o + 0x20, v, &lbl_1_rodata_15B3C, zero);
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
    return fn_800468DC(lbl_802333A8, name, &lbl_802333A8);
}

extern "C" void fn_1_F49B0(void* self, s32 arg1) {
    f32 v[3];
    Ref root;
    root.p = fn_801134F8(P(lbl_1_bss_730, 0x70), &lbl_1_bss_730);
    fn_1_EFE38(self, root.p);

    if (P(self, 0x60) == 0) {
        {
            loadBarClass();
            Ref found;
            fn_1_F032C(&found.p, root.p, arg1, lbl_1_rodata_15AE8, lbl_802422C8);
            setMember(&P(self, 0x60), castTo(found.p, &lbl_802422C8));
        }
        void* h = P(self, 0x60);
        if (h != 0)
            place(h, v, 1.0f);
    }
    if (P(self, 0x64) == 0) {
        {
            loadBarClass();
            Ref found;
            fn_1_F032C(&found.p, root.p, arg1, lbl_1_rodata_15B30, lbl_802422C8);
            setMember(&P(self, 0x64), castTo(found.p, &lbl_802422C8));
        }
    }
    if (P(self, 0x6C) == 0) {
        {
            loadBarClass();
            Ref found;
            fn_1_F032C(&found.p, root.p, arg1, lbl_1_rodata_15AF4, lbl_802422C8);
            setMember(&P(self, 0x6C), castTo(found.p, &lbl_802422C8));
        }
    }
    if (P(self, 0x70) == 0) {
        void* src = P(lbl_1_bss_730, 0x70);
        release(P(self, 0x70));
        P(self, 0x70) = fn_8012DE5C(src);
        fn_80112E94(root.p, P(self, 0x70));
        Ref green;
        {
            loadBarClass();
            Ref found;
            fn_1_F032C(&found.p, 0, arg1, lbl_1_rodata_15B04, lbl_802422C8);
            green.p = castTo(found.p, &lbl_802422C8);
            addRef(green.p);
        }
        if (green.p != 0)
            place(green.p, v, 4.0f);
        Ref red;
        {
            loadBarClass();
            Ref found;
            fn_1_F032C(&found.p, 0, arg1, lbl_1_rodata_15B10, lbl_802422C8);
            red.p = castTo(found.p, &lbl_802422C8);
            addRef(red.p);
        }
        if (red.p != 0)
            place(red.p, v, 4.0f);
        fn_8012DD04(P(self, 0x70), green.p);
        fn_8012DD04(P(self, 0x70), red.p);
        fn_8012DC70(P(self, 0x70));
    }
    if (P(self, 0x68) == 0) {
        {
            loadBarClass();
            Ref found;
            fn_1_F032C(&found.p, root.p, arg1, lbl_1_rodata_15B18, lbl_802422C8);
            setMember(&P(self, 0x68), castTo(found.p, &lbl_802422C8));
        }
        void* h = P(self, 0x68);
        if (h != 0)
            place(h, v, 1.0f);
    }
    if (S(self, 0x7C) == 0) {
        bool exists;
        {
            loadBarClass();
            Ref found;
            fn_1_F032C(&found.p, root.p, arg1, lbl_1_rodata_15B24, lbl_802422C8);
            exists = found.p != 0;
        }
        if (exists) {
            Ref curve;
            {
                Ref from(root.p);
                Name name;
                name.p = (s32*)internName(lbl_1_rodata_15B24);
                if (lbl_802408A8 == 0 || !(W(lbl_802408A8, 0x24) & 4))
                    fn_80112030();
                Ref found;
                fn_1_EFFB8(&found.p, &from.p, &name.p, lbl_802408A8);
                curve.p = castTo(found.p, &lbl_802408A8);
                addRef(curve.p);
            }
            if (curve.p != 0) {
                void* pos = 0;
                Ref group;
                {
                    Ref from(root.p);
                    Name name;
                    name.p = (s32*)internName(lbl_1_rodata_15B24);
                    loadBarClass();
                    Ref found;
                    fn_1_EFFB8(&found.p, &from.p, &name.p, lbl_802422C8);
                    group.p = castTo(found.p, &lbl_802422C8);
                    addRef(group.p);
                }
                if (group.p != 0) {
                    Ref inner;
                    {
                        Ref from(group.p);
                        Name name;
                        name.p = (s32*)internName(lbl_1_rodata_15B24);
                        loadBarClass();
                        Ref found;
                        fn_1_EFFB8(&found.p, &from.p, &name.p, lbl_802422C8);
                        inner.p = castTo(found.p, &lbl_802422C8);
                        addRef(inner.p);
                    }
                    if (inner.p != 0)
                        pos = (u8*)inner.p + 0x20;
                }
                Ref arg(curve.p);
                fn_1_F5720(self, &arg.p, pos);
            }
        }
    }
    VFN(P(self, 0x4), 0x2C)(self, 0);
}
