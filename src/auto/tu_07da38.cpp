// REL unit .text 0x7DA38..0x7DC78 (inside auto/tu_07da38): three functions on
// the progression state object `self`.
//
// fn_1_7DA38 returns 1 when every counter pair in the 10-entry table (self+0x0C
// .. self+0x30 against self+0x44 .. self+0x68) is below its partner, scanning
// from the highest offset down; it returns 0 on the first pair that is not.
//
// fn_1_7DA74 latches self+0x34 into self+0x70 and resets it to 10 when the
// global state object at lbl_1_bss_27C0 is in mode 6 and the flag at self+0x74
// is set; otherwise it clears the flag.
//
// fn_1_7DAB8 runs the per-frame step: when the flag at self+0x74 is set it
// copies self+0x70 into the index self+0x34, bumps the counter at
// self+8+index*4 and dispatches on the index to one of the factory calls
// (fn_1_D7C14, fn_1_D792C, fn_1_D7ACC, fn_1_D7A2C, fn_1_D8150, fn_1_D8614),
// then clears the flag. The unused leading arguments of the factories are
// passed in r3 (the wrappers read r4..r7 only), as in rel_d78ac.cpp.
//
// fn_1_7DA74 matches retail byte for byte. fn_1_7DA38 and fn_1_7DAB8 are
// functionally equivalent: register choice differs (fn_1_7DA38) and one
// srwi is emitted as rlwinm (fn_1_7DAB8); see docs/EQUIVALENT.md.
//
// Names are local placeholders: only offsets, globals and call targets are
// verified from retail (build/GCNE7D/main_rel/asm/auto/tu_07da38.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_27C0;
extern void* lbl_1_bss_36990;
extern void* lbl_1_bss_36DB4;

int fn_1_7DA38(char* self);
void fn_1_7DA74(char* self);
void fn_1_7DAB8(char* self);

void* fn_1_D7C14(void* unused, void* a, void* b, int c);
void* fn_1_D792C(void* unused, void* a, void* b, int c);
void* fn_1_D7ACC(void* unused, void* a, void* b, int c, int d);
void* fn_1_D7A2C(void* unused, void* a, void* b, int c, int d);
void fn_1_D8150(void* self, void* a, void* b);
void fn_1_D8614(void* unused, void* a, void* b, int c);
}

int fn_1_7DA38(char* self) {
    int off = 0x28;
    int result = 1;
    for (int n = 10; n > 0; n--) {
        if (*(int*)(self + off + 0x8) < *(int*)(self + off + 0x40)) {
            result = 0;
            break;
        }
        off -= 4;
    }
    return result;
}

void fn_1_7DA74(char* self) {
    if (*(int*)(lbl_1_bss_27C0 + 0x54) == 6) {
        if (*(unsigned char*)(self + 0x74) == 0)
            return;
        *(int*)(self + 0x70) = *(int*)(self + 0x34);
        *(int*)(self + 0x34) = 10;
    } else {
        *(unsigned char*)(self + 0x74) = 0;
    }
}

void fn_1_7DAB8(char* self) {
    if (*(unsigned char*)(self + 0x74) == 0)
        return;
    *(int*)(self + 0x34) = *(int*)(self + 0x70);
    char* slot = self + *(int*)(self + 0x34) * 4;
    *(int*)(slot + 8) = *(int*)(slot + 8) + 1;

    switch (*(int*)(self + 0x34)) {
    case 1:
        fn_1_D7C14(lbl_1_bss_36990, self + 0x80, self + 0x90, 0);
        break;
    case 2:
    case 3: {
        unsigned char* r = (unsigned char*)fn_1_D792C(lbl_1_bss_36990, self + 0x80, self + 0x90, 0);
        r[0xD0] = (*(int*)(self + 0x34) == 3);
        break;
    }
    case 4:
        fn_1_D7ACC(lbl_1_bss_36990, self + 0x80, self + 0x90, 0, 0);
        break;
    case 5:
        fn_1_D7A2C(lbl_1_bss_36990, self + 0x80, self + 0x90, 0, 0);
        break;
    case 6:
        fn_1_D8150(lbl_1_bss_36DB4, self + 0x80, self + 0x90);
        break;
    case 7:
    case 8:
    case 9: {
        char* s2 = self + *(int*)(self + 0x34) * 4;
        if (*(int*)(s2 + 8) > 1) {
            *(int*)(s2 + 8) = 1;
        } else {
            int mode;
            switch (*(int*)(self + 0x34)) {
            case 7:
                mode = 1;
                break;
            case 8:
                mode = 2;
                break;
            case 9:
                mode = 5;
                break;
            }
            fn_1_D8614(lbl_1_bss_36DB4, self + 0x80, self + 0x90, mode);
        }
        break;
    }
    default:
        break;
    }

    *(unsigned char*)(self + 0x74) = 0;
}

