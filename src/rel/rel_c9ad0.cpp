// REL unit .text 0xC9AD0..0xC9D6C (weapons: item list rescan).
//
// fn_1_C9AD0 reacts to a change of the target id at +0xDC: it walks the
// lbl_1_bss_967C iterator twice. The first pass counts the 0x2C-kind entries
// and how many carry the new id; the second pass (only when the +0x10 flag of
// the lbl_1_bss_1ED2C sub-object is set) clears the id and sets the +0xC
// changed flag on every other 0x2C entry. When the two counts differ,
// fn_1_57228 is told the id is invalid (1), otherwise it gets the +0xC field
// of the sub-object. +0xC of the item is set in every case.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c9ad0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Obj {
    u8 pad0[0xC];
    u8 unkC;       // 0x0C
    u8 padD[0x70 - 0xD];
    s32 unk70;     // 0x70
};

struct Entry {
    u8 pad0[8];
    u8 kind;       // 0x08
    u8 pad9[3];
    u8 unkC;       // 0x0C
    u8 padD[0x38 - 0xD];
    u32 mask38;    // 0x38
    u8 pad3C[0x70 - 0x3C];
    s32 unk70;     // 0x70
};

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    Entry* e8;     // 0x08
};

struct Sub2C;

struct Sub1ED2C {
    u8 pad0[0x2C];
    Sub2C* p2C;    // 0x2C
};

struct Sub2C {
    u8 pad0[0xC];
    s32 unkC;      // 0x0C
    u8 b10;        // 0x10
};

struct Arg1 {
    u8 pad0[0xDC];
    s32 unkDC;     // 0xDC
};

struct Iter {
    s32 a;         // 0x00
    void* b;       // 0x04
    s32 c;         // 0x08
    u8 d;          // 0x0C
};

extern "C" {
extern void* lbl_1_bss_1ED2C;
extern s32 lbl_1_bss_967C;

void fn_1_2B4A0(void* out, s32 state);
void fn_1_2D79C(void* out, s32 mgr, s32 a, s32 b);
void fn_1_57228(void* self, s32 v);

void fn_1_C9AD0(Obj* self, Arg1* arg1, void* unused) {
    s32 v = arg1->unkDC;
    if (self->unk70 != v) {
        self->unk70 = v;
        s32 var_r29 = 0;
        s32 var_r28 = 0;
        s32 sp40 = -1;
        Node* node = 0;
        s32 count = 0;
        u8 sp44 = 0xFF;
        Iter it;
        fn_1_2D79C(&it, lbl_1_bss_967C, 0x20, 0xFF);
        count = it.a;
        node = (Node*)it.b;
        sp40 = it.c;
        sp44 = it.d;
        for (;;) {
            s32 entry;
            fn_1_2B4A0(&entry, count);
            if (node == (Node*)entry)
                break;
            Entry* e = node->e8;
            if (e->kind == 0x2C) {
                var_r28++;
                if (self->unk70 == e->unk70)
                    var_r29++;
            }
            node = node->next;
            for (;;) {
                s32 entry2;
                fn_1_2B4A0(&entry2, count);
                if (node != (Node*)entry2) {
                    Entry* e2 = node->e8;
                    if (((u32)(sp40 + 0x10000) != 0xFFFF) &&
                        !(sp40 & (s32)e2->mask38) &&
                        (sp44 != e2->kind)) {
                        node = node->next;
                        continue;
                    }
                }
                break;
            }
        }
        if (var_r28 == var_r29) {
            Sub2C* sub = ((Sub1ED2C*)lbl_1_bss_1ED2C)->p2C;
            fn_1_57228(arg1, sub->unkC);
            if (sub->b10 != 0) {
                Iter it2;
                fn_1_2D79C(&it2, lbl_1_bss_967C, 0x20, 0xFF);
                count = it2.a;
                node = (Node*)it2.b;
                sp40 = it2.c;
                sp44 = it2.d;
                for (;;) {
                    s32 entry3;
                    fn_1_2B4A0(&entry3, count);
                    if (node == (Node*)entry3)
                        break;
                    Entry* e = node->e8;
                    if (e->kind == 0x2C && e != (Entry*)self) {
                        e->unk70 = 0;
                        e->unkC = 1;
                    }
                    node = node->next;
                    for (;;) {
                        s32 entry4;
                        fn_1_2B4A0(&entry4, count);
                        if (node != (Node*)entry4) {
                            Entry* e2 = node->e8;
                            if (((u32)(sp40 + 0x10000) != 0xFFFF) &&
                                !(sp40 & (s32)e2->mask38) &&
                                (sp44 != e2->kind)) {
                                node = node->next;
                                continue;
                            }
                        }
                        break;
                    }
                }
            }
        } else {
            fn_1_57228(arg1, 1);
        }
        self->unkC = 1;
    }
}
}
