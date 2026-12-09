//@ reference: fn_1_A4578
// deleting destructor: vtable pointer at +4
extern "C" void* ${s1}[];
extern "C" void ${s2}(void* ptr);
extern "C" void* ${name}(void* self, short flags) {
    if (self != 0) {
        ((void**)self)[1] = ${s1};
        if (flags > 0) {
            ${s2}(self);
        }
    }
    return self;
}
