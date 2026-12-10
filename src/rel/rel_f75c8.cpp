// REL unit .text 0xF75C8..0xF765C (carved from auto/tu_0f71ac).
//
// Destructor of a small refcounted holder: releases the object at +0xC (the
// retail code releases it once, clears the field and then repeats the release
// test on the cleared field, which is dead), then calls fn_1_8E10 on itself.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

struct Ref {
    void** vt;      // 0x00
    s32 refs;       // 0x04
};

struct Holder {
    char pad00[0xC];
    Ref* obj;       // 0x0C
};

extern "C" {
void fn_800590E4(Ref*);
void fn_1_8E10(Holder*);

void fn_1_F75C8(Holder* self) {
    if (self == 0)
        return;

    Ref* p = self->obj;
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
    self->obj = 0;
    Ref* q = self->obj;
    if (q != 0) {
        q->refs--;
        if ((q->refs & 0x7FFFFF) == 0)
            fn_800590E4(q);
    }
    fn_1_8E10(self);
}
} // extern "C"
