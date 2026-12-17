// Engine unit .text 0x8009F9BC..0x8009FB9C: two init forwards, the four-slot
// controller registration loop and the pad read/clamp dispatch that feeds each
// controller its clamped status (3 functions). Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"


typedef igS32 s32;
typedef igU16 u16;
typedef igU8 u8;

struct Vt {
    u8 _00[0x74];
    u16 (*f74)(void* self);
    void (*f78)(void* self, u16 index);
    u8 _7C[0x08];
    void (*f84)(void* self, void* arg);
    u8 _88[0x04];
    void (*f8C)(void* self, void* arg, void* pad);
};

struct Ctrl {
    Vt* vt;
};

struct Mgr {
    u8 _00[8];
    s32 count;
    u8 _0C[4];
    Ctrl** ctrls;
};

struct Self {
    u8 _00[8];
    void* f08;
};

struct SelfMgr {
    u8 _00[8];
    Mgr* mgr;
};

struct PadStatus {
    u16 button;
    igS8 stickX;
    igS8 stickY;
    igS8 substickX;
    igS8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    igS8 err;
};

extern "C" {
extern void PADClamp(PadStatus* status);
extern void fn_80058A58();
extern void fn_8017456C();
extern void* fn_8009FDF4(s32 index);
extern void fn_8005B9F8(void* a, void* b);
extern void fn_80174784(void* out);
}

extern "C" void fn_8009F9BC() {
    fn_80058A58();
    fn_8017456C();
}

extern "C" void fn_8009F9E0(Self* self, void* arg) {
    for (u16 i = 0; i < 4; i++) {
        igObject* obj = (igObject*)fn_8009FDF4(0);
        (*(Vt**)obj)->f78(obj, i);
        (*(Vt**)obj)->f84(obj, arg);
        fn_8005B9F8(self->f08, obj);
        if (obj != 0) {
            obj->_refCount--;
            if ((obj->_refCount & 0x7FFFFF) == 0) {
                fn_800590E4(obj);
            }
        }
    }
}

extern "C" void fn_8009FA98(SelfMgr* self, void* arg) {
    PadStatus pad[4];
    fn_80174784(pad);
    PADClamp(pad);
    s32 count = self->mgr->count;
    if (count == 4) {
        for (s32 i = 0; i < 4; i++) {
            Ctrl* ctrl = self->mgr->ctrls[i];
            ctrl->vt->f8C(ctrl, arg, &pad[i]);
        }
    } else {
        PadStatus* base = pad;
        for (s32 i = 0; i < count; i++) {
            Ctrl* ctrl = self->mgr->ctrls[i];
            u16 index = ctrl->vt->f74(ctrl);
            ctrl->vt->f8C(ctrl, arg, &base[index]);
        }
    }
}

#ifndef PORT
// 0x8009FB9C: returns the global object pointer.
extern "C" {
extern void* lbl_802398A0;
}

extern "C" void* fn_8009FB9C() {
    return lbl_802398A0;
}
#endif
