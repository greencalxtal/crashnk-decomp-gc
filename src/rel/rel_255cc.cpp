// REL unit .text 0x255CC..0x2578C (carved from auto/tu_0255cc).
//
// fn_1_255CC is a constructor taking (self, manager) and returning self: it
// records the manager at +0, allocates the five sub-objects at +4, +8, +0xC,
// +0x10 and +0x14/+0x18 through the manager's allocator (vtable slot 0x1C)
// and constructs each (fn_1_168F80, fn_1_258E0, fn_1_25A5C, fn_1_25E74),
// configures the first four with fn_1_168F08/fn_1_168A38, and finally
// initialises the two big members with fn_1_25AA0/fn_1_26140.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0255cc.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    void* manager; // 0x00
    void* field04; // 0x04
    void* field08; // 0x08
    void* field0C; // 0x0C
    void* field10; // 0x10
    void* field14; // 0x14
    void* field18; // 0x18
};

extern "C" {
void* fn_1_168F80(void* p, void* manager);
void* fn_1_258E0(void* p, void* manager);
void* fn_1_25A5C(void* p, void* manager);
void* fn_1_25E74(void* p, void* manager);
void fn_1_168F08(void* p, int n);
void fn_1_168A38(void* a, void* b);
void fn_1_25AA0(void* p);
void fn_1_26140(void* p);

Obj* fn_1_255CC(Obj* self, void* manager) {
    void* p;
    void** vt;

    self->manager = manager;

    vt = *(void***)manager;
    p = ((void* (*)(void*, int))vt[0x1C / 4])(manager, 0x40);
    if (p != 0)
        p = fn_1_168F80(p, manager);
    self->field04 = p;

    vt = *(void***)manager;
    p = ((void* (*)(void*, int))vt[0x1C / 4])(manager, 0x44);
    if (p != 0)
        p = fn_1_258E0(p, manager);
    self->field10 = p;

    vt = *(void***)manager;
    p = ((void* (*)(void*, int))vt[0x1C / 4])(manager, 0x40);
    if (p != 0)
        p = fn_1_168F80(p, manager);
    self->field0C = p;

    vt = *(void***)manager;
    p = ((void* (*)(void*, int))vt[0x1C / 4])(manager, 0x40);
    if (p != 0)
        p = fn_1_168F80(p, manager);
    self->field08 = p;

    fn_1_168F08(self->field0C, 1);
    fn_1_168F08(self->field08, 5);
    fn_1_168F08(self->field04, 5);
    fn_1_168F08(self->field10, 5);
    fn_1_168A38(self->field0C, self->field08);
    fn_1_168A38(self->field08, self->field04);
    fn_1_168A38(self->field04, self->field10);

    vt = *(void***)manager;
    p = ((void* (*)(void*, int))vt[0x1C / 4])(manager, 0x7C);
    if (p != 0)
        p = fn_1_25A5C(p, manager);
    self->field14 = p;

    vt = *(void***)manager;
    p = ((void* (*)(void*, int))vt[0x1C / 4])(manager, 0xC);
    if (p != 0)
        p = fn_1_25E74(p, manager);
    self->field18 = p;

    fn_1_25AA0(self->field14);
    fn_1_26140(self->field18);
    return self;
}
} // extern "C"
