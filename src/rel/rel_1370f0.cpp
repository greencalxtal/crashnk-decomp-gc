// REL unit .text 0x1370F0..0x13717C: arena allocator constructor (1 function).
//
// fn_1_1370F0 placement-constructs the global allocator in the block that
// fn_1_136A30 carved: it runs the base-class constructor fn_1_136B4C, installs
// the derived vtable lbl_1_data_18BB0, clears five fields and then calls the
// third virtual with (this + 0x34, size - 0x34, 0) -- the arena's own init over
// the memory after the object header. Returns the object.
//
// EQUIVALENT: the body is the retail one; GC/2.7 coalesces `base` and `self`
// into one register, retail keeps both (an extra r29 copy and _savegpr_29).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

// mwcc vtable: two header words, then one word per virtual (slot n at 8 + 4n).
struct Arena {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* mem, u32 size, u32 flag); // 0x14
};

extern "C" {
extern char lbl_1_data_18BB0[];

void fn_1_136B4C(void* self, u32 arg);

void* fn_1_1370F0(u32 base, u32 size) {
    Arena* self = (Arena*)base;
    if (self != 0) {
        fn_1_136B4C(self, 0);
        *(void**)self = lbl_1_data_18BB0;
        ((u32*)self)[7] = 0;
        ((u32*)self)[8] = 0;
        ((u32*)self)[9] = 0;
        ((u32*)self)[10] = 0;
        ((u32*)self)[11] = 0;
    }
    self->v3((void*)(base + 0x34), size - 0x34, 0);
    return self;
}
}
