// REL unit .text 0xD2144..0xD25C8 (weapons/items): fn_1_D2144 (per-frame item
// state: returns 1 once its +0xDC timer runs out or nothing is pending) and
// fn_1_D233C (item effect spawn from a hit event, the sibling of fn_1_D2674).
//
// Offsets and call targets are verified from the retail asm
// (build/GCNE7D/main_rel/asm/auto/tu_0d2144.s). Every vtable access reads the
// vptr stored at +4 of the object and indexes it directly (lwz +4; lwz off).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

// 8-lane aggregate: lane 0 and lanes 4..7 are the live ones.
struct V8 {
    f32 f0;
    f32 pad1[3];
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
};

struct Rot {
    f32 scalar;     // 0x00
    f32 pad4[3];
    f32 vector[4];  // 0x10
};

struct Self {
    u8 pad0[4];
    void* f4;        // 0x04 vptr of the base sub-object
    u8 pad8[8];
    f32 x10;         // 0x10
    f32 y14;
    f32 z18;
    u8 pad1C[0x44];
    f32 f60;         // 0x60
    u8 pad64[0xC];
    f32 f70;         // 0x70
    f32 f74;
    f32 f78;
    f32 f7C;
    u8 pad80[4];
    s32 f84;         // 0x84 pending flag
    u8 pad88[4];
    u8 b8C;          // 0x8C
    u8 pad8D[0x37];
    u8 bC4;          // 0xC4
    u8 padC5[0xF];
    u8 bD4;          // 0xD4
    u8 padD5[3];
    void* fD8;       // 0xD8 handle
    s32 fDC;         // 0xDC timer
};

struct Eff {
    void* f0;        // 0x00 owner
    void* f4;        // 0x04 vptr (final base is lbl_1_data_11118)
    u16 h8;          // 0x08
    u8 pad0A[0x2];
    f32 x0C;         // 0x0C
    f32 y10;
    f32 z14;
    f32 w18;
    void* f1C;       // 0x1C handle
    f32 f20[4];      // 0x20..0x2C
    u8 b30;          // 0x30
    u8 pad31[3];
    u8 b34;          // 0x34
    u8 b35;          // 0x35
};

struct TimeInner {
    u8 pad0[8];
    s32 f8;          // 0x08
};

struct TimeHolder {
    u8 pad0[4];
    TimeInner* f4;   // 0x04
};

struct Bss730 {
    u8 pad0[0x54];
    void* f54;       // 0x54
};

struct Engine {
    u8 pad0[0x220];
    f32 f220;        // 0x220
    f32 f224;        // 0x224
};

extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_48F78;
extern char lbl_1_data_11118[];
extern f32 lbl_1_rodata_15640;
extern f32 lbl_1_rodata_15644;
extern f64 lbl_1_rodata_15648;
extern f32 lbl_1_rodata_15650;
extern f32 lbl_1_rodata_1563C;

extern "C" u8 fn_1_CFF2C(void* self);
extern "C" s32 fn_1_2DD7C(void* mgr, void** out, s32 max, f32* center, unsigned int mask,
                          u8 type, f32 radius);
extern "C" void fn_1_DE72C(void* self);
extern "C" void fn_1_DC264(void* self);
extern "C" void fn_1_D2A34(void* self);
extern "C" void* fn_1_136A10(void* pools, s32 index);
extern "C" void fn_1_1698D0(void* manager, void* object);
extern "C" void fn_1_5AF9C(void* out, void* vector, void* rotation);
extern "C" void fn_1_D25C8(f32* out, V8* in);
extern "C" void fn_1_E0280(void* self, void* a2, f32 radius);
extern "C" double cos(double x);
extern "C" double sin(double x);

// Calls the virtual at `off` of the vptr stored at +4 of obj, with one s32.
static void vcall4_s32(void* obj, u32 off, s32 arg) {
    void** vt = *(void***)((u8*)obj + 4);
    ((void (*)(void*, s32))vt[off / 4])(obj, arg);
}

// Same, with no argument besides obj.
static void vcall4_void(void* obj, u32 off) {
    void** vt = *(void***)((u8*)obj + 4);
    ((void (*)(void*))vt[off / 4])(obj);
}

