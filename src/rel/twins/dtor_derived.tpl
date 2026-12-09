//@ reference: fn_1_A5FAC
// deleting destructor of a derived class, base destructor inlined
extern "C" void* ${s1}[];
extern "C" void* ${s2}[];
extern "C" void ${s3}(void* ptr);
static inline void ${name}_base(void* self) {
    if (self != 0) {
        *(void**)self = ${s2};
    }
}
extern "C" void* ${name}(void* self, short flags) {
    if (self != 0) {
        *(void**)self = ${s1};
        ${name}_base(self);
        if (flags > 0) {
            ${s3}(self);
        }
    }
    return self;
}
