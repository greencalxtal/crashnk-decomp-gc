// REL unit .text 0x8C68C..0x8DF14 (cold census, Kart physics): the kart state
// machine switch (fn_1_8C68C / fn_1_8C9C8), the per-frame pickup and trigger
// volume scan (fn_1_8CA08), the ground probe (fn_1_8D224), the input latch
// (fn_1_8D698), the speed/acceleration table blend (fn_1_8D960), the surface
// sample update (fn_1_8DD48) and a countdown (fn_1_8DE90).
//
// EQUIVALENT, not matching (see the equivalents table): same calls, call
// arguments and field offsets as retail; mwcc register allocation, the
// unrolled recursion of fn_1_8C68C and the fused multiply-adds are not
// reproduced.
//
// Every call argument count and field offset was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_08c68c.s).

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" u8 lbl_1_bss_2025C[];
extern "C" void* lbl_1_bss_1FE10;
extern "C" void* lbl_1_bss_23338;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_4A10C;
extern "C" void* lbl_1_bss_60E68;
extern "C" void* lbl_1_bss_B130;
extern "C" u8 lbl_1_rodata_180[];

extern "C" s32 __ptmf_test(void*);
extern "C" double cos(double);
extern "C" double sin(double);

extern "C" u8 fn_1_13AD88(void*, void*);
extern "C" u8 fn_1_13AF40(void*, void*, void*);
extern "C" void fn_1_17E3C(void*, void*, void*);
extern "C" s32 fn_1_197064(void*, s32, void*);
extern "C" u8 fn_1_232BAC(void*, void*, void*, s32, s32);
extern "C" void fn_1_290890(void*, f32, f32, f32);
extern "C" void fn_1_293394(void*);
extern "C" void fn_1_37C78(void*, void*);
extern "C" u8 fn_1_56EDC(void*);
extern "C" void fn_1_64784(void*);
extern "C" void fn_1_6554C(void*);
extern "C" void fn_1_91F90(void*, s32);
extern "C" void fn_1_92038(void*, s32, void*, f32);
extern "C" void fn_1_921F8(void*, s32);
extern "C" void fn_1_94584(void*, s32);
extern "C" void fn_1_94B3C(void*, s32);
extern "C" u8 fn_1_A17F8(void*, s32);
extern "C" u8 fn_1_C15BC(void*, s32);
extern "C" u8 fn_1_C15DC(void*, s32);
extern "C" s32 fn_8005A5AC(void*, void*);

// Per-state table at lbl_1_bss_2025C, 0x24 bytes per state: +0x00 enter
// handler (member function pointer returning the next state, 0 = stay),
// +0x18 exit handler (returns 0 to veto the switch).
struct Kart {
    virtual void dummy();
};
typedef u8 (Kart::*EnterFn)(s32, s32);
typedef u8 (Kart::*ExitFn)(s32);

// State switch: runs the exit handler of the old state, then the enter
// handler of the new one; a non-zero result chains to that state. Retail
// inlines the first four chain steps and recurses for the fifth.
extern "C" void fn_1_8C68C(void* self, s32 state, s32 arg) {
    for (;;) {
        s32 old = S32(self, 0x3E0);
        S32(self, 0x3E0) = state;
        u8* exitp = lbl_1_bss_2025C + old * 0x24 + 0x18;
        if (__ptmf_test(exitp) != 0) {
            ExitFn f = *(ExitFn*)exitp;
            if ((((Kart*)self)->*f)(state) == 0) {
                S32(self, 0x3E0) = old;
                return;
            }
        }
        u8* enterp = lbl_1_bss_2025C + state * 0x24;
        if (__ptmf_test(enterp) == 0) {
            return;
        }
        EnterFn g = *(EnterFn*)enterp;
        u8 next = (((Kart*)self)->*g)(old, arg);
        if (next == 0) {
            return;
        }
        S32(self, 0x3E0) = 0;
        state = next;
        arg = 0;
    }
}

