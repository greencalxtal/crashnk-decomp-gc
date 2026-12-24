// main_rel unit .text 0x74EF4-0x75274
// fn_1_74EF4 registers four named fields through fn_1_184068 (cf. fn_1_739CC).
// fn_1_74F70 is a four-action widget driver: action 0 and 1 run timed state
// machines (modes 2 and 0), action 2 counts down 1000 ticks and writes the
// normalised timer into the object at +0x0 (fields +0xEC..+0xF4, flag +0xF8).
//
// EQUIVALENT, not matching: same calls, offsets and transitions as retail;
// mwcc orders the branches differently.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))

extern "C" char lbl_1_data_E520[];
extern "C" float lbl_1_rodata_148D8;

extern "C" void fn_1_184068(void*, void*, s32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);
extern "C" void fn_1_6C620(void*, s32);
extern "C" void fn_1_184708(void*, void*);

extern "C" s32 fn_1_74EF4(s32 unused, void* self) {
    char* base = lbl_1_data_E520;
    fn_1_184068(self, base + 0x0, 1);
    fn_1_184068(self, base + 0x8, 0);
    fn_1_184068(self, base + 0x14, 3);
    fn_1_184068(self, base + 0x20, 2);
    return 1;
}

// Action 0: flag != 0 starts widget mode 2; state 0 plays mode 3 and sets +0x1C.
static void fn_74F70_action0(void* self, u8 flag) {
    s32 again;

    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C3D0(self, 2);
        fn_1_6C198(self, 2, S8(self, 0x20), S8(self, 0x21), 1);
        S32(self, 0x8) = fn_1_6C2FC(self, 2);
        S32(self, 0x10) = 0;
    }
    if (flag == 0) {
        again = 1;
        while (again) {
            again = 0;
            if (S8(self, 0x1F) == 0) {
                fn_1_6C3D0(self, 0);
                fn_1_6C198(self, 3, S8(self, 0x20), S8(self, 0x21), 1);
                U8(self, 0x1C) = 1;
            } else if (S8(self, 0x1F) == -1) {
                if (S32(self, 0x8) <= 0) {
                    S8(self, 0x1F) = 0;
                    again = 1;
                }
            }
        }
    }
}

// Action 1: widget mode 0, same machine as action 0 with mode 1 on expiry.
static void fn_74F70_action1(void* self, u8 flag) {
    s32 again;

    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C3D0(self, 2);
        fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
        S32(self, 0x8) = fn_1_6C2FC(self, 0);
        S32(self, 0x10) = 0;
    }
    if (flag == 0) {
        again = 1;
        while (again) {
            again = 0;
            if (S8(self, 0x1F) == 0) {
                fn_1_6C3D0(self, 0);
                fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
                U8(self, 0x1C) = 1;
            } else if (S8(self, 0x1F) == -1) {
                if (S32(self, 0x8) <= 0) {
                    S8(self, 0x1F) = 0;
                    again = 1;
                }
            }
        }
    }
}

// Action 2: 1000-tick countdown; while it runs, the object at +0x0 gets the
// remaining fraction (count / 1000) in +0xEC, +0xF0, +0xF4 and flag +0xF8.
static void fn_74F70_action2(void* self, u8 flag) {
    s32 again;

    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C620(self, 0x3E8);
        S32(self, 0x8) = 0x3E8;
        S32(self, 0x10) = 0;
    }
    if (flag == 0) {
        again = 1;
        while (again) {
            again = 0;
            if (S8(self, 0x1F) == -1) {
                void* obj = PTR(self, 0x0);
                f32 frac = (f32)S32(self, 0x8) / lbl_1_rodata_148D8;
                F32(obj, 0xEC) = frac;
                F32(obj, 0xF0) = frac;
                F32(obj, 0xF4) = frac;
                fn_1_184708(PTR(obj, 0x1C), obj);
                U8(PTR(self, 0x0), 0xF8) = 1;
                if (S32(self, 0x8) <= 0) {
                    S8(self, 0x1F) = 0;
                    again = 1;
                }
            } else if (S8(self, 0x1F) == 0) {
                U8(self, 0x1C) = 1;
            }
        }
    }
}

extern "C" s32 fn_1_74F70(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    (void)unused;
    (void)mode;
    if (action == 0) {
        fn_74F70_action0(self, flag);
        return 1;
    }
    if (action == 1) {
        fn_74F70_action1(self, flag);
        return 1;
    }
    if (action == 2) {
        fn_74F70_action2(self, flag);
        return 1;
    }
    return action == -1 ? 1 : 0;
}