extern "C" s32 fn_1_D2144(Self* self) {
    if (fn_1_CFF2C(self) != 0 ||
        ((u8(*)(void*))((void**)self->f4)[0x30 / 4])(self) == 0) {
        if (self->fDC > 0) {
            self->fDC -= ((TimeHolder*)lbl_1_bss_84C0)->f4->f8;
            if (self->fDC > 0) {
                return 0;
            }
        }
        return 1;
    }
    if (self->b8C == 0 && self->bC4 == 0) {
        return 0;
    }

    void* out[0x10];
    s32 n = fn_1_2DD7C(lbl_1_bss_967C, out, 0x10, &self->x10, 0x18, 0xFF,
                       lbl_1_rodata_1563C);
    if (n <= 1) {
        return 0;
    }

    u8 pending = 0;
    for (s32 i = 0; i < n; i++) {
        void* obj = out[i];
        if (obj == self) {
            continue;
        }
        switch (((u8*)obj)[8]) {
        case 30:
            vcall4_s32(obj, 0x34, 0);
            fn_1_DE72C(obj);
            pending = 1;
            break;
        case 29:
            vcall4_s32(obj, 0x34, 0);
            fn_1_DC264(obj);
            pending = 1;
            break;
        case 34:
            vcall4_s32(obj, 0x34, 0);
            fn_1_D2A34(obj);
            pending = 1;
            break;
        case 41:
            vcall4_s32(obj, 0x34, 0);
            pending = 1;
            break;
        }
    }
    if (pending != 0) {
        vcall4_s32(self, 0x34, 0);
    }
    return 0;
}

extern "C" void fn_1_D233C(Self* self, void* event) {
    if (self->f84 != 0) {
        return;
    }
    if (!((u8(*)(void*))((void**)self->f4)[0x30 / 4])(self)) {
        return;
    }
    vcall4_s32(self, 0x34, 0);
    vcall4_void(event, 0x34);

    V8 vec;
    vec.f0 = self->f60;
    vec.f4 = self->f70;
    vec.f5 = self->f74;
    vec.f6 = self->f78;
    vec.f7 = self->f7C;
    vec.pad1[0] = vec.pad1[1] = vec.pad1[2] = 0.0f;  // unread in retail

    // 90-degree rotation about X: scalar cos, vector (k0, k1, k1) * sin.
    Rot rot;
    rot.scalar = (f32)cos(lbl_1_rodata_15648);
    f32 s = (f32)sin(lbl_1_rodata_15648);
    rot.vector[0] = lbl_1_rodata_15640 * s;
    rot.vector[1] = lbl_1_rodata_15644 * s;
    rot.vector[2] = lbl_1_rodata_15644 * s;
    rot.vector[3] = 0.0f;  // retail leaves this lane uninitialised

    V8 transformed;  // dead in retail too; the call is kept for fidelity
    fn_1_5AF9C(&transformed, &vec, &rot);

    u8 flag = self->bD4;
    void* handle = self->fD8;
    f32 extra[4];
    fn_1_D25C8(extra, &vec);

    void* mgr = ((Bss730*)lbl_1_bss_730)->f54;
    void* owner = fn_1_136A10(mgr, 1);
    void** ownerVt = *(void***)owner;
    Eff* eff = (Eff*)((void* (*)(void*, s32))ownerVt[0x1C / 4])(owner, 0x38);
    if (eff) {
        eff->f0 = owner;
        eff->h8 = 8;
        eff->f4 = (void*)lbl_1_data_11118;  // last of the base vptr writes
        eff->x0C = self->x10;
        eff->y10 = self->y14;
        eff->z14 = self->z18;
        eff->w18 = lbl_1_rodata_15650;
        eff->f1C = handle;
        eff->f20[0] = extra[0];
        eff->f20[1] = extra[1];
        eff->f20[2] = extra[2];
        eff->f20[3] = extra[3];
        eff->b30 = flag;
        eff->b34 = 0;
        eff->b35 = 0;
    }
    Engine* eng = (Engine*)lbl_1_bss_3ECE4;
    f32 speed = self->bD4 ? eng->f224 : eng->f220;
    fn_1_E0280(eff, 0, speed);  // retail passes a null second argument here
    eff->b35 = 1;
    fn_1_1698D0(lbl_1_bss_48F78, eff);
}
