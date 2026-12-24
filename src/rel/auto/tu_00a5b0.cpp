// REL unit .text 0xA5B0..0xA7E8 (fn_1_A5B0, 0x238 B): deleting destructor of a
// class with ten vtable-bearing base subobjects (at +0x48, +0x5C, +0x70, +0x7C,
// +0x88, +0x94, +0x168, +0x174, +0x248, +0x25C), each one installing its
// vtables in turn, most derived first and the shared root last, with a null
// test on the adjusted subobject address before each store. A polymorphic
// member at +0x268 is released through its virtual slot 3 before the base
// destructor fn_1_9474 runs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

extern "C" {
void* lbl_1_data_1B78[];
void* lbl_1_data_1BB0[];
void* lbl_1_data_1BE8[];
void* lbl_1_data_1C04[];
void* lbl_1_data_1C38[];
void* lbl_1_data_1C54[];
void* lbl_1_data_1C8C[];
void* lbl_1_data_1CE0[];
void* lbl_1_data_1CFC[];
void* fn_1_9474(void* self, s32 flags);
void fn_80006E00(void* ptr);
}

// Polymorphic member type: retail calls its virtual method at vtable +0xC, which
// mwcc places right after one earlier virtual (the first lands at +8).
struct RelA5B0Member {
    virtual void slot0();
    virtual void slot3();
};

// Base subobject whose only field is its vtable pointer (at +0).
struct RelA5B0Sub {
    void* vt;
};

struct RelA5B0Self {
    char pad0[0x48];
    RelA5B0Sub s48;                   // 0x48
    char pad1[0x5C - 0x4C];
    RelA5B0Sub s5c;                   // 0x5C
    char pad2[0x70 - 0x60];
    RelA5B0Sub s70;                   // 0x70
    char pad3[0x7C - 0x74];
    RelA5B0Sub s7c;                   // 0x7C
    char pad4[0x88 - 0x80];
    RelA5B0Sub s88;                   // 0x88
    char pad5[0x94 - 0x8C];
    RelA5B0Sub s94;                   // 0x94
    char pad6[0x168 - 0x98];
    RelA5B0Sub s168;                  // 0x168
    char pad7[0x174 - 0x16C];
    RelA5B0Sub s174;                  // 0x174
    char pad8[0x248 - 0x178];
    RelA5B0Sub s248;                  // 0x248
    char pad9[0x25C - 0x24C];
    RelA5B0Sub s25c;                  // 0x25C
    char padA[0x268 - 0x260];
    RelA5B0Member* member268;         // 0x268: polymorphic member, released through slot 3
};

extern "C" void* fn_1_A5B0(RelA5B0Self* self, s16 flags) {
    if (self != 0) {
        self->member268->slot3();

        if (&self->s25c != 0) {
            self->s25c.vt = lbl_1_data_1C38;
            if (&self->s25c != 0) {
                self->s25c.vt = lbl_1_data_1B78;
                if (&self->s25c != 0) {
                    self->s25c.vt = lbl_1_data_1C04;
                }
            }
        }

        if (&self->s248 != 0) {
            self->s248.vt = lbl_1_data_1C54;
            if (&self->s248 != 0) {
                self->s248.vt = lbl_1_data_1BB0;
                if (&self->s248 != 0) {
                    self->s248.vt = lbl_1_data_1C04;
                }
            }
        }

        if (&self->s174 != 0) {
            self->s174.vt = lbl_1_data_1C8C;
            if (&self->s174 != 0) {
                self->s174.vt = lbl_1_data_1BE8;
                if (&self->s174 != 0) {
                    self->s174.vt = lbl_1_data_1C04;
                }
            }
        }

        if (&self->s168 != 0) {
            self->s168.vt = lbl_1_data_1B78;
            if (&self->s168 != 0) {
                self->s168.vt = lbl_1_data_1C04;
            }
        }

        if (&self->s94 != 0) {
            self->s94.vt = lbl_1_data_1BE8;
            if (&self->s94 != 0) {
                self->s94.vt = lbl_1_data_1C04;
            }
        }

        if (&self->s88 != 0) {
            self->s88.vt = lbl_1_data_1B78;
            if (&self->s88 != 0) {
                self->s88.vt = lbl_1_data_1C04;
            }
        }

        if (&self->s7c != 0) {
            self->s7c.vt = lbl_1_data_1B78;
            if (&self->s7c != 0) {
                self->s7c.vt = lbl_1_data_1C04;
            }
        }

        if (&self->s70 != 0) {
            self->s70.vt = lbl_1_data_1B78;
            if (&self->s70 != 0) {
                self->s70.vt = lbl_1_data_1C04;
            }
        }

        if (&self->s5c != 0) {
            self->s5c.vt = lbl_1_data_1CE0;
            if (&self->s5c != 0) {
                self->s5c.vt = lbl_1_data_1C04;
            }
        }

        if (&self->s48 != 0) {
            self->s48.vt = lbl_1_data_1CFC;
            if (&self->s48 != 0) {
                self->s48.vt = lbl_1_data_1C04;
            }
        }

        fn_1_9474(self, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
