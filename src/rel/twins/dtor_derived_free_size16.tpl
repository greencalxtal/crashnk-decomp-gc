//@ reference: fn_1_37FE4
// deleting destructor of a derived class whose base destructor is inlined:
// installs the derived vtable, runs the base destructor, and for a positive
// delete flag hands the object, the word at +4 and the object size (16) to
// the deallocation function. Variant of dtor_derived_free_size19.
extern "C" {
void* ${s1}[];
void* ${s2}[];
void ${s3}(void* self, void* arg, int n);

static inline void ${name}_base(void* self) {
    if (self != 0) {
        *(void**)self = ${s2};
    }
}

void* ${name}(void* self, short flags) {
    if (self != 0) {
        *(void**)self = ${s1};
        ${name}_base(self);
        if (flags > 0) {
            ${s3}(self, *(void**)((char*)self + 4), 16);
        }
    }
    return self;
}
}