// Tail call: the third argument is whatever the caller left in r5.
extern "C" void fn_1_8C9C8(void* self, s32 state, s32 arg) {
    if (PTR(self, 0x38) != 0 || (u32)(state - 2) <= 3u || state == 6) {
        fn_1_8C68C(self, state, arg);
    }
}

extern "C" void fn_1_8CA08(void* self) {
    void* drv = PTR(self, 0x38);
    if (drv == 0) {
        return;
    }
    static const f32 one = 1.0f;
    u8* tbl = (u8*)lbl_1_bss_B130;
    void* hit = 0;  // sp14: out pointer (entry whose +0 is the object)
    f32 pos[3];     // spAC
    {
        u8* col = (u8*)PTR(*(void**)PTR(self, 0x2C), 0x94);
        pos[0] = F32(col, 0x30);
        pos[1] = F32(col, 0x34);
        pos[2] = F32(col, 0x38);
    }
    if (fn_1_13AF40(PTR(tbl, 0x30), &hit, pos) != 0) {
        fn_1_94B3C(self, S32(*(void**)hit, 0x40));
        u8* col = (u8*)PTR(*(void**)PTR(self, 0x2C), 0x94);
        pos[0] = F32(col, 0x30);
        pos[1] = F32(col, 0x34);
        pos[2] = F32(col, 0x38);
    }
    if (PTR(self, 0x38) != 0) {
        s32 kind = S32(self, 0x420);
        u8 on;
        switch (kind) {
            case 13: on = fn_1_A17F8(lbl_1_bss_23338, 0); break;
            case 14: on = fn_1_A17F8(lbl_1_bss_23338, 1); break;
            case 25: on = fn_1_A17F8(lbl_1_bss_23338, 2); break;
            case 26: on = fn_1_A17F8(lbl_1_bss_23338, 3); break;
            default: on = 0; break;
        }
        if (on != 0) {
            if (F32(self, 0x4C8) > 0.0f && U8(self, 0x4D8) != 0) {
                fn_1_921F8(self, 6);
            } else if (S32(self, 0x3E0) != 4 && F32(self, 0x3F4) < 0.1f) {
                fn_1_92038(self, 6, (void*)&one, one);
                U8(self, 0x4D8) = 1;
            } else {
                U8(self, 0x4D8) = 0;
            }
        } else if (U8(self, 0x402) != 0) {
            U8(self, 0x4D8) = 0;
        }
    }
    if (PTR(self, 0x554) != 0) {
        if (fn_1_13AD88(PTR(self, 0x554), pos) != 0) {
            if (F32(self, 0x4C8) > 0.0f) {
                fn_1_921F8(self, 6);
            } else if (S32(self, 0x3E0) != 4 && F32(self, 0x3F4) < 0.1f) {
                fn_1_92038(self, 6, (void*)&one, one);
            }
        } else {
            PTR(self, 0x554) = 0;
        }
    } else if (fn_1_13AF40(PTR(tbl, 0x10), &hit, pos) != 0) {
        PTR(self, 0x554) = *(void**)hit;
        if (S32(self, 0x3E0) != 4) {
            fn_1_92038(self, 6, (void*)&one, one);
        }
    }
    if (U8(self, 0x428) != 0) {
        if (fn_1_13AF40(PTR(tbl, 0x24), &hit, pos) != 0) {
            fn_1_91F90(self, 0);
        }
    } else if (fn_1_13AF40(PTR(tbl, 0x20), &hit, pos) != 0) {
        fn_1_91F90(self, 1);
    }
    if (PTR(self, 0x558) != 0) {
        if (fn_1_13AD88(PTR(self, 0x558), pos) == 0) {
            PTR(self, 0x558) = 0;
            F32(self, 0x460) = one;
        }
    } else if (fn_1_13AF40(PTR(tbl, 0x28), &hit, pos) != 0) {
        PTR(self, 0x558) = *(void**)hit;
        S32(self, 0x460) = S32(*(void**)hit, 0x40);  // int bits copied via a stack slot, as retail
    }
    if (PTR(self, 0x560) != 0) {
        if (fn_1_13AD88(PTR(self, 0x560), pos) == 0) {
            PTR(self, 0x560) = 0;
            fn_1_94584(self, -1);
        }
    } else if (fn_1_13AF40(PTR(tbl, 0x2C), &hit, pos) != 0) {
        PTR(self, 0x560) = *(void**)hit;
        fn_1_94584(self, S32(*(void**)hit, 0x40));
    }
    if (!(S32(drv, 0x38) & 2)) {
        if (fn_1_13AF40(PTR(tbl, 0x14), &hit, pos) != 0) {
            U8(drv, 0x204) = 1;
            U8(drv, 0x206) = 0;
        }
        if (PTR(self, 0x55C) != 0) {
            if (fn_1_13AD88(PTR(self, 0x55C), pos) == 0) {
                PTR(self, 0x55C) = 0;
                if (S32(drv, 0x170) != 0) {
                    U8(drv, 0x205) = 0;
                    fn_1_6554C(drv);
                }
            }
        } else if (fn_1_13AF40(PTR(tbl, 0x18), &hit, pos) != 0) {
            u8 ok = 0;
            if (S32(drv, 0x170) != 0) {
                U8(drv, 0x205) = 1;
                fn_1_6554C(drv);
                ok = 1;
            }
            if (ok != 0) {
                PTR(self, 0x55C) = *(void**)hit;
            }
        }
        if (fn_1_13AF40(PTR(tbl, 0x1C), &hit, pos) != 0) {
            fn_1_64784(drv);
        }
    }
    if (PTR(self, 0x568) != 0) {
        if (fn_1_13AD88(PTR(self, 0x568), pos) == 0) {
            PTR(self, 0x568) = 0;
        } else {
            u8* vol = (u8*)PTR(PTR(self, 0x568), 0x40);
            f32 nx, ny, nz;  // plane normal
            f32 cx, cy, cz;  // plane point
            f32 limit;       // half thickness (negated)
            // Retail reads f27 (never written) and, on the box branch, f28
            // (never written) as the fourth lane; 0 is used for both.
            f32 w = 0.0f;
            f32 f27 = 0.0f;
            if (((u32)vol & 1) != 0) {
                u8* v = (u8*)((u32)vol & ~1u);
                nx = 0.0f;
                ny = 0.0f;
                nz = 1.0f;
                limit = 0.5f * -F32(v, 0x20);
                cx = F32(v, 0x0C);
                cy = F32(v, 0x10);
                cz = F32(v, 0x14);
            } else {
                f32 ax = F32(vol, 0x0C);
                f32 ay = F32(vol, 0x10);
                f32 az = F32(vol, 0x14);
                f32 half = 0.5f * F32(vol, 0x18);
                f32 c = (f32)cos((double)half);
                f32 s = (f32)sin(half);
                f32 q[4];
                q[0] = c;
                q[1] = ax * s;
                q[2] = ay * s;
                q[3] = az * s;
                f32 z[3];
                z[0] = 0.0f;
                z[1] = 0.0f;
                z[2] = 1.0f;
                f32 out[4];
                fn_1_17E3C(out, q, z);
                nx = out[0];
                ny = out[1];
                nz = out[2];
                w = out[3];
                limit = 0.5f * -F32(vol, 0x30);
                cx = F32(vol, 0x1C);
                cy = F32(vol, 0x20);
                cz = F32(vol, 0x24);
            }
            void* body = *(void**)PTR(self, 0x2C);
            u8* col = (u8*)PTR(body, 0x94);
            f32 px = F32(col, 0x30);
            f32 py = F32(col, 0x34);
            f32 pz = F32(col, 0x38);
            f32 d = (((px - cx) * nx + (py - cy) * ny) + (pz - cz) * nz) - F32(self, 0x5C);
            if (d < limit) {
                f32 pen = limit - d;
                f32 npx = pen * nx + px;
                f32 npy = pen * ny + py;
                f32 npz = pen * nz + pz;
                F32(col, 0x30) = npx;
                F32(col, 0x34) = npy;
                F32(col, 0x38) = npz;
                F32(col, 0x3C) = f27;
                F32(col, 0x150) = F32(col, 0x30);
                F32(col, 0x154) = F32(col, 0x34);
                F32(col, 0x158) = F32(col, 0x38);
                F32(col, 0x15C) = F32(col, 0x3C);
                F32(col, 0x104) = F32(col, 0x30);
                F32(col, 0x108) = F32(col, 0x34);
                F32(col, 0x10C) = F32(col, 0x38);
                fn_1_290890(col, npx, npy, npz);
                fn_1_293394(col);
                void* b2 = *(void**)PTR(self, 0x2C);
                f32 vx = F32(b2, 0x40);
                f32 vy = F32(b2, 0x44);
                f32 vz = F32(b2, 0x48);
                f32 k = -((nx * vx + ny * vy) + nz * vz);
                f32 nv[4];
                nv[0] = nx * k + vx;
                nv[1] = ny * k + vy;
                nv[2] = nz * k + vz;
                nv[3] = w;
                fn_1_37C78(b2, nv);
            }
        }
    } else if (fn_1_13AF40(PTR(tbl, 0x38), &hit, pos) != 0) {
        PTR(self, 0x568) = *(void**)hit;
    }
}

