// REL unit .text 0x432C..0x44EC (from tu_00432c).
//
// fn_1_432C tears a manager down: for each of the 11 handles at +0x58 it
// releases the object through vtable +0x7C, calls fn_1_4A48 and clears the
// slot; then it releases the 4 objects of the allocator at +0x54 through
// fn_1_136A10 and finishes with fn_1_1367F4(alloc, 1).
// fn_1_445C shuts the memory system at lbl_1_bss_760 down: vtable +0xC on the
// arena at +0x134, a page deallocation of the block at +0x12C sized by the
// rodata table + 0xE78, then vtable +0x7C on the object at +0x128.
// fn_1_440C only spills the varargs register save area; it has no observable
// effect (an empty varargs hook).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct MemSystem {
    u8 pad00[0x128];
    void* field128;     // 0x128
    void* field12C;     // 0x12C
    void* field130;     // 0x130
    void* field134;     // 0x134
};

struct Manager {
    u8 pad00[0x54];
    void* field54;      // 0x54
    void* handles[11];  // 0x58
};

typedef void (*VFnRet)(void*, void*, int);  // hidden return buffer, this, arg
typedef void (*VFn1)(void*, int);           // this, arg
typedef void (*VFn0)(void*);                // this

extern "C" {
extern MemSystem lbl_1_bss_760;
extern int lbl_1_rodata_20[4];

void fn_1_440C(int, ...);
void fn_1_4BD0(Manager*, int);
void fn_1_4A48(Manager*, int, int);
void* fn_1_136A10(void*, int);
void fn_1_1367F4(void*, int);
void fn_80195458(void*, u32);

void fn_1_432C(Manager* self) {
    fn_1_440C(0);
    for (int i = 0; i < 11; i++) {
        void* o = self->handles[i];
        if (o != 0) {
            fn_1_4BD0(self, i);
            u8 ret[0x20];
            (*(VFnRet)(*(u8**)o + 0x7C))(ret, o, 0);
            fn_1_4A48(self, i, 1);
            self->handles[i] = 0;
        }
    }
    for (int j = 0; j < 4; j++) {
        void* p = fn_1_136A10(self->field54, j);
        (*(VFn1)(*(u8**)p + 0x7C))(p, 1);
    }
    fn_1_1367F4(self->field54, 1);
}

void fn_1_445C() {
    MemSystem* m = &lbl_1_bss_760;
    void* arena = m->field134;
    (*(VFn0)(*(u8**)arena + 0xC))(arena);

    int total = 0;
    for (int i = 0; i < 4; i++)
        total += lbl_1_rodata_20[i];
    fn_80195458(m->field12C, (u32)(total + 0xE78));

    void* obj = m->field128;
    u8 ret[0x18];
    (*(VFnRet)(*(u8**)obj + 0x7C))(ret, obj, 0);
}

void fn_1_440C(int, ...) {
}
} // extern "C"
