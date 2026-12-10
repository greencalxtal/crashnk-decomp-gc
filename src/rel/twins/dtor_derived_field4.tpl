//@ reference: fn_1_240978
// Deleting destructor of a derived class, base destructor inlined; the
// deallocation call takes the object, the word at +4 and 26.
extern "C" void* ${s1}[];
extern "C" void* ${s2}[];
extern "C" void ${s3}(void* self, void* arg, int n);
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
            ${s3}(self, *(void**)((char*)self + 4), 26);
        }
    }
    return self;
}