// Retail also receives a second float argument in f2 (stored to 0x41C on the
// no-ground path); the caller never sets it, so it is read uninitialised.
extern "C" void fn_1_8D224(void* self, f32 unused, f32 f2) {
    if (U8(self, 0x402) != 0) {
        f32 x = F32(self, 0x410);
        f32 y = F32(self, 0x414);
        f32 z = F32(self, 0x418);
        f32 len2 = x * x + y * y + z * z;
        if (len2 > 0.0f) {
            len2 = sqrtf(len2);
        }
        if (len2 != 0.0f) {
            f32 inv = 1.0f / len2;
            F32(self, 0x410) = F32(self, 0x410) * inv;
            F32(self, 0x414) = F32(self, 0x414) * inv;
            F32(self, 0x418) = F32(self, 0x418) * inv;
        }
        PTR(self, 0x424) = (u8*)lbl_1_bss_1FE10 + (S32(self, 0x420) * 0x2C + 4);
    } else {
        S32(self, 0x420) = 0;
        if (U8(self, 0x428) != 0) {
            u8* body = (u8*)*(void**)PTR(self, 0x2C);
            u8* probe = (u8*)PTR(lbl_1_bss_60E68, 0x74);
            f32 to[4];
            f32 from[4];
            to[0] = F32(body, 0x20) * -10.0f;
            to[1] = F32(body, 0x24) * -10.0f;
            to[2] = F32(body, 0x28) * -10.0f;
            to[3] = F32(body, 0x2C);
            u8* col = (u8*)PTR(body, 0x94);
            to[0] = to[0] + F32(col, 0x30);
            to[1] = to[1] + F32(col, 0x34);
            to[2] = to[2] + F32(col, 0x38);
            F32(self, 0x410) = F32(body, 0x20);
            F32(self, 0x414) = F32(body, 0x24);
            F32(self, 0x418) = F32(body, 0x28);
            F32(self, 0x41C) = F32(body, 0x2C);
            u8* c2 = (u8*)PTR(*(void**)PTR(self, 0x2C), 0x94);
            from[0] = F32(c2, 0x30);
            from[1] = F32(c2, 0x34);
            from[2] = F32(c2, 0x38);
            from[3] = F32(c2, 0x3C);
            if (fn_1_232BAC(probe, from, to, 0, 0) != 0) {
                s32 kind = S32(probe, 0x54);
                if (kind >= 0x18 && kind <= 0x1A) {
                    F32(self, 0x410) = F32(probe, 0x40);
                    F32(self, 0x414) = F32(probe, 0x44);
                    F32(self, 0x418) = F32(probe, 0x48);
                    F32(self, 0x41C) = F32(probe, 0x4C);
                }
            }
        } else {
            F32(self, 0x410) = 0.0f;
            F32(self, 0x414) = 0.0f;
            F32(self, 0x418) = 1.0f;
            F32(self, 0x41C) = f2;
            if (S32(self, 0x3E0) != 4 && F32(self, 0x490) <= 0.0f) {
                u8* body = (u8*)*(void**)PTR(self, 0x2C);
                u8* probe = (u8*)PTR(lbl_1_bss_60E68, 0x74);
                f32 to[4];
                f32 from[4];
                f32 k = -F32(self, 0x50);
                to[0] = F32(body, 0x20) * k;
                to[1] = F32(body, 0x24) * k;
                to[2] = F32(body, 0x28) * k;
                to[3] = F32(body, 0x2C);
                u8* col = (u8*)PTR(body, 0x94);
                from[0] = F32(col, 0x30);
                from[1] = F32(col, 0x34);
                from[2] = F32(col, 0x38);
                from[3] = F32(col, 0x3C);
                to[0] += from[0];
                to[1] += from[1];
                to[2] += from[2];
                if (fn_1_232BAC(probe, from, to, 0, 0) != 0) {
                    s32 kind = S32(probe, 0x54);
                    if (kind >= 1 && kind <= 0x18) {
                        U8(self, 0x402) = 1;
                        F32(self, 0x410) = F32(probe, 0x40);
                        F32(self, 0x414) = F32(probe, 0x44);
                        F32(self, 0x418) = F32(probe, 0x48);
                        F32(self, 0x41C) = F32(probe, 0x4C);
                        S32(self, 0x420) = S32(probe, 0x54);
                        PTR(self, 0x424) = (u8*)lbl_1_bss_1FE10 + (S32(self, 0x420) * 0x2C + 4);
                    }
                }
            }
        }
    }
    void* drv = PTR(self, 0x38);
    if (drv != 0) {
        if (fn_1_C15BC(PTR(drv, 0x88), 0xF) != 0) {
            S32(self, 0x420) = 0x16;
            PTR(self, 0x424) = (u8*)lbl_1_bss_1FE10 + (S32(self, 0x420) * 0x2C + 4);
        }
        if (fn_1_C15BC(PTR(PTR(self, 0x38), 0x88), 0xA) != 0 &&
            fn_1_C15DC(PTR(PTR(self, 0x38), 0x88), 0xA) != 0) {
            S32(self, 0x420) = 0x16;
            PTR(self, 0x424) = (u8*)lbl_1_bss_1FE10 + (S32(self, 0x420) * 0x2C + 4);
        }
    }
}

