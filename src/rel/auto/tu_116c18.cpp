// REL unit .text 0x116C18..0x116FEC: fn_1_116C18
//
// Teardown of the post-race screen object. Three refcounted pointers (+4, +8,
// +C; refcount in the word at +4, freed through fn_800590E4 when the low 23
// bits reach zero), eight polymorphic slots at +14, ten at +34 (released in the
// order 34..50, 58, 54), then two sub-objects at +694 and +778 are torn down.
// Polymorphic release: slot 2 of the object's own vtable (at +4) with -1, then
// slot 11 of the inner object at +0 with the object as argument.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef void (*MethodFn)(void* self, void* arg);

struct Inner {
    MethodFn* vt;
};

struct PolyObj {
    Inner* f0;       // 0x00
    MethodFn* f4;    // 0x04: vtable of this object
};

struct RefObj {
    void* f0;        // 0x00
    int count;       // 0x04: low 23 bits are the users, freed at zero
};

struct Screen {
    char pad0[4];           // 0x00 (not touched here)
    RefObj* f4;             // 0x04
    RefObj* f8;             // 0x08
    RefObj* fC;             // 0x0C
    char pad10[4];          // 0x10
    PolyObj* f14[8];        // 0x14..0x33
    PolyObj* f34[10];       // 0x34..0x5B: 0x34..0x50, then 0x58, 0x54 (retail order)
};

extern "C" {
void fn_800590E4(void* p);
void fn_1_116398(void* p);
void fn_1_115ED0(void* p);
}

static void release_ref(RefObj** slot) {
    RefObj* r = *slot;
    if (r != 0) {
        r->count = r->count - 1;
        if ((r->count & 0x7FFFFF) == 0) {
            fn_800590E4(r);
        }
    }
    *slot = 0;
}

static void release_poly(PolyObj** slot) {
    PolyObj* o = *slot;
    if (o != 0) {
        o->f4[2](o, (void*)-1);
        Inner* in = o->f0;
        in->vt[11](in, o);
        *slot = 0;
    }
}

extern "C" void fn_1_116C18(Screen* self) {
    release_ref(&self->f8);
    release_ref(&self->fC);
    release_ref(&self->f4);

    for (int i = 0; i < 8; i++) {
        release_poly(&self->f14[i]);
    }
    release_poly(&self->f34[0]);
    release_poly(&self->f34[1]);
    release_poly(&self->f34[2]);
    release_poly(&self->f34[3]);
    release_poly(&self->f34[4]);
    release_poly(&self->f34[5]);
    release_poly(&self->f34[6]);
    release_poly(&self->f34[7]);
    release_poly(&self->f34[9]);
    release_poly(&self->f34[8]);

    fn_1_116398((char*)self + 0x694);
    fn_1_115ED0((char*)self + 0x778);
}
