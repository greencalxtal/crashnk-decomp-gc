// REL unit .text 0x75864..0x758A4 (auto/tu_075864, AI difficulty).
//
// fn_1_75864 stores its key argument at +0 and the address lbl_1_data_E590 at
// +4, runs the setup fn_1_75954 on the object and returns the object.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

struct AiObj75864 {
    s32 key;        // 0x00
    void* vt;       // 0x04
};

extern "C" {
extern char lbl_1_data_E590[];
void fn_1_75954(void* self);

void* fn_1_75864(void* self, s32 key) {
    AiObj75864* o = (AiObj75864*)self;
    o->key = key;
    o->vt = lbl_1_data_E590;
    fn_1_75954(self);
    return self;
}
}