extern "C" void fn_1_8D698(void* self) {
    void* drv = PTR(self, 0x38);
    u8* in;
    if (drv != 0) {
        in = (u8*)drv + 0x5C;
    } else {
        in = (u8*)PTR(self, 0x3C) + 0x894;
    }
    F32(self, 0x3E4) = F32(in, 0x00);
    F32(self, 0x3E8) = F32(in, 0x04);
    F32(self, 0x3EC) = F32(in, 0x08);
    F32(self, 0x3F4) = F32(in, 0x10);
    if (S32(self, 0x3E0) == 3 || F32(self, 0x54C) > F32(self, 0x394)) {
        f32 a = F32(in, 0x0C);
        f32 b = F32(in, 0x10);
        F32(self, 0x3F0) = (a > b) ? a : b;
        F32(self, 0x3F4) = 0.0f;
    } else {
        F32(self, 0x3F0) = F32(in, 0x0C);
    }
    if (U8(in, 0x14) != 0) {
        U8(self, 0x3F9) = (U8(self, 0x3F8) == 0);
        U8(self, 0x3F8) = 1;
    } else {
        U8(self, 0x3F9) = 0;
        U8(self, 0x3F8) = 0;
    }
    if (U8(in, 0x15) != 0) {
        U8(self, 0x3FB) = (U8(self, 0x3FA) == 0);
        U8(self, 0x3FA) = 1;
    } else {
        U8(self, 0x3FB) = 0;
        U8(self, 0x3FA) = 0;
    }
    U8(self, 0x400) = U8(self, 0x3FE);
    U8(self, 0x401) = U8(self, 0x3FF);
    U8(self, 0x3FE) = (F32(self, 0x3EC) > 0.0f);
    U8(self, 0x3FF) = (F32(self, 0x3F4) > 0.0f);
    U8(self, 0x3FC) = ((U8(self, 0x3FE) & (U8(self, 0x400) == 0)) != 0);
    U8(self, 0x3FD) = ((U8(self, 0x3FF) & (U8(self, 0x401) == 0)) != 0);
    drv = PTR(self, 0x38);
    if (drv != 0) {
        if (fn_1_C15BC(PTR(drv, 0x88), 0xD) != 0) {
            F32(self, 0x3E4) = 0.0f;
            F32(self, 0x3E8) = 0.0f;
        } else {
            void* d2 = PTR(self, 0x38);
            if ((S32(d2, 0x38) & 2) && fn_1_C15BC(PTR(d2, 0x88), 0xB) != 0 &&
                fn_1_C15DC(PTR(PTR(self, 0x38), 0x88), 0xB) != 0) {
                F32(self, 0x3E4) = -F32(self, 0x3E4);
                F32(self, 0x3E8) = -F32(self, 0x3E8);
            }
        }
    }
    if (S32(self, 0x3E0) != 1) {
        u8 v;
        if (lbl_1_bss_27C0 != 0) {
            v = lbl_1_rodata_180[S32(lbl_1_bss_27C0, 0x124)];
        } else {
            v = lbl_1_rodata_180[S32(lbl_1_bss_28B0, 0x24C)];
        }
        if (v == 0) {
            F32(self, 0x3E4) = 0.0f;
            F32(self, 0x3E8) = 0.0f;
            F32(self, 0x3F0) = 0.0f;
            F32(self, 0x3EC) = 0.0f;
            F32(self, 0x3F4) = 1.0f;
            U8(self, 0x3F9) = 0;
            U8(self, 0x3F8) = 0;
            U8(self, 0x3FB) = 0;
            U8(self, 0x3FA) = 0;
            U8(self, 0x3FC) = 0;
            U8(self, 0x3FD) = 0;
            U8(self, 0x3FE) = 0;
            U8(self, 0x3FF) = 0;
            U8(self, 0x400) = 0;
            U8(self, 0x401) = 0;
        }
    }
}

