// REL unit .text 0xF5720..0xF5C4C (hot census functions, HUD): the track-map
// polyline builder fn_1_F5720 and the HUD map-widget constructor fn_1_F5AE4.
// The map object keeps a point buffer at +0x74, per-segment angles at +0x78
// and a count at +0x7C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, vtable slots,
// field offsets and constants as retail; mwcc schedules the float chains
// differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0f41dc.s).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define FL(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" u8 lbl_1_data_145A8[];
extern "C" u8 lbl_1_data_14798[];
extern "C" void* lbl_1_bss_3AEC0;
extern "C" f32 lbl_1_rodata_15B3C;
extern "C" f32 lbl_1_rodata_15B40;
extern "C" f32 lbl_1_rodata_15B60;
extern "C" f32 lbl_1_rodata_15B64;
extern "C" f32 lbl_1_rodata_15B68;
extern "C" f32 lbl_1_rodata_15B6C;
extern "C" f32 lbl_1_rodata_15B70;

extern "C" void fn_1_EFBC4(void* self, void* mgr);
extern "C" void fn_80007024(void* p, void* fn, void* arg, s32 a, s32 b);
extern "C" void* fn_1_E56D0(void* mem, void* name);
extern "C" s32 fn_1_9F9C(void* a, void* b);
extern "C" void fn_1_EDD8C(void* a, s32 b);
extern "C" void fn_800A8D9C(void* a, void* b, void* c, s32 d);
extern "C" void fn_800590E4(void* p);
extern "C" f64 atan(f64 x);
extern "C" void fn_1_F5C4C();
extern "C" void fn_1_F5C50();
extern "C" void fn_1_11228();

static f32 fabsf(f32 x) {
    return x < 0.0f ? -x : x;
}

// 0xF5720: build the map polyline from the path node list of arg1.
extern "C" void fn_1_F5720(void* self, void** arg1, void* arg2) {
    void* pts;
    s32 total = 0;
    s32 i;
    s32 n;

    {
        void* list = PTR(*arg1, 0x20);
        for (i = 0; i < S32(list, 8); i++) {
            void* e = ((void**)PTR(list, 0x10))[i];
            total += S32(PTR(e, 0xC), 0xC);
        }
    }
    pts = ((void* (*)(void*, s32))VFN(PTR(self, 0), 0x1C))(PTR(self, 0),
                                                          (total + 2) * 8);
    S32(self, 0x7C) = 0;
    FL(pts, 0) = lbl_1_rodata_15B60;
    FL(pts, 4) = lbl_1_rodata_15B60;
    FL(pts, 8) = lbl_1_rodata_15B60;
    FL(pts, 0xC) = lbl_1_rodata_15B60;
    for (n = 0; n < S32(PTR(*arg1, 0x20), 8); n++) {
        void* e = ((void**)PTR(PTR(*arg1, 0x20), 0x10))[n];
        s32 j;
        if (e != 0)
            S32(e, 4) = S32(e, 4) + 1;
        for (j = 0; j < S32(PTR(e, 0xC), 0xC); j++) {
            f32 p[3];
            s32 k;
            f32 dx;
            f32 dy;
            ((void (*)(void*, s32, void*))VFN(PTR(e, 0xC), 0x6C))(
                PTR(e, 0xC), j, p);
            if (arg2 != 0)
                fn_800A8D9C(arg2, p, p, 1);
            k = S32(self, 0x7C);
            dx = fabsf(p[0] - FL(pts, (k + 1) * 8));
            dy = fabsf(p[1] - FL(pts, (k + 1) * 8 + 4));
            if (dx + dy > lbl_1_rodata_15B64) {
                f32 ex = fabsf(p[0] - FL(pts, k * 8));
                f32 ey = fabsf(p[1] - FL(pts, k * 8 + 4));
                if (ex + ey > lbl_1_rodata_15B64) {
                    k++;
                    S32(self, 0x7C) = k;
                    FL(pts, (k + 1) * 8) = p[0];
                    FL(pts, (k + 1) * 8 + 4) = p[1];
                }
            }
        }
        if (e != 0) {
            S32(e, 4) = S32(e, 4) - 1;
            if ((S32(e, 4) & 0x7FFFFF) == 0)
                fn_800590E4(e);
        }
    }
    if (S32(self, 0x7C) < 2) {
        S32(self, 0x7C) = 0;
        return;
    }
    {
        s32 count = S32(self, 0x7C);
        PTR(self, 0x74) =
            ((void* (*)(void*, s32))VFN(PTR(self, 0), 0x1C))(PTR(self, 0),
                                                            count * 8);
        for (i = 0; i < count; i++) {
            FL(PTR(self, 0x74), i * 8) =
                FL(pts, i * 8 + 0x10) - FL(pts, 0x10);
            FL(PTR(self, 0x74), i * 8 + 4) =
                FL(pts, i * 8 + 0x14) - FL(pts, 0x14);
        }
    }
    {
        s32 count = S32(self, 0x7C);
        PTR(self, 0x78) =
            ((void* (*)(void*, s32))VFN(PTR(self, 0), 0x1C))(PTR(self, 0),
                                                            (count - 1) * 4);
        for (i = 0; i < count - 1; i++) {
            f32 ax = FL(PTR(self, 0x74), i * 8);
            f32 ay = FL(PTR(self, 0x74), i * 8 + 4);
            f32 bx = FL(PTR(self, 0x74), (i + 1) * 8);
            f32 by = FL(PTR(self, 0x74), (i + 1) * 8 + 4);
            f32 dx = bx - ax;
            f32 dy = by - ay;
            f32 a;
            if (dx != 0.0f)
                a = (f32)atan(dx / dy) * lbl_1_rodata_15B68;
            else
                a = lbl_1_rodata_15B6C;
            FL(PTR(self, 0x78), i * 4) = a;
        }
    }
    ((void (*)(void*, void*))VFN(PTR(self, 0), 0x2C))(PTR(self, 0), pts);
}

