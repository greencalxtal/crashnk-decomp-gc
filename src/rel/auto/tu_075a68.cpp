// REL unit .text 0x75A68..0x75A7C (auto/tu_075a68, AI difficulty).
//
// fn_1_75A68 stores its argument at +0 and the address lbl_1_data_E634 at +4.
// It is the base-class constructor of the AI objects (see fn_1_75D08).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct AiObj75A68 {
    void* key;      // 0x00
    void* vt;       // 0x04
};

extern "C" {
extern char lbl_1_data_E634[];

void fn_1_75A68(void* self, void* key) {
    AiObj75A68* o = (AiObj75A68*)self;
    o->key = key;
    o->vt = lbl_1_data_E634;
}
}