static inline void scale4(void* self, s32 a, s32 b, s32 c) {
    F32(self, 0x470) = F32(self, 0x470) * F32(self, a);
    F32(self, 0x474) = F32(self, 0x474) * F32(self, b);
    F32(self, 0x478) = F32(self, 0x478) * F32(self, c);
    F32(self, 0x47C) = F32(self, 0x47C) * F32(self, c);
}

extern "C" void fn_1_8D960(void* self) {
    f32 r = (f32)S32(self, 0x430) / (f32)S32(lbl_1_bss_28B0, 0x190);
    f32 t = (r < 1.0f) ? r : 1.0f;
    f32 k = 0.0f;
    if (t > 0.0f) {
        k = (r < 1.0f) ? r : 1.0f;
    }
    F32(self, 0x470) = k * (F32(self, 0x74) - F32(self, 0x70)) + F32(self, 0x70);
    F32(self, 0x474) = k * (F32(self, 0x80) - F32(self, 0x7C)) + F32(self, 0x7C);
    F32(self, 0x478) = k * (F32(self, 0xC0) - F32(self, 0xBC)) + F32(self, 0xBC);
    F32(self, 0x47C) = k * (F32(self, 0xF8) - F32(self, 0xF4)) + F32(self, 0xF4);
    void* drv = PTR(self, 0x38);
    if (drv != 0 && fn_1_C15BC(PTR(drv, 0x88), 2) != 0) {
        f32 lo;
        lo = F32(self, 0x70) * F32(self, 0x31C);
        F32(self, 0x470) = (F32(self, 0x470) > lo) ? F32(self, 0x470) : lo;
        lo = F32(self, 0x7C) * F32(self, 0x320);
        F32(self, 0x474) = (F32(self, 0x474) > lo) ? F32(self, 0x474) : lo;
        lo = F32(self, 0xBC) * F32(self, 0x324);
        F32(self, 0x478) = (F32(self, 0x478) > lo) ? F32(self, 0x478) : lo;
        lo = F32(self, 0xF4) * F32(self, 0x324);
        F32(self, 0x47C) = (F32(self, 0x47C) > lo) ? F32(self, 0x47C) : lo;
    }
    F32(self, 0x470) = F32(self, 0x470) * F32(PTR(self, 0x424), 0x24);
    F32(self, 0x474) = F32(self, 0x474) * F32(PTR(self, 0x424), 0x24);
    drv = PTR(self, 0x38);
    if (drv != 0) {
        if (S32(drv, 0xA0) > 0) {
            scale4(self, 0x328, 0x32C, 0x330);
        }
        if (fn_1_56EDC(PTR(self, 0x38)) != 0) {
            scale4(self, 0x334, 0x338, 0x33C);
        }
        void* st = PTR(PTR(self, 0x38), 0x88);
        if (fn_1_C15BC(st, 0xB) != 0) {
            scale4(self, 0x340, 0x344, 0x348);
        }
        if (fn_1_C15BC(st, 0xC) != 0) {
            scale4(self, 0x358, 0x35C, 0x360);
        }
        if (fn_1_C15BC(st, 0xE) != 0) {
            scale4(self, 0x364, 0x368, 0x36C);
        }
        if (fn_1_C15BC(st, 3) != 0 && U8(st, 0x68) == 0) {
            scale4(self, 0x370, 0x374, 0x378);
        }
    }
}

