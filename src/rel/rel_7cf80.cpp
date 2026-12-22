// REL unit .text 0x7CF80..0x7CFE0 (from tu_07cf80).
//
// Two adjustor thunks of a class whose base subobject sits at +4 (they tail
// call with `this - 4`), and the constructor of the object: it installs the
// owner at +0, clears the byte at +0x68, sets the three floats at 0x6C/0x70/
// 0x74 from one rodata constant and runs fn_1_7D01C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    void* owner;        // 0x00
    u8 pad04[0x68 - 4];
    u8 flag;            // 0x68
    float f6C;          // 0x6C
    float f70;          // 0x70
    float f74;          // 0x74
};

extern "C" {
extern float lbl_1_rodata_149F8;
void fn_1_7C7B0(void*, void*);
void fn_1_7CF14(void*);
void fn_1_7D01C(void*);

void fn_1_7CF80(char* self, void* a2) {
    fn_1_7C7B0(self - 4, a2);
}

void fn_1_7CF88(char* self) {
    fn_1_7CF14(self - 4);
}

Obj* fn_1_7CF90(Obj* self, void* owner) {
    self->owner = owner;
    self->flag = 0;
    self->f6C = lbl_1_rodata_149F8;
    self->f70 = lbl_1_rodata_149F8;
    self->f74 = lbl_1_rodata_149F8;
    fn_1_7D01C(self);
    return self;
}
} // extern "C"
