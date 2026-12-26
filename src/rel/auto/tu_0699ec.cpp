// REL unit .text 0x699EC..0x6ADA8: fn_1_699EC, the resource-registration
// pass of the state object at lbl_1_bss_28B0. It dispatches on the state
// words +0x180, +0x184 and +0x17C (+0x1B0 as a byte) and, for each state,
// calls the sub-handlers fn_1_6ADA8/6B310/6B3CC/6B418/6B484/6B514/6B644 and
// registers (name, kind) string pairs taken from the REL .data at
// lbl_1_data_D130 through fn_1_68BBC. The state struct and the string
// meanings are placeholders; offsets, call targets and argument values were
// read from the retail disassembly (jump tables decoded from the REL .data).
//
// Every fn_1_68BBC call in retail passes eight argument registers and one
// stack word (stw r0,0x8(r1), always 0): the ninth argument.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, same argument
// values and the same branch structure; register allocation differs.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define D(o) (lbl_1_data_D130 + (o))

extern "C" {
extern char lbl_1_data_D130[];
extern u8* lbl_1_bss_28B0;

void fn_1_6ADA8(void* self);
void fn_1_6B310(void*);
void fn_1_6B3CC(void* self);
void fn_1_6B418(void*);
void fn_1_6B484(void* self);
void fn_1_6B514(void*);
void fn_1_6B644(void* self);
s32 fn_1_68BBC(void* mgr, const char* name, const char* kind, s32 a, s32 b, s32 c, s32 d,
               void (*cb)(void*, s32), s32 e);
}

// One registration call: a = 2, c = d = cb = e = 0 in every retail call.
static void reg(void* mgr, const char* base, u32 name, u32 kind, s32 b) {
    fn_1_68BBC(mgr, base + name, base + kind, 2, b, 0, 0, 0, 0);
}

