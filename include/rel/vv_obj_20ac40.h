#ifndef REL_VV_OBJ_20AC40_H
#define REL_VV_OBJ_20AC40_H

// The 0x50-byte class of REL .text 0x20AC40..0x20B128. Its two most derived
// destructors are out of line (fn_1_20AD64, fn_1_20AE10) and the rest of the
// chain is fn_1_20AF04; the first two levels are therefore plain structs with
// explicit member releases.
#include "rel/vv_scene.h"

extern "C" {
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_8021B000[];
extern char lbl_8021B600[];
extern char lbl_1_data_2E940[];
extern char lbl_1_data_2EAE4[];
void fn_1_1F1348();
void fn_1_40C9C();
void fn_1_20ADF8();
void fn_1_20AE04();
void fn_80007024(void* array, void* ctor, void* dtor, u32 size, u32 count);
void fn_80006FAC(void* array, void* dtor, u32 size, u32 count);
}

struct Level1_20ac40 : SceneBase {
    RefT rC, r10;
    u8 pad14[8];
    Level1_20ac40() {
        vt = (void**)lbl_80219D14;
        rC.p = 0;
        r10.p = 0;
    }
    ~Level1_20ac40() { vt = (void**)lbl_80219D14; }
};

struct Level2_20ac40 : Level1_20ac40 {
    RefT r1C;
    u8 pad20[4];
    Level2_20ac40() {
        vt = (void**)lbl_80218990;
        r1C.p = 0;
    }
    ~Level2_20ac40() { vt = (void**)lbl_80218990; }
};

struct Level3_20ac40 : Level2_20ac40 {
    Level3_20ac40() { vt = (void**)lbl_8021B000; }
    ~Level3_20ac40() { vt = (void**)lbl_8021B000; }
};

struct Level4_20ac40 : Level3_20ac40 {
    RefT r24, r28, r2C, r30;
    Level4_20ac40() {
        vt = (void**)lbl_8021B600;
        r24.p = 0;
        r28.p = 0;
        r2C.p = 0;
        r30.p = 0;
    }
    ~Level4_20ac40() { vt = (void**)lbl_8021B600; }
};

struct Obj_20ac40 : Level4_20ac40 {
    RefT r34, r38, r3C;
    u32 a40[2];
    u32 a48[2];
    Obj_20ac40() {
        vt = (void**)lbl_1_data_2E940;
        r34.p = 0;
        r38.p = 0;
        r3C.p = 0;
        vt = (void**)lbl_1_data_2EAE4;
        fn_80007024(a40, (void*)fn_1_20AE04, (void*)fn_1_1F1348, 4, 2);
        fn_80007024(a48, (void*)fn_1_20ADF8, (void*)fn_1_40C9C, 4, 2);
    }
};

extern "C" Level4_20ac40* fn_1_20AF04(Level4_20ac40* self, short flag);
extern "C" Obj_20ac40* fn_1_20AE10(Obj_20ac40* self, short flag);
extern "C" Obj_20ac40* fn_1_20AD64(Obj_20ac40* self, short flag);

#endif
