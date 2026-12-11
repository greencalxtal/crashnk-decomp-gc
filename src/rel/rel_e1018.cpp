// REL unit .text 0xE1018..0xE1090: destructor that installs the vtable
// lbl_1_data_1266C at +4, releases the field at +0x34 through fn_1_69010 with
// the pool lbl_1_bss_16CB0, runs the base destructor fn_1_E07D8 with 0, frees
// the object with fn_80006E00 when flags (a short) is positive, and returns
// the object. 3 identical copies (src/rel/twins/dtor34_pool_free.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct TwinDtor34 {
    void* pad0;     // 0x00
    void* vt;       // 0x04
    char pad8[0x2C];
    void* f34;      // 0x34
};

extern "C" {
extern char lbl_1_data_1266C[];
extern char lbl_1_bss_16CB0;
void fn_1_69010(void* pool, void* p);
void fn_1_E07D8(void* self, int n);
void fn_80006E00(void* self);

void* fn_1_E1018(TwinDtor34* self, short flags) {
    if (self != 0) {
        self->vt = lbl_1_data_1266C;
        fn_1_69010(*(void**)&lbl_1_bss_16CB0, self->f34);
        fn_1_E07D8(self, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
}
