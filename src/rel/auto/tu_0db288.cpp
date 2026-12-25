// main_rel unit .text 0xDB288-0xDBBAC (weapons, power-ups: two functions).
//
// fn_1_DB288 walks five entry lists of the weapon table (fetched through
// fn_1_196CF0 and gated by fn_8005A5AC). Each entry that passes its test gets a
// rotation quad built from cos/sin of its angle and is handed to the placement
// helpers (fn_1_C5E28 / fn_1_C699C, or fn_1_DB0F0 for the flagged list), then
// the matching counter in self is bumped; the last three lists go to
// fn_1_D81C8 / fn_1_D8404 / fn_1_D8CA0 / fn_1_D8E74 and fn_1_D8A7C runs between
// them.
//
// fn_1_DB8D8 builds a start/end pair from the rotation of (0,0,1) (fn_1_17E3C)
// and the position argument, tests it against the world object at +0x74 with
// fn_1_233D10 and writes the resulting 4-float point into out.
//
// Offsets, call targets and argument registers are from the retail asm. Two
// retail quirks are kept as written: the quaternion slots that retail never
// writes (quad[1..3], quad[7]) are zeroed here, and the float argument
// passed to fn_1_233D10 is the value that sits in f2 at each call site.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "include/fake_tgmath.h"

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

#define PTRAT(p, off) (*(void**)((u8*)(p) + (off)))
#define S32AT(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((u8*)(p) + (off)))
#define U8AT(p, off) (*(u8*)((u8*)(p) + (off)))

