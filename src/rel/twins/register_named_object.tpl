//@ reference: fn_1_6C80C
// constructor of a named object: runs the base constructor, installs the
// vtable, stores the name, asks the object for its string through a virtual
// call and appends it to a global registry (15 more copies).
typedef unsigned long u32;
typedef int s32;

struct Node {
    void* obj;          // 0
    char name[0x3C];    // 4
};

struct Base {
    virtual void v0();          // 0x08
    virtual void v1();          // 0x0C
    virtual char* getName();    // 0x10
    void* f4;                   // 4
};

extern s32 ${s3};
extern Node ${s4}[];
extern void* ${s2}[];
extern "C" void ${s1}(void* self);
extern "C" char* ${s5}(char* dst, const char* src);

extern "C" Base* ${name}(Base* self, char* name) {
    ${s1}(self);
    self->f4 = name;
    *(void**)self = ${s2};
    char* n = self->getName();
    Node* entry = &${s4}[${s3}];
    entry->obj = self;
    ${s5}(entry->name, n);
    ${s3}++;
    return self;
}
