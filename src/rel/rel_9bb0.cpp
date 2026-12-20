// REL unit .text 0x9BB0..0x9D04 (replaces auto/tu_009bb0, 4 functions, 340 B).
//
// Status: fn_1_9C14 and fn_1_9CF0 match retail instruction for instruction;
// fn_1_9BB0 and fn_1_9C7C are equivalent (docs/EQUIVALENT.md): MWCC keeps
// the object in r30 and adds an 8-byte save, retail keeps it in r31.
//
//   fn_1_9BB0  (0x9BB0, 100 B): if fn_1_9E54() is set, the word at +0xC is
//              >= 3 and the word at +4 is zero, call fn_1_AE91C on the list
//              from fn_1_9E44() with flag (+0xC == 7).
//   fn_1_9C14  (0x9C14, 104 B): if the byte at +0x3D is set, clear it, bump the
//              word at +0x40 and call fn_1_2B954 with the value of
//              fn_1_9E6C(). Then fn_1_A85C(+0xD4, self, +0xD0) and fn_1_9E40.
//   fn_1_9C7C  (0x9C7C, 116 B): fn_1_A85C(+0x14, self, +0x10), then the same
//              tail as fn_1_9BB0.
//   fn_1_9CF0  (0x9CF0,  20 B): byte +6 = byte +4; byte +4 = byte +5.
//
// Endianness: the word at +4 is only tested for zero, and fn_1_9CF0 moves the
// bytes at +4..+7 by memory offset. Both are the same on either byte order,
// so the union holds a word for the test and a byte array for the moves.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;

struct List;

struct Obj {
    char pad0[4];
    union {
        s32 w04;     // +4: tested against zero
        u8 b04[4];   // +4..+7: b04[0] is the byte at +4, moved by fn_1_9CF0
    };
    s32 f08;
    s32 f0C;  // 0xC: state, compared with 3 and 7
    void* f10;
    void* f14;
    char pad18[0x25];
    u8 b3D;   // 0x3D: pending flag
    char pad3E[2];
    s32 f40;  // 0x40: counter
    char pad44[0x8C];
    void* fD0;
    void* fD4;
};

extern "C" {

u8 fn_1_9E54(void);
List* fn_1_9E44(void);
void* fn_1_9E6C(void);
void fn_1_9E40(void* self);
void fn_1_A85C(void* a, void* b, void* c);
void fn_1_AE91C(List* list, int arg);
void fn_1_2B954(void* obj);

void fn_1_9BB0(Obj* self) {
    if (fn_1_9E54()) {
        if (self->w04 == 0 && self->f0C >= 3) {
            fn_1_AE91C(fn_1_9E44(), self->f0C == 7);
        }
    }
}

void fn_1_9C14(Obj* self) {
    if (self->b3D != 0) {
        fn_1_2B954(fn_1_9E6C());
        self->b3D = 0;
        self->f40 = self->f40 + 1;
    }
    fn_1_A85C(self->fD4, self, self->fD0);
    fn_1_9E40(self);
}

void fn_1_9C7C(Obj* self) {
    fn_1_A85C(self->f14, self, self->f10);
    if (fn_1_9E54()) {
        if (self->w04 == 0 && self->f0C >= 3) {
            fn_1_AE91C(fn_1_9E44(), self->f0C == 7);
        }
    }
}

void fn_1_9CF0(Obj* self) {
    self->b04[2] = self->b04[0];
    self->b04[0] = self->b04[1];
}

}
