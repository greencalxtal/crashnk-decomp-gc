// REL unit .text 0x179630..0x1796B4 (carved from auto/tu_1795ac).
//
// fn_1_179630 releases the member at self+0x4: it destroys it through
// fn_1_17929C, calls its virtual slot 9 with the member as the argument, clears
// the member and, for a positive signed 16-bit flag, frees self through
// fn_80006E00. It returns self (the deleting-destructor shape).
//
// The virtual call passes the vtable pointer in the first argument register
// and the object in the second (retail: lwz r3,0(r31); mr r4,r31; lwz
// r12,0x2C(r12); bctrl), so the slot is modelled as a table entry rather than
// a C++ virtual method.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct FuncTable {
    void (*slots[16])(void* vtable, void* self);   // retail reads the function at 0x2C
};

struct VTable {
    FuncTable* table;           // first word of the object's vtable
};

struct PoolObj {
    VTable* vtable;             // 0x00
    unsigned char pad04[8];     // 0x04
    u32* field0C;               // 0x0C
};

struct Reader {
    unsigned char pad00[4];     // 0x00
    PoolObj* field04;           // 0x04
};

extern "C" {
void fn_1_17929C(void* self, int count);
void fn_80006E00(void* p);

void* fn_1_179630(Reader* self, int flags) {
    if (self != 0) {
        PoolObj* obj = self->field04;
        if (obj != 0) {
            fn_1_17929C(obj, -1);
            obj->vtable->table->slots[11](obj->vtable, obj);
        }
        self->field04 = 0;
        if ((short)flags > 0)
            fn_80006E00(self);
    }
    return self;
}
} // extern "C"
