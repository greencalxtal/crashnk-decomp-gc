//@ reference: fn_1_23FCA0
// constructor that runs ${s1}, installs the vtable ${s2} at +0, stores the
// second argument at +0xF0 and returns the object (3 identical copies).
struct ${name}_CtorF0 {
    void* vt;       // 0x00
    char pad4[0xEC];
    void* f0F0;     // 0xF0
};

extern "C" void ${s1}(void* self);
extern "C" char ${s2}[];

extern "C" void* ${name}(${name}_CtorF0* self, void* arg) {
    ${s1}(self);
    self->vt = ${s2};
    self->f0F0 = arg;
    return self;
}
