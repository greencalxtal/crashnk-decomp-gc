//@ reference: fn_1_E1018
// destructor that installs the vtable ${s1} at +4, releases the field at
// +0x34 through ${s3} with the pool ${s2}, runs the base destructor ${s4}
// with 0, frees the object with ${s5} when flags (a short) is positive, and
// returns the object (3 identical copies).
struct ${name}_Dtor34 {
    void* pad0;     // 0x00
    void* vt;       // 0x04
    char pad8[0x2C];
    void* f34;      // 0x34
};

extern "C" {
extern char ${s1}[];
extern char ${s2};
void ${s3}(void* pool, void* p);
void ${s4}(void* self, int n);
void ${s5}(void* self);

void* ${name}(${name}_Dtor34* self, short flags) {
    if (self != 0) {
        self->vt = ${s1};
        ${s3}(*(void**)&${s2}, self->f34);
        ${s4}(self, 0);
        if (flags > 0) {
            ${s5}(self);
        }
    }
    return self;
}
}
