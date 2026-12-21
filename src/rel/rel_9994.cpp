// REL unit .text 0x9994..0x9AB4 (fn_1_9994, 0x120 B): deleting destructor of a
// class with three vtable-bearing base subobjects at +0x138, +0x120 and +0x48
// (each installs three vtables in turn, most derived first, the shared root
// vtable last), and a polymorphic member at +0x148 that is released through its
// virtual slot 3 before the base destructor fn_1_9474 runs. The vtable-pointer
// stores are guarded by a null test on each adjusted subobject address.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

extern "C" {
void* lbl_1_data_1B5C[];
void* lbl_1_data_1B78[];
void* lbl_1_data_1B94[];
void* lbl_1_data_1BB0[];
void* lbl_1_data_1BCC[];
void* lbl_1_data_1BE8[];
void* lbl_1_data_1C04[];
void* fn_1_9474(void* self, s32 flags);
void fn_80006E00(void* ptr);
}

// Polymorphic member type: retail calls its virtual method at vtable +0xC, which
// mwcc places right after one earlier virtual (the first lands at +8).
struct Rel9994Member {
    virtual void slot0();
    virtual void slot3();
};

// Base subobject whose only field is its vtable pointer (at +0).
struct Rel9994Sub {
    void* vt;
};

struct Rel9994Self {
    char pad0[0x48];
    Rel9994Sub s48;        // 0x48
    char pad1[0x120 - 0x4C];
    Rel9994Sub s120;       // 0x120
    char pad2[0x138 - 0x124];
    Rel9994Sub s138;       // 0x138
    char pad3[0x148 - 0x13C];
    Rel9994Member* member148;  // 0x148: polymorphic member, released through slot 3
};

extern "C" void* fn_1_9994(Rel9994Self* self, s16 flags) {
    if (self != 0) {
        self->member148->slot3();

        if (&self->s138 != 0) {
            self->s138.vt = lbl_1_data_1B5C;
            if (&self->s138 != 0) {
                self->s138.vt = lbl_1_data_1B78;
                if (&self->s138 != 0) {
                    self->s138.vt = lbl_1_data_1C04;
                }
            }
        }

        if (&self->s120 != 0) {
            self->s120.vt = lbl_1_data_1B94;
            if (&self->s120 != 0) {
                self->s120.vt = lbl_1_data_1BB0;
                if (&self->s120 != 0) {
                    self->s120.vt = lbl_1_data_1C04;
                }
            }
        }

        if (&self->s48 != 0) {
            self->s48.vt = lbl_1_data_1BCC;
            if (&self->s48 != 0) {
                self->s48.vt = lbl_1_data_1BE8;
                if (&self->s48 != 0) {
                    self->s48.vt = lbl_1_data_1C04;
                }
            }
        }

        fn_1_9474(self, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
