// Engine unit .text 0x800B3A7C..0x800B3F70: render-state accessors (colour
// packing, reference-counted slot assignment, a virtual dispatch) and the
// primitive dispatch that routes a shape kind to the big renderer
// (fn_800B4F90) with a per-kind mode word. Reconstructed from the retail
// disassembly (m2c draft cleaned up); every call's arguments were traced in
// the asm. The retail code is paired-single in places; this is the scalar
// equivalent.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igU32 u32;
typedef igS32 s32;
typedef igU8 u8;

struct VObj {
    void** vtable;
};

struct Ref {
    void** vtable;   // +0
    s32 count;       // +4
    void* p8;        // +8
    u8 _0C[0x30 - 0xC];
    s32 f30;         // +0x30
};

struct Self {
    u8 _00[0x42C];
    Ref* ref42C;     // +0x42C
    Ref* ref430;     // +0x430
    Ref* ref434;     // +0x434
    s32 f438;        // +0x438
    s32 f43C;        // +0x43C
    u8 _440[0x518 - 0x440];
    u32 f518;        // +0x518
};

extern "C" {
extern f32 lbl_8023A278[];
s32 fn_800AE070(s32, s32);
void fn_800590E4(Ref*);
void fn_800B45CC(void*);
void fn_800B461C(void*, s32, f32*, f32);
void fn_800B4F90(void*, s32, s32, s32);
u8 fn_800B8DA0(void*, s32, s32, s32, s32);
void fn_800B903C(void*);
void fn_800E3DC0(void*);
void fn_800EA2E4(void*);
}

// Virtual slot 0x10C on the object itself.
extern "C" void fn_800B3A7C(VObj* arg0) {
    ((void (*)(VObj*)) arg0->vtable[0x10C / 4])(arg0);
}

extern "C" void fn_800B3AA8(Self* arg0, s32 arg1) {
    arg0->f43C = fn_800AE070(arg1, 1);
}

extern "C" void fn_800B3AE0(Self* arg0, s32 arg1) {
    arg0->f43C = arg1;
}

// Unpacks the 0x43C colour word (ARGB) into four floats in 0..1.
extern "C" void fn_800B3AE8(Self* arg0, f32* arg1) {
    u32 c = (u32) arg0->f43C;
    arg1[0] = 0.003921569f * (f32) (c >> 24);
    arg1[1] = 0.003921569f * (f32) ((c >> 16) & 0xFF);
    arg1[2] = 0.003921569f * (f32) ((c >> 8) & 0xFF);
    arg1[3] = 0.003921569f * (f32) (c & 0xFF);
}

extern "C" s32 fn_800B3B80(Self* arg0) {
    return arg0->f43C;
}

extern "C" void fn_800B3B88(Self* arg0, s32* arg1) {
    arg0->f438 = *arg1;
}

extern "C" void fn_800B3B94(s32* arg0, Self* arg1) {
    *arg0 = 0;
    *arg0 = arg1->f438;
}

extern "C" void fn_800B3BA8(Self* arg0, Ref* arg1) {
    Ref* old;

    if (arg1 != 0) {
        arg1->count = arg1->count + 1;
    }
    old = arg0->ref42C;
    if (old != 0) {
        old->count = old->count - 1;
        if (!(old->count & 0x7FFFFF)) {
            fn_800590E4(old);
        }
    }
    arg0->ref42C = arg1;
}

extern "C" Ref* fn_800B3C18(Self* arg0) {
    return arg0->ref42C;
}

extern "C" void fn_800B3C20(Self* arg0, Ref* arg1) {
    Ref* old;

    if (arg1 != 0) {
        arg1->count = arg1->count + 1;
    }
    old = arg0->ref434;
    if (old != 0) {
        old->count = old->count - 1;
        if (!(old->count & 0x7FFFFF)) {
            fn_800590E4(old);
        }
    }
    arg0->ref434 = arg1;
}

extern "C" void fn_800B3C90(Self* arg0, Ref* arg1) {
    Ref* old;

    if (arg1 != 0) {
        arg1->count = arg1->count + 1;
    }
    old = arg0->ref430;
    if (old != 0) {
        old->count = old->count - 1;
        if (!(old->count & 0x7FFFFF)) {
            fn_800590E4(old);
        }
    }
    arg0->ref430 = arg1;
}

extern "C" Ref* fn_800B3D00(Self* arg0) {
    return arg0->ref430;
}