// 0xF5AE4: constructor of the HUD map widget.
// first word is data, the vtable pointer sits at +4
struct SceneObj {
    u32 unk0;
    virtual void v8();
    virtual void vC(void* a, void* b);
    virtual void v10(void* mgr);
};

extern "C" void* fn_1_F5AE4(u8* self, void* mgr) {
    void* scene;
    fn_1_EFBC4(self, mgr);
    PTR(self, 4) = lbl_1_data_14798;
    S32(self, 0x5C) = 0;
    S32(self, 0x60) = 0;
    fn_80007024(self + 0x64, (void*)fn_1_F5C50, (void*)fn_1_11228, 4, 2);
    S32(self, 0x70) = 0;
    fn_80007024(self + 0x74, (void*)fn_1_F5C4C, 0, 0x10, 2);
    FL(self, 0x6C) = lbl_1_rodata_15B70;
    FL(self, 0x74) = lbl_1_rodata_15B3C;
    FL(self, 0x78) = lbl_1_rodata_15B3C;
    FL(self, 0x7C) = lbl_1_rodata_15B40;
    FL(self, 0x80) = lbl_1_rodata_15B40;
    FL(self, 0x84) = lbl_1_rodata_15B40;
    FL(self, 0x88) = lbl_1_rodata_15B3C;
    FL(self, 0x8C) = lbl_1_rodata_15B40;
    FL(self, 0x90) = lbl_1_rodata_15B40;
    FL(self, 0x98) = lbl_1_rodata_15B3C;
    FL(self, 0x9C) = lbl_1_rodata_15B3C;
    U8(self, 0xB0) = 1;
    scene = lbl_1_bss_3AEC0;
    PTR(self, 0xA0) = fn_1_E56D0(scene, lbl_1_data_145A8 + 0x10C);
    ((SceneObj*)PTR(self, 0xA0))->v10(scene);
    ((SceneObj*)PTR(self, 0xA0))->vC(lbl_1_data_145A8 + 0x114, lbl_1_data_145A8 + 0x11C);
    fn_1_EDD8C(PTR(self, 0xA0), fn_1_9F9C(lbl_1_data_145A8 + 0x124, lbl_1_data_145A8 + 0x130));
    FL(self, 0xA4) = lbl_1_rodata_15B3C;
    FL(self, 0xA8) = lbl_1_rodata_15B3C;
    FL(self, 0xAC) = lbl_1_rodata_15B3C;
    return self;
}
