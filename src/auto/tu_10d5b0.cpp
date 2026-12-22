// REL unit .text 0x10D5B0..0x10E5D8 (HUD element with a six-state timer:
// the speedometer/minimap-style pop-up panel). Constructor, destructor,
// event-queue setup, the state selector fn_1_10DE88 (hot), the setters and
// the timer state machine fn_1_10E2A8 (hot).
//
// EQUIVALENT, not matching (see the EQUIVALENT table): same calls, vtable
// slots, field offsets and float updates read from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_10d5b0.s), not from the m2c draft.
//
// Objects are refcounted: +4 holds the count in its low 23 bits and the
// release helper fn_800590E4 runs when it reaches zero. The HUD object keeps
// its vtable at +4 (slot 0x28 apply scale, 0x2C set visible); the refcounted
// engine objects keep their vtable at +0.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VTP(p) (*(void***)((u8*)(p) + 4))   // HUD object vtable
#define VT0(p) (*(void***)(p))              // engine object vtable

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_3ECE4;
extern "C" void* lbl_1_bss_84C0;
extern "C" u8 lbl_1_bss_45408[];
extern "C" s32 lbl_1_bss_459D8;
extern "C" u32 lbl_80242868;

extern "C" u8 lbl_1_data_13500[];
extern "C" u8 lbl_1_data_13A08[];
extern "C" char lbl_1_data_16500[];
extern "C" char lbl_1_data_16508[];
extern "C" u8 lbl_1_data_16510[];

extern "C" f32 lbl_1_rodata_15F50;
extern "C" f32 lbl_1_rodata_15F54;
extern "C" f32 lbl_1_rodata_15F58;
extern "C" f32 lbl_1_rodata_15F5C;
extern "C" f32 lbl_1_rodata_15F60;
extern "C" f32 lbl_1_rodata_15F64;
extern "C" f32 lbl_1_rodata_15F68;
extern "C" f32 lbl_1_rodata_15F6C;
extern "C" f32 lbl_1_rodata_15F70;
extern "C" f32 lbl_1_rodata_15F74;
extern "C" f32 lbl_1_rodata_15F78;

extern "C" void fn_1_EC7E0(void*, void*);
extern "C" void fn_1_ECF48(void*, void*, void*);
extern "C" void fn_1_EC9BC(void*, void*);
extern "C" void fn_1_ED0E8(void*, void*);
extern "C" void fn_1_EA394(void*, void*);
extern "C" void fn_1_EA4AC(void*, void*);
extern "C" void* fn_1_4ED10(void*, void*);
extern "C" void* fn_1_4EDC8(void*, void*);
extern "C" u8 fn_1_6127C(void*);
extern "C" void fn_800590E4(void*);
extern "C" u8 fn_8005A5AC(void*, u32);
extern "C" void fn_8005B9F8(void*, void*);
extern "C" void* fn_80089144(void*);
extern "C" void* fn_80089F80(void*);
extern "C" void* fn_8008C8E0(void*);
extern "C" void* fn_800924F0(void*);
extern "C" void* fn_8009ACD8(void*);
extern "C" void* fn_800F5AD0(void*);
extern "C" void fn_80112E94(void*, void*);
extern "C" void* fn_8014FBC8(void*, void*);
extern "C" void fn_80006E00(void*);
extern "C" int fn_8003D81C(void*, const char*);

typedef void (*VFnP)(void*, void*);
typedef void (*VFnI)(void*, s32);

static inline void ref_add(void* o) {
    if (o != 0) {
        S32(o, 4) = S32(o, 4) + 1;
    }
}