// Draws the primitive of kind arg1 with arg2 vertices into the renderer; the
// mode word differs per kind and the vertex count is derived per kind.
extern "C" void fn_800B3D08(Self* arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 temp_f2;
    s32 temp_r28;

    if (arg0->f518 != 0) {
        fn_800E3DC0(arg0);
    }
    if (arg0->ref42C->f30 != 0) {
        fn_800EA2E4(arg0->ref42C);
    }
    temp_f2 = lbl_8023A278[3];
    lbl_8023A278[3] = temp_f2 + (f32) arg2;
    fn_800B461C(arg0, 0, lbl_8023A278, temp_f2);
    switch (arg1) {
    case 0:
        if (fn_800B8DA0(arg0, 1, 0, arg2, arg2) != 0) {
            fn_800B4F90(arg0, arg2, arg3, 0xB8);
            goto block_29;
        }
        break;
    case 1:
        temp_r28 = arg2 * 2;
        if (fn_800B8DA0(arg0, 1, 0, temp_r28, arg2) != 0) {
            fn_800B4F90(arg0, temp_r28, arg3, 0xA8);
            goto block_29;
        }
        break;
    case 2:
        if (fn_800B8DA0(arg0, 1, 0, arg2 + 1, arg2) != 0) {
            fn_800B4F90(arg0, arg2 + 1, arg3, 0xB0);
            goto block_29;
        }
        break;
    case 3:
        temp_r28 = arg2 * 3;
        if (fn_800B8DA0(arg0, 1, 0, temp_r28, arg2) != 0) {
            fn_800B4F90(arg0, temp_r28, arg3, 0x90);
            goto block_29;
        }
        break;
    case 4:
        if (fn_800B8DA0(arg0, 1, 0, arg2 + 2, arg2) != 0) {
            fn_800B4F90(arg0, arg2 + 2, arg3, 0x98);
            goto block_29;
        }
        break;
    case 5:
        if (fn_800B8DA0(arg0, 1, 0, arg2 + 2, arg2) != 0) {
            fn_800B4F90(arg0, arg2 + 2, arg3, 0xA0);
            goto block_29;
        }
        break;
    case 0x3E8:
        fn_800B4F90(arg0, arg2, arg3, 0x98);
        goto block_29;
    default:
        goto block_29;
    }
    return;
block_29:
    fn_800B903C(arg0);
    fn_800B45CC(arg0);
}

// Batched draw of arg2 vertices of the primitive kind arg1: prepares the
// vertex buffer, then sends each primitive with the per-kind renderer mode.
extern "C" void fn_800B3F70(Self* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Ref* ref;
    f32 temp_f1;
    s32* var_r31;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r25;
    s32 var_r26;
    s32 var_r30;

    ref = arg0->ref42C;
    var_r30 = arg3;
    if (*(s32*) ((char*) ref->p8 + 4) != 0) {
        ((void (*)(Ref*)) ref->vtable[0x58 / 4])(ref);
    }
    if (arg0->f518 != 0) {
        fn_800E3DC0(arg0);
    }
    if (arg0->ref42C->f30 != 0) {
        fn_800EA2E4(arg0->ref42C);
    }
    var_r31 = (s32*) ((char*) arg0->ref434->p8 + arg4 * 4);
    fn_800B461C(arg0, 0, (f32*) ((char*) arg0->ref434->p8), 0.0f);
    if (fn_800B8DA0(arg0, arg2, (s32) var_r31, 0, 0) != 0) {
        switch (arg1) {
        case 0:
            var_r26 = 0;
            while (var_r26 < arg2) {
                fn_800B4F90(arg0, *var_r31, var_r30, 0xB0);
                temp_r0 = *var_r31;
                var_r26 += 1;
                var_r31 += 1;
                var_r30 += temp_r0;
            }
            break;
        case 2:
            var_r25 = 0;
            while (var_r25 < arg2) {
                temp_r4 = *var_r31;
                temp_f1 = lbl_8023A278[3];
                lbl_8023A278[3] = temp_f1 + (f32) (u32) (temp_r4 - 2);
                fn_800B4F90(arg0, temp_r4, var_r30, 0xA0);
                temp_r0 = *var_r31;
                var_r25 += 1;
                var_r31 += 1;
                var_r30 += temp_r0;
            }
            break;
        case 1:
            var_r25 = 0;
            while (var_r25 < arg2) {
                temp_r4 = *var_r31;
                temp_f1 = lbl_8023A278[3];
                lbl_8023A278[3] = temp_f1 + (f32) (u32) (temp_r4 - 2);
                fn_800B4F90(arg0, temp_r4, var_r30, 0x98);
                temp_r0 = *var_r31;
                var_r25 += 1;
                var_r31 += 1;
                var_r30 += temp_r0;
            }
            break;
        }
        fn_800B903C(arg0);
        fn_800B45CC(arg0);
    }
}