extern "C" void fn_1_699EC(void* mgr) {
    s32 r30 = 0;
    const char* base = lbl_1_data_D130;  // kept in a register, as retail r31

    switch (S(lbl_1_bss_28B0, 0x180)) {
    case 0:
        switch (S(lbl_1_bss_28B0, 0x184)) {
        case 0:
            fn_1_6ADA8(mgr);
            fn_1_6B310(mgr);
            r30 = 1;
            break;
        case 1:
            fn_1_6B484(mgr);
            fn_1_6B418(mgr);
            break;
        case 4:
            fn_1_6B644(mgr);
            fn_1_6B418(mgr);
            break;
        case 5:
            fn_1_6B418(mgr);
            break;
        case 6:
            fn_1_6B418(mgr);
            break;
        case 2:
            fn_1_6B484(mgr);
            fn_1_6B418(mgr);
            break;
        case 3:
            fn_1_6B484(mgr);
            fn_1_6B418(mgr);
            break;
        }
        break;
    case 1:
        fn_1_6B418(mgr);
        fn_1_6B514(mgr);
        break;
    case 2:
        fn_1_6B484(mgr);
        fn_1_6B418(mgr);
        break;
    case 3:
        fn_1_6B418(mgr);
        break;
    case 4:
        fn_1_6B418(mgr);
        break;
    case 5:
        fn_1_6B484(mgr);
        break;
    case 6:
        fn_1_6B418(mgr);
        break;
    case 7:
        fn_1_6B3CC(mgr);
        break;
    }

    reg(mgr, base, 0x1F0, 0x124, -0x20);
    reg(mgr, base, 0x148, 0x130, 0x10);
    reg(mgr, base, 0x200, 0x20C, 0);
    reg(mgr, base, 0x214, 0x20C, 0);

    switch (S(lbl_1_bss_28B0, 0x17C)) {
    case 2:
    case 3:
        reg(mgr, base, 0x21C, 0x20C, 0);
        reg(mgr, base, 0x228, 0x20C, 0);
        reg(mgr, base, 0x234, 0x20C, 0);
        reg(mgr, base, 0x240, 0x20C, 0);
        break;
    case 4:
    case 8:
        reg(mgr, base, 0x21C, 0x20C, 0);
        reg(mgr, base, 0x228, 0x20C, 0);
        reg(mgr, base, 0x234, 0x20C, 0);
        break;
    case 5:
    case 6:
        reg(mgr, base, 0x228, 0x20C, 0);
        reg(mgr, base, 0x234, 0x20C, 0);
        reg(mgr, base, 0x24C, 0x20C, 0);
        break;
    case 7:
        reg(mgr, base, 0x228, 0x20C, 0);
        reg(mgr, base, 0x234, 0x20C, 0);
        break;
    case 10:
        reg(mgr, base, 0x240, 0x20C, 0);
        break;
    case 11:
        reg(mgr, base, 0x228, 0x20C, 0);
        reg(mgr, base, 0x234, 0x20C, 0);
        reg(mgr, base, 0x240, 0x20C, 0);
        break;
    case 20:
        reg(mgr, base, 0x228, 0x20C, 0);
        reg(mgr, base, 0x234, 0x20C, 0);
        break;
    default:
        reg(mgr, base, 0x21C, 0x20C, 0);
        reg(mgr, base, 0x228, 0x20C, 0);
        reg(mgr, base, 0x234, 0x20C, 0);
        reg(mgr, base, 0x240, 0x20C, 0);
        reg(mgr, base, 0x24C, 0x20C, 0);
        break;
    }

    reg(mgr, base, 0x258, 0x264, 0);
    reg(mgr, base, 0x26C, 0x264, 1);
    reg(mgr, base, 0x284, 0x294, 1);
    reg(mgr, base, 0x29C, 0x294, 1);
    reg(mgr, base, 0x2B4, 0x2C8, 0);
    reg(mgr, base, 0x2D0, 0x2C8, 0);
    reg(mgr, base, 0x2E4, 0x2C8, 0);

    if (r30 == 0) {
        reg(mgr, base, 0x2F8, 0x30C, 0);
        reg(mgr, base, 0x318, 0x328, 0);
        reg(mgr, base, 0x330, 0x34C, 0);
        reg(mgr, base, 0x358, 0x34C, 0);
        reg(mgr, base, 0x378, 0x34C, 0);
        reg(mgr, base, 0x394, 0x34C, 0);
        reg(mgr, base, 0x3B4, 0x3C4, 0);
        reg(mgr, base, 0x3CC, 0x20C, 0);
        reg(mgr, base, 0x3E4, 0x20C, 0);
        reg(mgr, base, 0x400, 0x20C, 0);
        reg(mgr, base, 0x414, 0x20C, 0);
        reg(mgr, base, 0x430, 0x448, 0);
        reg(mgr, base, 0x454, 0x20C, 0);
        reg(mgr, base, 0x46C, 0x20C, 0);
        reg(mgr, base, 0x480, 0x20C, 0);
        reg(mgr, base, 0x498, 0x20C, 0);
        reg(mgr, base, 0x4B0, 0x20C, 0);
        reg(mgr, base, 0x4C8, 0x20C, 0);
        reg(mgr, base, 0x4DC, 0x4EC, 8);
        reg(mgr, base, 0x4F4, 0x4EC, 8);
        reg(mgr, base, 0x50C, 0x4EC, 0);
        reg(mgr, base, 0x520, 0x4EC, 0);
        reg(mgr, base, 0x538, 0x4EC, 0);
        reg(mgr, base, 0x554, 0x4EC, 0);
    }

    reg(mgr, base, 0x56C, 0x20C, 0);

    switch (S(lbl_1_bss_28B0, 0x180)) {
    case 0:
        switch (S(lbl_1_bss_28B0, 0x184)) {
        case 2:
            reg(mgr, base, 0x578, 0x580, 0);
            reg(mgr, base, 0x584, 0x580, 0);
            reg(mgr, base, 0x58C, 0x580, 0);
            return;
        case 5:
            reg(mgr, base, 0x594, 0x264, 0);
            reg(mgr, base, 0x5A4, 0x264, 0);
            reg(mgr, base, 0x5C0, 0x264, 0);
            reg(mgr, base, 0x5DC, 0x264, 0);
            reg(mgr, base, 0x5FC, 0x264, 0);
            return;
        case 6:
            reg(mgr, base, 0x618, 0x20C, 0);
            reg(mgr, base, 0x62C, 0x20C, 0);
            reg(mgr, base, 0x640, 0x20C, 0);
            reg(mgr, base, 0x654, 0x20C, 0);
            reg(mgr, base, 0x674, 0x20C, 0);
            reg(mgr, base, 0x690, 0x20C, 0);
            return;
        }
        break;
    case 3:
        if (S(lbl_1_bss_28B0, 0x184) == 0xB) {
            reg(mgr, base, 0x594, 0x264, 0);
        }
        return;
    case 4:
        reg(mgr, base, 0x6B0, 0x3C4, 0);
        switch (S(lbl_1_bss_28B0, 0x184)) {
        case 17:
            reg(mgr, base, 0x594, 0x264, 0);
            return;
        case 14:
            reg(mgr, base, 0x6C8, 0x20C, 0);
            return;
        case 16:
            reg(mgr, base, 0x6D8, 0x20C, 0);
            return;
        case 15:
            if (B(lbl_1_bss_28B0, 0x1B0) != 0) {
                reg(mgr, base, 0x6E4, 0x20C, 0);
            } else {
                reg(mgr, base, 0x6F8, 0x20C, 0);
                reg(mgr, base, 0x70C, 0x20C, 0);
                reg(mgr, base, 0x720, 0x20C, 0);
                reg(mgr, base, 0x734, 0x20C, 0);
            }
            reg(mgr, base, 0x748, 0x20C, 0);
            return;
        }
        break;
    case 6:
        reg(mgr, base, 0x594, 0x264, 0);
        reg(mgr, base, 0x748, 0x20C, 0);
        reg(mgr, base, 0x6E4, 0x20C, 0);
        reg(mgr, base, 0x6F8, 0x20C, 0);
        reg(mgr, base, 0x720, 0x20C, 0);
        return;
    case 7:
        reg(mgr, base, 0x6B0, 0x3C4, 0);
        reg(mgr, base, 0x6C8, 0x20C, 0);
        break;
    }
}