extern "C" {

double cos(double x);
double sin(double x);

extern void* lbl_1_bss_27C0;   // gameplay object, read per entry
extern void* lbl_1_bss_3ECF0;  // +0x8 holds the scale for fn_1_DB0F0
extern void* lbl_1_bss_4A12C;
extern void* lbl_1_bss_4A184;
extern void* lbl_1_bss_4A1B8;
extern void* lbl_1_bss_4A1D0;
extern void* lbl_1_bss_4A224;
extern void* lbl_1_bss_60E68;  // holder; world object at +0x74
extern void* lbl_1_bss_730;    // holder; allocator at +0x54
extern void* lbl_1_bss_967C;
extern f32 lbl_1_rodata_15718;
extern f32 lbl_1_rodata_1571C;
extern f32 lbl_1_rodata_15728;
extern f32 lbl_1_rodata_15750;
extern f32 lbl_1_rodata_15764;
extern f32 lbl_1_rodata_15768;

void* fn_1_196CF0(void* scene, void* type, s32 index);
u8 fn_8005A5AC(void* object, void* type);
void* fn_1_136A10(void* heap, s32 flag);
void* fn_1_C5E28(void* handle, f32* pos, f32* quat, s32 idx);
void* fn_1_C699C(void* handle, f32* pos, f32* quat);
void fn_1_2D6E8(void* a, void* b);
void fn_1_DB0F0(void* self, f32* vec, f32* quat, f32 scale);
void* fn_1_D81C8(void* self, void* elem);
void* fn_1_D8404(void* self, void* elem);
void* fn_1_D8A7C(void* self);
void* fn_1_D8CA0(void* self, void* elem);
void* fn_1_D8E74(void* self, void* elem);
void fn_1_17E3C(f32* out, f32* rot, f32* v);
s32 fn_1_233D10(void* world, f32* start, f32* end, u32 a, u32 b, f32 radius, f32 fw);

// q[0] = cos(angle), q[4..6] = sin(angle) * axis (the layout the callees read).
static void rot_quad(f32 angle, const f32* axis, f32* q) {
    // double overload on purpose: fake_tgmath's cos(float) would call cosf.
    f32 c = (f32)cos((double)angle);
    f32 s = (f32)sin((double)angle);
    q[0] = c;
    q[4] = axis[0] * s;
    q[5] = axis[1] * s;
    q[6] = axis[2] * s;
}

// Returns the list handle when fn_1_196CF0 finds it and fn_8005A5AC accepts it.
static void* gate(void* scene, void* type) {
    void* h = fn_1_196CF0(scene, type, 0);
    if (h != 0 && fn_8005A5AC(h, type) != 0) {
        return h;
    }
    return 0;
}

// Entry path shared by the flagged list and the switch: rotation quad at
// quad base 0x90 (retail), placed through fn_1_C699C.
static void emit_c699c(void* self, u8* e) {
    f32 pos[4] = {F32AT(e, 0x0), F32AT(e, 0x4), F32AT(e, 0x8), 0.0f};
    f32 axis[3] = {F32AT(e, 0xC), F32AT(e, 0x10), F32AT(e, 0x14)};
    f32 q[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    rot_quad(lbl_1_rodata_15718 * F32AT(e, 0x18), axis, q);
    void* hd = fn_1_136A10(PTRAT(lbl_1_bss_730, 0x54), 1);
    void* res = fn_1_C699C(hd, pos, q);
    fn_1_2D6E8(lbl_1_bss_967C, res);
    S32AT(self, 0x18) += 1;
}

void fn_1_DB288(void* self, void* scene) {
    void* h;
    s32 i;
    s32 off;

    // List A: entries with obj+0x54 == 0 and obj+0x58 == 2 are placed with fn_1_C5E28.
    h = gate(scene, lbl_1_bss_4A224);
    if (h != 0) {
        for (i = 0, off = 0; i < S32AT(PTRAT(h, 8), 0x8); i++, off += 0x20) {
            u8* e = (u8*)PTRAT(PTRAT(h, 8), 0x10) + off;
            if (S32AT(lbl_1_bss_27C0, 0x54) == 0 && S32AT(lbl_1_bss_27C0, 0x58) == 2) {
                f32 pos[4] = {F32AT(e, 0x4), F32AT(e, 0x8), F32AT(e, 0xC), 0.0f};
                f32 axis[3] = {F32AT(e, 0x10), F32AT(e, 0x14), F32AT(e, 0x18)};
                f32 q[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
                rot_quad(lbl_1_rodata_15718 * F32AT(e, 0x1C), axis, q);
                void* hd = fn_1_136A10(PTRAT(lbl_1_bss_730, 0x54), 1);
                void* res = fn_1_C5E28(hd, pos, q, S32AT(e, 0x0));
                fn_1_2D6E8(lbl_1_bss_967C, res);
                S32AT(self, 0x1C) += 1;
            }
        }
    }

    // List B: flagged entries are re-placed with fn_1_DB0F0 and their flag cleared.
    h = gate(scene, lbl_1_bss_4A1D0);
    if (h != 0) {
        for (i = 0, off = 0; i < S32AT(PTRAT(h, 8), 0x8); i++, off += 0x20) {
            u8* e = (u8*)PTRAT(PTRAT(h, 8), 0x10) + off;
            if (U8AT(e, 0x1C) != 0) {
                f32 vec[4] = {F32AT(e, 0x0), F32AT(e, 0x4), F32AT(e, 0x8), 0.0f};
                f32 axis[3] = {F32AT(e, 0xC), F32AT(e, 0x10), F32AT(e, 0x14)};
                f32 q[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
                rot_quad(lbl_1_rodata_15718 * F32AT(e, 0x18), axis, q);
                fn_1_DB0F0(self, vec, q, F32AT(lbl_1_bss_3ECF0, 0x8));
                F32AT(e, 0x0) = vec[0];
                F32AT(e, 0x4) = vec[1];
                F32AT(e, 0x8) = vec[2];
                U8AT(e, 0x1C) = 0;
            }
            {
                s32 t = S32AT(lbl_1_bss_27C0, 0x54);
                s32 k = S32AT(lbl_1_bss_27C0, 0x58);
                if ((t == 0 && k == 5) || (t == 3 && k == 0xB) || (t == 4 && k == 0x11)) {
                    emit_c699c(self, e);
                }
            }
        }
    }

    // List C: fn_1_D81C8 per entry (stride 0x2C), then fn_1_D8A7C.
    h = gate(scene, lbl_1_bss_4A184);
    if (h != 0) {
        for (i = 0, off = 0; i < S32AT(PTRAT(h, 8), 0x8); i++, off += 0x2C) {
            fn_1_D81C8(self, (u8*)PTRAT(PTRAT(h, 8), 0x10) + off);
        }
    }
    fn_1_D8A7C(self);

    // List D: fn_1_D8404 per entry (stride 0x20).
    h = gate(scene, lbl_1_bss_4A1B8);
    if (h != 0) {
        for (i = 0, off = 0; i < S32AT(PTRAT(h, 8), 0x8); i++, off += 0x20) {
            fn_1_D8404(self, (u8*)PTRAT(PTRAT(h, 8), 0x10) + off);
        }
    }

    // List E: fn_1_D8CA0 over the +0xC sub-list (stride 0x20), then fn_1_D8E74 over
    // the +0x8 sub-list (stride 0x1C).
    h = gate(scene, lbl_1_bss_4A12C);
    if (h != 0) {
        for (i = 0, off = 0; i < S32AT(PTRAT(h, 0xC), 0x8); i++, off += 0x20) {
            fn_1_D8CA0(self, (u8*)PTRAT(PTRAT(h, 0xC), 0x10) + off);
        }
        for (i = 0, off = 0; i < S32AT(PTRAT(h, 8), 0x8); i++, off += 0x1C) {
            fn_1_D8E74(self, (u8*)PTRAT(PTRAT(h, 8), 0x10) + off);
        }
    }
}

void fn_1_DB8D8(void* unused, f32* out, f32* rot, f32* pos, f32 s) {
    void* world = PTRAT(lbl_1_bss_60E68, 0x74);
    f32 vin[3] = {lbl_1_rodata_15728, lbl_1_rodata_15728, lbl_1_rodata_1571C};
    f32 v[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    f32 k1 = lbl_1_rodata_15750 * s;
    f32 c0, c1, c2;
    f32 start[4], end[4], start2[4], end2[4];
    f32 k2, k3;
    s32 i;

    (void)unused;
    fn_1_17E3C(v, rot, vin);
    c0 = v[0] * k1 + out[0];
    c1 = v[1] * k1 + out[1];
    c2 = v[2] * k1 + out[2];
    start[0] = c0;
    start[1] = c1;
    start[2] = c2;
    start[3] = v[3];
    end[0] = c0 + pos[0];
    end[1] = c1 + pos[1];
    end[2] = c2 + pos[2];
    end[3] = v[3];

    if (fn_1_233D10(world, start, end, 0, 0, s, start[2]) != 0) {
        k2 = lbl_1_rodata_15764 * s;
        end[0] = F32AT(world, 0x40) * k2 + F32AT(world, 0x30);
        end[1] = F32AT(world, 0x44) * k2 + F32AT(world, 0x34);
        end[2] = F32AT(world, 0x48) * k2 + F32AT(world, 0x38);
        end[3] = F32AT(world, 0x4C);
    }

    k3 = lbl_1_rodata_15768;
    start2[0] = end[0];
    start2[1] = end[1];
    start2[2] = end[2];
    start2[3] = end[3];
    end2[0] = end[0] + v[0] * k3;
    end2[1] = end[1] + v[1] * k3;
    end2[2] = end[2] + v[2] * k3;
    end2[3] = v[3];

    if (fn_1_233D10(world, start2, end2, 0, 0, s, end2[1]) != 0) {
        for (i = 0; i < 4; i++) {
            end2[i] = F32AT(world, 0x30 + i * 4);
        }
    }
    for (i = 0; i < 4; i++) {
        out[i] = end2[i];
    }
}

} // extern "C"