extern "C" void fn_1_8DD48(void* self) {
    void* src = PTR(self, 0xA8);
    if (src == 0) {
        return;
    }
    s32 idx = S32(self, 0x464);
    if (idx == -1) {
        return;
    }
    u8* col = (u8*)PTR(*(void**)PTR(self, 0x2C), 0x94);
    f32 pos[4];
    pos[0] = F32(col, 0x30);
    pos[1] = F32(col, 0x34);
    pos[2] = F32(col, 0x38);
    pos[3] = 0.0f;
    void* h = ((void**)PTR(PTR(src, 0x8), 0x10))[idx];
    if (h == 0 || fn_8005A5AC(h, lbl_1_bss_4A10C) == 0) {
        h = 0;
    }
    S32(self, 0x468) = fn_1_197064(h, S32(self, 0x468), pos);
    if (S32(self, 0x46C) != -1) {
        void* h2 = ((void**)PTR(PTR(PTR(self, 0xAC), 0x8), 0x10))[S32(self, 0x464)];
        if (h2 == 0 || fn_8005A5AC(h2, lbl_1_bss_4A10C) == 0) {
            h2 = 0;
        }
        S32(self, 0x46C) = fn_1_197064(h2, S32(self, 0x46C), pos);
    }
}

extern "C" void fn_1_8DE90(void* self, f32 dt) {
    f32 t = F32(self, 0x550);
    if (t <= dt) {
        F32(self, 0x550) = 0.0f;
        return;
    }
    F32(self, 0x550) = t - dt;
    if (F32(self, 0x4C8) > 0.0f) {
        s32 state = S32(self, 0x3E0);
        if (state != 7 && state != 9) {
            u8 r = 0;
            if (state == 4 && F32(self, 0x490) > 0.0f) {
                r = 1;
            }
            if (r == 0) {
                return;
            }
        }
    }
    F32(self, 0x550) = 0.0f;
}
