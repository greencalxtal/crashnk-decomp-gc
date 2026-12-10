// REL unit .text 0x6C80C..0x6C8AC: constructor of a named object: runs the
// base constructor, installs the vtable, stores the name, asks the object for
// its string through a virtual call and appends it to a global registry.
// 15 more copies elsewhere in the REL.
// Names are placeholders: only offsets, symbols and callees are verified from
// the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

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

extern Node lbl_1_bss_1709C[];
extern s32 lbl_1_bss_1789C;
extern void* lbl_1_data_DE64[];
extern "C" void fn_1_6C664(void* self);
extern "C" char* strcpy(char* dst, const char* src);

extern "C" Base* fn_1_6C80C(Base* self, char* name) {
    fn_1_6C664(self);
    self->f4 = name;
    *(void**)self = lbl_1_data_DE64;
    char* n = self->getName();
    Node* entry = &lbl_1_bss_1709C[lbl_1_bss_1789C];
    entry->obj = self;
    strcpy(entry->name, n);
    lbl_1_bss_1789C++;
    return self;
}
