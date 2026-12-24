// main_rel unit .text 0x6D7A0-0x6DB14
//
// fn_1_6D7A0 (172 bytes): registers seven named fields of the table at
// lbl_1_data_DE80 through fn_1_184068, in retail order, then returns 1.
//
// fn_1_6D84C (712 bytes): action 0..6 starts that animation on the actor
// (only when flag is set) and returns 1; -1 returns 1; anything else returns 0. arg0 and
// arg3 are unused.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_184068(void* self, void* name, int arg);

extern "C" void fn_1_6C198(void* self, int anim, int a, int b, int c);
extern "C" void fn_1_6C3D0(void* self, int arg);

// "talkingmask", then "anim1".."anim7" in 8-byte slots; owned by the data unit.
extern "C" char lbl_1_data_DE80[];

extern "C" int fn_1_6D7A0(int unused, void* self) {
    fn_1_184068(self, lbl_1_data_DE80 + 0xC, 0);
    fn_1_184068(self, lbl_1_data_DE80 + 0x14, 1);
    fn_1_184068(self, lbl_1_data_DE80 + 0x1C, 2);
    fn_1_184068(self, lbl_1_data_DE80 + 0x24, 3);
    fn_1_184068(self, lbl_1_data_DE80 + 0x2C, 4);
    fn_1_184068(self, lbl_1_data_DE80 + 0x34, 5);
    fn_1_184068(self, lbl_1_data_DE80 + 0x3C, 6);
    return 1;
}

struct Actor6D84C {
    char pad0[0x1C];
    unsigned char unk1C;
    char pad1D[2];
    signed char unk1F;
    signed char unk20;
    signed char unk21;
};

static inline void StartAnim(Actor6D84C* self, int anim) {
    self->unk1F = -1;
    self->unk21 = 5;
    fn_1_6C3D0(self, 2);
    self->unk20 = 2;
    fn_1_6C198(self, anim, self->unk20, self->unk21, 1);
    self->unk1C = 1;
}

extern "C" int fn_1_6D84C(int unused0, Actor6D84C* self, int rawFlag, int unused3,
                          signed char action) {
    unsigned char flag = rawFlag;

    switch (action) {
    case -1:
        break;
    case 0:
        if (flag) StartAnim(self, 0);
        break;
    case 1:
        if (flag) StartAnim(self, 1);
        break;
    case 2:
        if (flag) StartAnim(self, 2);
        break;
    case 3:
        if (flag) StartAnim(self, 3);
        break;
    case 4:
        if (flag) StartAnim(self, 4);
        break;
    case 5:
        if (flag) StartAnim(self, 5);
        break;
    case 6:
        if (flag) StartAnim(self, 6);
        break;
    default:
        return 0;
    }
    return 1;
}
