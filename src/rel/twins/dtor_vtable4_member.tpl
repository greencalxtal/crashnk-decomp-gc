//@ reference: fn_1_153368
// deleting destructor of a class whose vtable word sits at +4: resets it,
// destroys the member at +0x10 through its virtual destructor, resets the base
// vtable and frees when the flag is positive (25 more copies).
typedef unsigned long u32;
typedef int s32;
typedef short s16;

struct Member {
    void* pad0;              // 0
    virtual void destroy();  // vtable at +4
};

extern void* ${s1}[];
extern void* ${s2}[];
extern "C" void ${s3}(void* ptr);

extern "C" void* ${name}(void* self, s16 flags) {
    if (self != 0) {
        ((void**)self)[1] = ${s1};
        Member* m = *(Member**)((char*)self + 0x10);
        m->destroy();
        if (self != 0) {
            ((void**)self)[1] = ${s2};
        }
        if (flags > 0) {
            ${s3}(self);
        }
    }
    return self;
}