static inline void ref_release(void* o) {
    if (o != 0) {
        S32(o, 4) = S32(o, 4) - 1;
        if ((U32(o, 4) & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

static inline void set_vec3(f32* v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

extern "C" void fn_1_10E550(void*, s32, void*, f32, f32, f32, f32, f32);
extern "C" void fn_1_10E2A8(void*);

// Owning reference: released when it goes out of scope.
struct Ref {
    void* p;
    Ref(void* o) : p(o) {}
    ~Ref() { ref_release(p); }
    operator void*() { return p; }
};

extern "C" void* fn_1_10D5B0(void* self, void* mgr) {
    fn_1_EC7E0(self, mgr);
    PTR(self, 4) = lbl_1_data_16510;
    PTR(self, 0x58) = 0;
    PTR(self, 0x5C) = 0;
    PTR(self, 0x60) = 0;
    Ref cam(fn_8014FBC8(PTR(lbl_1_bss_730, 0x70), lbl_1_data_16510));
    f32 v[3];
    switch (S32(lbl_1_bss_28B0, 0x4C)) {
    case 1:
        set_vec3(v, lbl_1_rodata_15F50, lbl_1_rodata_15F54, lbl_1_rodata_15F58);
        ((VFnP)VT0(cam.p)[0x50 / 4])(cam, v);
        break;
    case 2:
        set_vec3(v, lbl_1_rodata_15F50, lbl_1_rodata_15F5C, lbl_1_rodata_15F58);
        ((VFnP)VT0(cam.p)[0x50 / 4])(cam, v);
        break;
    case 3:
    case 4:
        set_vec3(v, lbl_1_rodata_15F60, lbl_1_rodata_15F5C, lbl_1_rodata_15F58);
        ((VFnP)VT0(cam.p)[0x50 / 4])(cam, v);
        break;
    default:
        break;
    }
    ref_add(cam);
    ref_release(PTR(self, 0x58));
    PTR(self, 0x58) = cam;
    void* owner = PTR(lbl_1_bss_730, 0x70);
    ref_release(PTR(self, 0x5C));
    PTR(self, 0x5C) = fn_800F5AD0(owner);

    Ref o18(fn_8009ACD8(PTR(lbl_1_bss_730, 0x70)));
    ((VFnI)VT0(o18.p)[0x74 / 4])(o18, 0);
    Ref o14(fn_800924F0(PTR(lbl_1_bss_730, 0x70)));
    ((VFnI)VT0(o14.p)[0x74 / 4])(o14, 0);
    Ref o10(fn_8008C8E0(PTR(lbl_1_bss_730, 0x70)));
    ((VFnI)VT0(o10.p)[0x74 / 4])(o10, 0);
    Ref oC(fn_80089144(PTR(lbl_1_bss_730, 0x70)));
    ((VFnI)VT0(oC.p)[0x74 / 4])(oC, 4);
    ((VFnI)VT0(oC.p)[0x78 / 4])(oC, 5);
    Ref o8(fn_80089F80(PTR(lbl_1_bss_730, 0x70)));
    ((VFnI)VT0(o8.p)[0x74 / 4])(o8, 1);

    fn_8005B9F8(PTR(PTR(self, 0x5C), 0x20), oC);
    fn_8005B9F8(PTR(PTR(self, 0x5C), 0x20), o8);
    fn_8005B9F8(PTR(PTR(self, 0x5C), 0x20), o18);
    fn_8005B9F8(PTR(PTR(self, 0x5C), 0x20), o14);
    fn_8005B9F8(PTR(PTR(self, 0x5C), 0x20), o10);

    void* p20 = PTR(self, 0x20);
    ref_add(p20);
    ref_release(PTR(self, 0x24));
    PTR(self, 0x24) = p20;
    fn_80112E94(PTR(self, 0x20), PTR(self, 0x5C));
    fn_80112E94(PTR(self, 0x5C), PTR(PTR(self, 0x58), 8));
    S32(self, 0x28) = 1;
    U8(self, 0x98) = 0;
    ((VFnI)VTP(self)[0x2C / 4])(self, 0);
    S32(self, 0x68) = 0;
    S32(self, 0x90) = 0;
    U8(self, 0xA0) = 0;
    U8(self, 0xA1) = 0;
    U8(self, 0xA2) = 0;
    return self;
}

extern "C" void* fn_1_10DA5C(void* self, s16 flag) {
    if (self != 0) {
        PTR(self, 4) = lbl_1_data_16510;
        ref_release(PTR(self, 0x60));
        ref_release(PTR(self, 0x5C));
        ref_release(PTR(self, 0x58));
        PTR(self, 4) = lbl_1_data_13A08;
        ref_release(PTR(self, 0x20));
        PTR(self, 0x20) = 0;
        ref_release(PTR(self, 0x24));
        ref_release(PTR(self, 0x20));
        PTR(self, 4) = lbl_1_data_13500;
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_10DBFC(void) {
    lbl_1_bss_459D8 = S32(lbl_1_bss_28B0, 0x4C);
}

extern "C" void fn_1_10DC18(void* self, void* name, void* args) {
    fn_1_ECF48(self, name, args);
    if (fn_8003D81C(name, lbl_1_data_16500) == 0) {
        f32 sp[4];
        fn_1_EA4AC(args, sp);
        sp[2] = lbl_1_rodata_15F58;
        void* o = PTR(self, 0x58);
        if (o != 0 && fn_8005A5AC(o, lbl_80242868) != 0) {
        } else {
            o = 0;
        }
        ((VFnP)VT0(o)[0x50 / 4])(o, sp);
        return;
    }
    if (fn_8003D81C(name, lbl_1_data_16508) == 0) {
        s32 idx;
        f32 v[3];
        fn_1_EA394(args, &idx);
        s32 mode = S32(lbl_1_bss_28B0, 0x4C);
        if (mode != 2) {
            if (mode > 2 && mode < 5) {
                switch (idx) {
                case 1:
                    idx = 3;
                    break;
                case 2:
                    idx = 1;
                    break;
                case 3:
                    idx = 2;
                    break;
                default:
                    idx = 0;
                    break;
                }
            } else {
                idx = 0;
            }
        }
        switch (idx) {
        case 0:
            v[0] = lbl_1_rodata_15F64;
            v[1] = lbl_1_rodata_15F64;
            v[2] = lbl_1_rodata_15F68;
            fn_1_ED0E8(self, v);
            break;
        case 1:
            v[0] = lbl_1_rodata_15F64;
            v[1] = lbl_1_rodata_15F6C;
            v[2] = lbl_1_rodata_15F68;
            fn_1_ED0E8(self, v);
            break;
        case 2:
            v[0] = lbl_1_rodata_15F70;
            v[1] = lbl_1_rodata_15F6C;
            v[2] = lbl_1_rodata_15F68;
            fn_1_ED0E8(self, v);
            break;
        case 3:
            v[0] = lbl_1_rodata_15F70;
            v[1] = lbl_1_rodata_15F64;
            v[2] = lbl_1_rodata_15F68;
            fn_1_ED0E8(self, v);
            break;
        }
    }
}

extern "C" void fn_1_10DE88(void* self) {
    void* ent = fn_1_4EDC8(lbl_1_bss_12C5C, PTR(self, 0x1C));
    if (ent == 0) {
        return;
    }
    u8* g = lbl_1_bss_45408;
    if ((s8)g[0x5D8] == 0) {
        g[0x5D8] = 1;
        F32(g, 0x5D4) = lbl_1_rodata_15F74;
    }
    u8 flagA = 0;
    u8 flagB = 0;
    void* info = fn_1_4ED10(lbl_1_bss_12C5C, PTR(self, 0x1C));
    if (info != 0 && (U32(info, 0x10) & 8) && S32(info, 0x14) == 0xE) {
        flagB = 1;
        flagA = U8(PTR(info, 8), 0x73);
    }
    if (S32(g, 0x5D0) > 0) {
        S32(self, 0x90) = 0;
        F32(self, 0x94) = lbl_1_rodata_15F68;
        S32(self, 0x68) = 0;
        ((VFnI)VTP(self)[0x2C / 4])(self, 0);
    }
    s32 state = S32(self, 0x68);
    s32 row = -1;
    s32 kind = 0;
    void* e8 = PTR(ent, 8);
    if (state != 4 && (U32(PTR(e8, 0x88), 4) & 0x80)) {
        void* e3c = PTR(ent, 0x3C);
        u8 r = 0;
        if (U8(e3c, 0x1E) == 6 && U8(e3c, 0x1C) != 0) {
            r = 1;
        }
        if (r != 0) {
            row = 2;
            kind = 4;
            goto select_done;
        }
    }
    if (state != 4 && U8(e8, 0x34) != 0 && U8(e8, 0x35) != 0) {
        row = 6;
        kind = 4;
        goto select_done;
    }
    if (state == 0) {
        if (U8(self, 0xA2) == 0 && (U32(PTR(e8, 0x88), 4) & 8)) {
            kind = 1;
            U8(self, 0xA2) = 1;
            row = 0;
            goto select_done;
        }
        u8 prev = U8(self, 0x98);
        if (prev != 0 && flagA != 0) {
            row = 4;
            kind = 5;
            goto select_done;
        }
        if (prev != 0 && flagB == 0) {
            row = 5;
            kind = 5;
            goto select_done;
        }
        void* e8b = PTR(ent, 8);
        if (U8(e8b, 0x9B) != 0 || U8(e8b, 0x9D) != 0) {
            row = 0;
            kind = 1;
            goto select_done;
        }
        if (U8(self, 0xA1) == 0 && fn_1_6127C(ent) != 0) {
            kind = 7;
            U8(self, 0xA1) = 1;
            row = 7;
            goto select_done;
        }
        if (U8(self, 0xA1) != 0 && fn_1_6127C(ent) == 0) {
            kind = 7;
            U8(self, 0xA1) = 0;
            row = 8;
            goto select_done;
        }
        if (U8(self, 0xA0) == 0) {
            u32 fl = U32(PTR(PTR(ent, 8), 0x88), 4);
            if ((fl & 0x400) != 0 || (fl & 0x800) != 0) {
                row = 0;
                U8(self, 0xA0) = 1;
                kind = 1;
                goto select_done;
            }
        }
        if (S32(ent, 0xC94) != 0) {
            row = 1;
            kind = 3;
            goto select_done;
        }
        if (U8(lbl_1_bss_1ED2C, 0x181) != 0) {
            row = 3;
            kind = 2;
        }
    }
select_done:
    if (row != -1) {
        u8* t = (u8*)lbl_1_bss_3ECE4 + row * 0x24;
        fn_1_10E550(self, kind, t + 0x348, F32(t, 0x334), F32(t, 0x338),
                    F32(t, 0x33C), F32(t, 0x340), F32(t, 0x344));
    }
    if (U8(self, 0xA0) != 0) {
        u32 fl = U32(PTR(PTR(ent, 8), 0x88), 4);
        if (!(fl & 0x400) && !(fl & 0x800)) {
            U8(self, 0xA0) = 0;
        }
    }
    if (U8(self, 0xA1) != 0 && fn_1_6127C(ent) == 0) {
        U8(self, 0xA1) = 0;
    }
    if (U8(self, 0xA2) != 0 && !(U32(PTR(PTR(ent, 8), 0x88), 4) & 8)) {
        U8(self, 0xA2) = 0;
    }
    U8(self, 0x98) = flagB;
    S32(g, 0x5D0) = S32(g, 0x5D0) - 1;
    fn_1_10E2A8(self);
}

extern "C" void fn_1_10E258(void* self, void* v) {
    F32(self, 0x48) = F32(v, 0);
    F32(self, 0x4C) = F32(v, 4);
    F32(self, 0x50) = F32(v, 8);
    F32(self, 0x54) = F32(v, 0xC);
    void* o = PTR(PTR(self, 0x58), 8);
    if (o != 0) {
        fn_1_EC9BC(o, v);
    }
}

extern "C" void fn_1_10E2A8(void* self) {
    s32 dt = S32(PTR(lbl_1_bss_84C0, 4), 8);
    F32(self, 0x94) = F32(self, 0x94) + lbl_1_rodata_15F78 * (f32)dt;
    switch (S32(self, 0x90)) {
    case 0:
        ((VFnI)VTP(self)[0x2C / 4])(self, 0);
        F32(self, 0x94) = lbl_1_rodata_15F68;
        return;
    case 1:
        ((VFnI)VTP(self)[0x2C / 4])(self, 0);
        if (!(F32(self, 0x94) >= F32(self, 0x6C))) {
            return;
        }
        S32(self, 0x90) = 2;
        F32(self, 0x94) = lbl_1_rodata_15F68;
        // fallthrough
    case 2: {
        ((VFnI)VTP(self)[0x2C / 4])(self, 1);
        f32 t = F32(self, 0x94);
        f32 lim = F32(self, 0x70);
        if (!(t >= lim)) {
            F32(self, 0x8C) = t / lim;
            ((VFnP)VTP(self)[0x28 / 4])(self, (u8*)self + 0x80);
            return;
        }
        S32(self, 0x90) = 3;
        F32(self, 0x94) = lbl_1_rodata_15F68;
    }
        // fallthrough
    case 3: {
        ((VFnI)VTP(self)[0x2C / 4])(self, 1);
        f32 t = F32(self, 0x94);
        if (!(t >= F32(self, 0x74))) {
            if (lbl_1_rodata_15F58 != F32(self, 0x8C)) {
                F32(self, 0x8C) = lbl_1_rodata_15F58;
                ((VFnP)VTP(self)[0x28 / 4])(self, (u8*)self + 0x80);
            }
            return;
        }
        S32(self, 0x90) = 4;
        F32(self, 0x94) = lbl_1_rodata_15F68;
    }
        // fallthrough
    case 4: {
        ((VFnI)VTP(self)[0x2C / 4])(self, 1);
        f32 t = F32(self, 0x94);
        f32 lim = F32(self, 0x78);
        if (!(t >= lim)) {
            F32(self, 0x8C) = lbl_1_rodata_15F58 - t / lim;
            ((VFnP)VTP(self)[0x28 / 4])(self, (u8*)self + 0x80);
            return;
        }
        S32(self, 0x90) = 5;
        F32(self, 0x94) = lbl_1_rodata_15F68;
    }
        // fallthrough
    case 5:
        ((VFnI)VTP(self)[0x2C / 4])(self, 0);
        if (F32(self, 0x94) >= F32(self, 0x7C)) {
            S32(self, 0x90) = 0;
            F32(self, 0x94) = lbl_1_rodata_15F68;
            S32(self, 0x68) = 0;
        }
        return;
    }
}

extern "C" void fn_1_10E550(void* self, s32 mode, void* v, f32 f1, f32 f2,
                            f32 f3, f32 f4, f32 f5) {
    f32 x = F32(v, 0);
    f32 y = F32(v, 4);
    S32(self, 0x68) = mode;
    F32(self, 0x6C) = f1;
    f32 z = F32(v, 8);
    F32(self, 0x70) = f2;
    F32(self, 0x74) = f3;
    F32(self, 0x78) = f4;
    F32(self, 0x7C) = f5;
    F32(self, 0x80) = x;
    F32(self, 0x84) = y;
    F32(self, 0x88) = z;
    F32(self, 0x8C) = F32(v, 0xC);
    ((VFnP)VTP(self)[0x28 / 4])(self, (u8*)self + 0x80);
    S32(self, 0x90) = 1;
    F32(self, 0x94) = lbl_1_rodata_15F68;
}
