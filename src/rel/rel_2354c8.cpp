// REL unit .text 0x2354C8..0x235808 (was auto/tu_2354c8): two functions.
//
// fn_1_2354C8 (0x1C0 B): takes a stamp pair {int, float} in r5 and the owner
// in r3; its float delta (int difference as double plus float difference) goes
// to the owner's vtable slot +0x20. Then, when the flag at +0x28 is set, it
// adds the negated global vector (lbl_1_bss_60E68 +0x30..+0x38) scaled by each
// child transform's +0x1B0 factor into the transform's +0x80..+0x88.
// fn_1_235688 (0x180 B): copies the child transform's +0x60..+0x6C into the
// node's +0x40..+0x4C and +0x50..+0x5C, normalises the +0x50 vector
// (frsqrte Newton, rounded through a stack slot) and stores the length at +0x60, falling
// back to the +0x10 vector when the length is at most 0.001.
//
// Names are placeholders: only offsets, call targets and the constants
// (rodata -1.0f, 0.0f, 1.0f, 0.001f, double 0.5 and 3.0) are verified from
// retail. NOT matching: the instruction streams differ in register choice and
// load scheduling (fn_1_235688 is within a few instructions), and fn_1_2354C8
// uses a fixed frame where retail uses a 16-byte aligned one and a
// different loop shape. Products are rounded to single as retail does (no
// fmadds); see docs/EQUIVALENT.md.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;
typedef double f64;
typedef unsigned char u8;
typedef float f32;

// Transform hung off a node at +0x94.
struct Tr {
    char pad0[0x60];
    f32 v60[4];        // 0x60..0x6C
    char pad70[0x10];
    f32 acc80[3];      // 0x80, 0x84, 0x88
    char pad8C[0x1B0 - 0x8C];
    f32 scale1B0;      // 0x1B0
};

// Node in the owner's child list (also the argument of fn_1_235688).
struct Node {
    void** vtbl;       // 0x00
    char pad04[0x10 - 0x04];
    f32 v10[4];        // 0x10..0x1C
    char pad20[0x40 - 0x20];
    f32 v40[4];        // 0x40..0x4C
    f32 v50[4];        // 0x50..0x5C
    f32 len60;         // 0x60
    char pad64[0x94 - 0x64];
    Tr* tr94;          // 0x94
};

// Owner of the child list (first argument of fn_1_2354C8).
struct Owner {
    void** vtbl;       // 0x00, slot +0x20 is the update call
    char pad04[0x14 - 0x04];
    s32 stampI14;      // 0x14
    f32 stampF18;      // 0x18
    char pad1C[0x28 - 0x1C];
    u8 flag28;         // 0x28
    char pad29[0x2C - 0x29];
    Node** children;   // 0x2C
    s32 count;         // 0x30
};

// Pair in r5: an int and a float.
struct Stamp {
    s32 i0;            // 0x00
    f32 f4;            // 0x04
};

// Global pointer (lbl_1_bss_60E68) to a vector at +0x30..+0x3C.
struct Globals {
    char pad0[0x30];
    f32 v30[4];        // 0x30..0x3C
};

typedef void (*UpdateFn)(Owner*, f32);

extern "C" {
extern Globals* lbl_1_bss_60E68;

void fn_1_8B9C8(void* p);
void fn_1_8B7D0(void* p);
void fn_1_235688(Node* node);

void fn_1_2354C8(Owner* self, void* unusedR4, Stamp* stamp);
}

extern "C" void fn_1_2354C8(Owner* self, void* unusedR4, Stamp* stamp) {
    // r4 is written before any read: it is not an input.
    f32 delta = (f32)(stamp->i0 - self->stampI14) + (stamp->f4 - self->stampF18);

    for (s32 i = 0; i < self->count; i++) {
        fn_1_235688(self->children[i]);
    }

    ((UpdateFn)self->vtbl[8])(self, delta);

    if (self->flag28 != 0) {
        Globals* g = lbl_1_bss_60E68;
        f32 nx = g->v30[0] * -1.0f;
        f32 ny = g->v30[1] * -1.0f;
        f32 nz = g->v30[2] * -1.0f;
        for (s32 j = 0; j < self->count; j++) {
            Tr* t = self->children[j]->tr94;
            f32 s = t->scale1B0;
            // retail rounds each product to single (fmuls, stored to the stack)
            // before the fadds; volatile temporaries stop mwcc fusing them.
            volatile f32 px = nx * s;
            volatile f32 py = ny * s;
            volatile f32 pz = nz * s;
            t->acc80[0] = t->acc80[0] + px;
            t->acc80[1] = t->acc80[1] + py;
            t->acc80[2] = t->acc80[2] + pz;
        }
    }
}

extern "C" void fn_1_235688(Node* node) {
    fn_1_8B9C8(node);

    Tr* t = node->tr94;
    f32 c1 = t->v60[1];
    f32 c2 = t->v60[2];
    f32 c3 = t->v60[3];
    f32 c0 = t->v60[0];
    node->v40[0] = c0;
    node->v40[1] = c1;
    node->v40[2] = c2;
    node->v40[3] = c3;

    node->v50[0] = node->v40[0];
    node->v50[1] = node->v40[1];
    node->v50[2] = node->v40[2];
    node->v50[3] = node->v40[3];

    f32 x = node->v50[0];
    f32 y = node->v50[1];
    f32 z = node->v50[2];
    #pragma fp_contract off
    f32 xx = x * x;
    f32 yy = y * y;
    f32 zz = z * z;
    #pragma fp_contract reset
    f32 len2 = zz + (xx + yy);
    f32 len = len2;
    if (len2 > 0.0f) {
        // frsqrte + three Newton steps in double, then x * guess (retail
        // 0x235714..0x23575C), rounded to single through a stack slot.
        const f64 half = 0.5;
        const f64 three = 3.0;
        f64 guess = __frsqrte((f64)len2);
        guess = half * guess * (three - guess * guess * len2);
        guess = half * guess * (three - guess * guess * len2);
        guess = half * guess * (three - guess * guess * len2);
        volatile f32 root = (f32)(len2 * guess);
        len = root;
    }

    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        node->v50[0] = node->v50[0] * inv;
        node->v50[1] = node->v50[1] * inv;
        node->v50[2] = node->v50[2] * inv;
    } else {
        len = 0.0f;
    }

    node->len60 = len;
    if (node->len60 <= 0.001f) {
        node->v50[0] = node->v10[0];
        node->v50[1] = node->v10[1];
        node->v50[2] = node->v10[2];
        node->v50[3] = node->v10[3];
    }

    fn_1_8B7D0(node);
}
