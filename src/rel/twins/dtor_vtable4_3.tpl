//@ reference: fn_1_C018
// deleting destructor of a class three levels deep: vtable pointer at +4,
// each base destructor inlined and resetting the vtable
extern "C" void* ${s1}[];
extern "C" void* ${s2}[];
extern "C" void* ${s3}[];
extern "C" void ${s4}(void* ptr);
static inline void ${name}_base2(void* self) {
    if (self != 0) {
        ((void**)self)[1] = ${s3};
    }
}
static inline void ${name}_base1(void* self) {
    if (self != 0) {
        ((void**)self)[1] = ${s2};
        ${name}_base2(self);
    }
}
extern "C" void* ${name}(void* self, short flags) {
    if (self != 0) {
        ((void**)self)[1] = ${s1};
        ${name}_base1(self);
        if (flags > 0) {
            ${s4}(self);
        }
    }
    return self;
}
