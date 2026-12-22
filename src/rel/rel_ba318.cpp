// REL unit .text 0xBA318..0xBA620 (weapons: tracked projectile base).
//
// fn_1_BA318 is the constructor (base ctor, vtable at +4, three ids at
// +0x40/+0x44/+0x48, stream at +0x3C from fn_1_68E30, register the sound
// object); fn_1_BA3A0 flushes the transform stream, creates the three sound
// events on first use and then updates/advances them by the global frame
// delta; fn_1_BA540 is the destructor (release the sound events when the
// manager object is flagged, free the stream, unregister) followed by a
// virtual call at vtable +0x2C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ba318.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Event {
    u8 pad0[8];
    u32 unk8;      // 0x08
};

struct Mgr {
    u8 pad0[0x294];
    Event* unk294; // 0x294
};

struct Frame {
    u8 pad0[8];
    s32 unk8;      // 0x08
};

struct FrameHolder {
    u8 pad0[4];
    Frame* unk4;   // 0x04
};

struct Weapon {
    u8 pad0[0x1C];
    f32 pos[3];    // 0x1C
    f32 dir[3];    // 0x28
    u8 pad34[0x3C - 0x34];
    void* stream;  // 0x3C
    u32 unk40;     // 0x40
    s32 unk44;     // 0x44
    s32 unk48;     // 0x48
};

extern "C" {
extern u32 lbl_1_data_111A0;
extern u32 lbl_1_data_11200;
extern f32 lbl_1_rodata_15238;
extern f32 lbl_1_rodata_1523C;
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_12C5C;
extern Mgr* lbl_1_bss_43CDC;
extern FrameHolder* lbl_1_bss_84C0;

void fn_1_B7600(void* self, void* a, void* b, s32 c, s32 d);
void fn_1_B763C(void* self, s32 flags);
void fn_1_B769C(void* self, void* p);
void* fn_1_68E30(void* pool, void* name, s32 a, s32 b);
void fn_1_69010(void* pool, void* object);
void fn_1_4F430(void* object);
void fn_1_4F440(void* object);
void fn_1_6C33C(void* stream, f32* vec);
void fn_1_6C3A8(void* stream, void* vec);
void fn_1_6C4C0(void* stream);
void fn_1_6C0D8(void* stream);
s32 fn_1_1031B8(void* mgr, void* event, f32* pos, s32 a, s32 b, f32 c, f32 d);
void fn_1_1032D0(void* mgr, s32 id, f32* pos, s32 a, f32 c, f32 d);
void fn_1_103308(void* mgr, s32 id);

void* fn_1_BA318(void* arg0, void* a, void* b) {
    Weapon* self = (Weapon*)arg0;

    fn_1_B7600(self, a, b, 0xE, 0x25);
    *(void**)((u8*)self + 4) = &lbl_1_data_11200;
    self->unk40 = 0;
    self->unk44 = -1;
    self->unk48 = -1;
    self->stream = fn_1_68E30(lbl_1_bss_16CB0, &lbl_1_data_111A0, 0, 0);
    fn_1_4F430(lbl_1_bss_12C5C);
    return self;
}

void fn_1_BA3A0(Weapon* self) {
    Mgr* mgr;

    fn_1_B769C(self, &lbl_1_data_111A0);
    fn_1_6C33C(self->stream, self->pos);
    fn_1_6C3A8(self->stream, self->dir);
    fn_1_6C4C0(self->stream);
    fn_1_6C0D8(self->stream);
    mgr = lbl_1_bss_43CDC;
    if (self->unk40 == 0) {
        fn_1_1031B8(mgr, (u8*)&lbl_1_data_111A0 + 0x18, self->pos, 0, 0,
                    lbl_1_rodata_15238, lbl_1_rodata_1523C);
        self->unk44 = fn_1_1031B8(mgr, (u8*)&lbl_1_data_111A0 + 0x30,
                                 self->pos, 0, 0, lbl_1_rodata_15238,
                                 lbl_1_rodata_1523C);
        self->unk48 = fn_1_1031B8(mgr, (u8*)&lbl_1_data_111A0 + 0x48,
                                 self->pos, 0, 0, lbl_1_rodata_15238,
                                 lbl_1_rodata_1523C);
    }
    if (self->unk48 != -1)
        fn_1_1032D0(mgr, self->unk48, self->pos, 0, lbl_1_rodata_15238,
                    lbl_1_rodata_1523C);
    if (self->unk44 != -1)
        fn_1_1032D0(mgr, self->unk44, self->pos, 0, (f32)self->unk40,
                    lbl_1_rodata_1523C);
    self->unk40 += lbl_1_bss_84C0->unk4->unk8;
}

void fn_1_BA540(Weapon* self) {
    if (self) {
        Mgr* mgr;
        Event* event;
        u32 flag;

        *(void**)((u8*)self + 4) = &lbl_1_data_11200;
        mgr = lbl_1_bss_43CDC;
        event = mgr->unk294;
        flag = 0;
        if (event != 0 && (event->unk8 & 2) != 0)
            flag = 1;
        if (flag != 0) {
            if (self->unk44 != -1)
                fn_1_103308(mgr, self->unk44);
            if (self->unk48 != -1)
                fn_1_103308(mgr, self->unk48);
        }
        fn_1_69010(lbl_1_bss_16CB0, self->stream);
        fn_1_4F440(lbl_1_bss_12C5C);
        fn_1_B763C(self, 0);
    }
    {
        void* vt = *(void**)self;
        (*(void (**)(void*, void*))((u8*)vt + 0x2C))(self, self);
    }
}
}
