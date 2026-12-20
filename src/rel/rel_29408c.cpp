// REL unit .text 0x29408C..0x29417C: two Havok physics helpers.
//
// fn_1_29408C stores its byte argument at +0xA4 and sets the flag at +0xA5
// to 1 when the sub-object at +0x80 exists, its vtable slot +0x10 returns 0
// and the stored byte is nonzero; otherwise it clears +0xA5.
//
// fn_1_2940FC walks the pointer array at +0x34 (count at +0x30) and, for each
// element whose byte +0x18 has bit 0x40 set, adds the element's scale at
// +0x1B0 times the Vec3 argument into the float triple at +0x80..+0x88.
//
// Names are local placeholders: only offsets, vtable slots and call targets
// are verified from retail. The retail vtable slot (+0x10) is index 2 of the
// first virtual, which sits at vtable offset 8 + 4 * index.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Sub {
    virtual void v08();
    virtual void v0C();
    virtual int v10();   // vtable +0x10
};

struct Obj1 {
    unsigned char pad00[0x80];
    Sub* sub80;          // 0x80
    unsigned char pad84[0xA4 - 0x84];
    unsigned char flagA4; // 0xA4: argument byte
    unsigned char flagA5; // 0xA5: result flag
};

struct Vec3 {
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
};

struct Elem {
    unsigned char pad00[0x18];
    unsigned char top18 : 1;   // 0x80
    signed char gate18 : 1;    // 0x40: gates the update
    unsigned char rest18 : 6;  // 0x3F
    unsigned char pad19[0x80 - 0x19];
    float acc80;            // 0x80
    float acc84;            // 0x84
    float acc88;            // 0x88
    unsigned char pad8C[0x1B0 - 0x8C];
    float scale1B0;         // 0x1B0
};

struct Owner {
    unsigned char pad00[0x30];
    unsigned int count;    // 0x30
    Elem** items;          // 0x34
};

extern "C" void fn_1_29408C(Obj1* self, unsigned char v) {
    self->flagA4 = v;
    Sub* s = self->sub80;
    if (s != 0 && s->v10() == 0 && self->flagA4 != 0) {
        self->flagA5 = 1;
    } else {
        self->flagA5 = 0;
    }
}

extern "C" void fn_1_2940FC(Owner* self, const Vec3* v) {
    Elem** begin = self->items;
    Elem** end = begin + self->count;
    for (Elem** it = begin; it != end; ++it) {
        Elem* e = *it;
        if (e->gate18) {
            float s = e->scale1B0;
            float px = s * v->x;
            float py = s * v->y;
            float pz = s * v->z;
            e->acc80 = e->acc80 + px;
            e->acc84 = e->acc84 + py;
            e->acc88 = e->acc88 + pz;
        }
    }
}
