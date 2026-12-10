// REL unit .text 0x40B98..0x40C08: assigns a reference-counted pointer to the
// member at +0xC: adds a reference to the new object, releases the old one and
// stores. 1 more copy (src/rel/twins/ref_assign_0c.tpl).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

struct RefObj {
    void* vt;   // 0
    s32 count;  // 4
};

struct Holder {
    char _00[0xC];
    RefObj* ref;
};

extern "C" void fn_800590E4(RefObj*);

extern "C" void fn_1_40B98(Holder* self, RefObj* b) {
    if (b)
        b->count++;
    RefObj* old = self->ref;
    if (old) {
        old->count--;
        if ((old->count & 0x7FFFFF) == 0)
            fn_800590E4(old);
    }
    self->ref = b;
}
