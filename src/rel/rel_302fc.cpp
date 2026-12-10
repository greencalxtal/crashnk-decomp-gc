// REL unit .text 0x302FC..0x30368: resets a handle object. Stores the data
// label at +0xC and the same label + 8 at +4, calls fn_1_AE80C on +4 with
// flags 0, then frees through fn_80006E00 when the count (a short) is
// positive. Returns the object. 4 identical copies elsewhere in the REL.
//
// Names are local placeholders: only offsets, symbols and callees are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

struct Hdr {
    char pad0[4];
    void* f4;
    char pad8[4];
    void* fC;
};

extern "C" {
extern char lbl_1_data_37F4;
void fn_1_AE80C(void* object, s32 flags);
void fn_80006E00(void* object);

void* fn_1_302FC(Hdr* self, s32 arg1) {
    if (self != 0) {
        self->fC = &lbl_1_data_37F4;
        self->f4 = (char*)&lbl_1_data_37F4 + 8;
        fn_1_AE80C(&self->f4, 0);
        if ((s16)arg1 > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
}
