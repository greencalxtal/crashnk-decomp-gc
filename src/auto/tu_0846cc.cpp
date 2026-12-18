// REL unit .text 0x846CC..0x84C50 (inside auto/tu_0846cc): two bit-array
// counters and thin wrappers over the bit-array helpers at 0x84000..
// 0x8410C. The object holds two bit arrays at +4 and +8; rows are
// 2..0x1C with a stride of 0xF bits. fn_1_84000(obj, index) tests one
// bit and returns it as a byte (retail masks with clrlwi 24).
//
// fn_1_84800 keeps the retail nested-switch shape: the outer switch
// counts missing bits for kinds 3/4/5 and its default re-dispatches
// on kinds 3/4 (unreachable after the outer dispatch, kept as in
// retail) before the generic arm.
//
// Names are local placeholders: only offsets and call targets are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct BitPair {
    unsigned char pad0[4];    // 0x00
    void* field04;            // 0x04
    void* field08;            // 0x08
};

extern "C" {
unsigned char fn_1_84000(void* obj, int index);
void fn_1_84040(void* obj, int index);
void fn_1_8407C(void* obj, int a, int b);
void fn_1_840B8(void* obj, int a, int b);
int fn_1_840F4(void* obj);
void fn_1_8410C(void* obj);
}

extern "C" int fn_1_846CC(BitPair* self, int kind) {
    int count = 0;
    switch (kind) {
    case 3:
        for (int row = 2; row <= 0x1C; row++) {
            int base = (row - 2) * 0xF;
            if (fn_1_84000(self->field04, base + 3) != 0 &&
                fn_1_84000(self->field04, base + 4) != 0 &&
                fn_1_84000(self->field04, base + 2) == 0) {
                count += 1;
            }
        }
        break;
    case 4:
        for (int row = 2; row <= 0x1C; row++) {
            int base = (row - 2) * 0xF;
            if (fn_1_84000(self->field04, base + 4) != 0 &&
                fn_1_84000(self->field04, base + 3) == 0) {
                count += 1;
            }
        }
        break;
    default:
        for (int row = 2; row <= 0x1C; row++) {
            if (fn_1_84000(self->field04, kind + ((row - 2) * 0xF) - 1) == 0) {
                count += 1;
            }
        }
        break;
    }
    return count;
}

extern "C" int fn_1_84800(BitPair* self, int kind, unsigned int required) {
    int count = 0;
    switch (kind) {
    case 3:
        for (int row = 2; row <= 0x1C; row++) {
            int base = (row - 2) * 0xF;
            if (fn_1_84000(self->field04, base + 2) == 0 ||
                fn_1_84000(self->field04, base + 3) == 0 ||
                fn_1_84000(self->field04, base + 4) == 0) {
                count += 1;
            }
        }
        break;
    case 4:
        for (int row = 2; row <= 0x1C; row++) {
            int base = (row - 2) * 0xF;
            if (fn_1_84000(self->field04, base + 3) == 0 ||
                fn_1_84000(self->field04, base + 4) == 0) {
                count += 1;
            }
        }
        break;
    case 5: {
        int n = 0;
        for (int row = 2; row <= 0x1C; row++) {
            if (fn_1_84000(self->field04, ((row - 2) * 0xF) + 4) == 0) {
                n += 1;
            }
        }
        count = n;
        break;
    }
    default:
        switch (kind) {
        case 3:
            for (int row = 2; row <= 0x1C; row++) {
                int base = (row - 2) * 0xF;
                if (fn_1_84000(self->field04, base + 3) != 0 &&
                    fn_1_84000(self->field04, base + 4) != 0 &&
                    fn_1_84000(self->field04, base + 2) == 0) {
                    count += 1;
                }
            }
            break;
        case 4:
            for (int row = 2; row <= 0x1C; row++) {
                int base = (row - 2) * 0xF;
                if (fn_1_84000(self->field04, base + 4) != 0 &&
                    fn_1_84000(self->field04, base + 3) == 0) {
                    count += 1;
                }
            }
            break;
        default:
            for (int row = 2; row <= 0x1C; row++) {
                if (fn_1_84000(self->field04, kind + ((row - 2) * 0xF) - 1) == 0) {
                    count += 1;
                }
            }
            break;
        }
        break;
    }
    return required <= (unsigned int)count;
}

extern "C" int fn_1_84A58(BitPair* self, int index) {
    return fn_1_84000(self->field08, index * 2) == 0;
}

extern "C" int fn_1_84A8C(BitPair* self, int index) {
    return fn_1_84000(self->field08, (index * 2) + 1) == 0;
}

extern "C" void fn_1_84AC4(BitPair* self, int index) {
    fn_1_84040(self->field08, index * 2);
}

extern "C" void fn_1_84AEC(BitPair* self, int index) {
    int bit = index * 2;
    fn_1_84040(self->field08, bit);
    fn_1_84040(self->field08, bit + 1);
}

extern "C" int fn_1_84B38(BitPair* self, int flag, int a, int b) {
    if (flag == 0) {
        fn_1_8407C(self->field08, a, b);
    } else {
        fn_1_8407C(self->field04, a, b);
    }
    return 1;
}

extern "C" int fn_1_84B84(BitPair* self, int flag, int a, int b) {
    if (flag == 0) {
        fn_1_840B8(self->field08, a, b);
    } else {
        fn_1_840B8(self->field04, a, b);
    }
    return 1;
}

extern "C" int fn_1_84BD0(BitPair* self) {
    int n = fn_1_840F4(self->field08);
    return fn_1_840F4(self->field04) + n;
}

extern "C" void fn_1_84C18(BitPair* self) {
    fn_1_8410C(self->field04);
    fn_1_8410C(self->field08);
}
