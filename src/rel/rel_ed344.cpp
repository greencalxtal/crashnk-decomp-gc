// REL unit .text 0xED344..0xED4CC: HUD element sound toggle and destructor.
//
// Offsets and call targets are verified from the retail disassembly. Names
// are placeholders.

typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define NULL 0

struct RefObj {
    u32 pad0;
    u32 refs;
};

struct Ref {
    RefObj* p;
};

// Sound manager: voice handles at +0x574.
struct SoundMgr {
    char pad0[0x574];
    void* handles[8];
};

struct Elem {
    void* mgr;
    void* vtbl;
    char pad8[0x18];
    Ref unk20;
    Ref unk24;
    s32 player;
    s32 voice;
    char pad30[0x14];
    u8 soundOn;
};

extern "C" void fn_800590E4(void*);
extern "C" void fn_80006E00(void*);
extern "C" void fn_8012DC28(void* handle, s32 voice);
extern "C" void fn_8012DC94(void* handle, s32 voice);

extern "C" SoundMgr* lbl_1_bss_3AEC0;
extern "C" char lbl_1_data_13500[];
extern "C" char lbl_1_data_13A08[];

static inline void ref_release(Ref& r) {
    if (r.p != NULL) {
        r.p->refs--;
        if ((r.p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(r.p);
        }
    }
}

// Inlined member destructor (null-checks the member's address, as retail does).
static inline void ref_dtor(Ref* r) {
    if (r != NULL) {
        ref_release(*r);
    }
}

extern "C" void fn_1_ED344(Elem* self, u8 on) {
    if (self->soundOn != on) {
        self->soundOn = on;
        if (self->unk24.p != NULL && self->voice >= 0) {
            SoundMgr* snd = lbl_1_bss_3AEC0;
            if (self->soundOn) {
                fn_8012DC28(snd->handles[self->player], self->voice);
            } else {
                fn_8012DC94(snd->handles[self->player], self->voice);
            }
        }
    }
}

extern "C" Elem* fn_1_ED3D0(Elem* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_13A08;
        ref_release(self->unk20);
        self->unk20.p = NULL;
        ref_dtor(&self->unk24);
        ref_dtor(&self->unk20);
        if (self != NULL) {
            self->vtbl = lbl_1_data_13500;
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
