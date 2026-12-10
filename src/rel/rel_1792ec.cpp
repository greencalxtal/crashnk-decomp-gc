// REL unit .text 0x1792EC..0x17934C (carved from auto/tu_1792ec).
//
// Releases the member at self+4 through the virtual slot at vtable +0x2C on
// the object at self+0 (the member is the argument), then clears five fields
// in the retail order 4, 0xC, 0x10, 0x14, 8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct VTable {
    u32 pad00[0xB];           // 0x00
    void (*release)(void*);   // 0x2C
};

struct Owner {
    VTable* vtable;  // 0x00
};

struct Reader {
    Owner* field00;  // 0x00
    void* field04;   // 0x04
    u32 field08;     // 0x08
    u32 field0C;     // 0x0C
    u32 field10;     // 0x10
    u32 field14;     // 0x14
};

typedef void (*ReleaseFn)(void*, void*);

extern "C" void fn_1_1792EC(Reader* self) {
    void* member = self->field04;
    if (member != 0) {
        ReleaseFn release = *(ReleaseFn*)((char*)self->field00->vtable + 0x2C);
        release(self->field00, member);
    }
    self->field04 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field14 = 0;
    self->field08 = 0;
}
