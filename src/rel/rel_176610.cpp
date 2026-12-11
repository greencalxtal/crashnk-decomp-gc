// REL unit .text 0x176610..0x17669C (tu_1764a8).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): destructor chain.
// Runs the base destructor, overwrites the +0x1C vtable pointer with the
// three class vtables in turn (the retail null checks on a non-null member
// address are always false), then frees the object when the signed size is
// positive.

typedef signed short s16;

extern "C" void fn_1_17669C(void*);
extern "C" void fn_80006E00(void*);
extern char lbl_1_data_BB0;
extern char lbl_1_data_BE0;
extern char lbl_1_data_C10;

extern "C" void* fn_1_176610(void* self, s16 size) {
    if (self == 0) {
        return self;
    }
    fn_1_17669C(self);
    *(void**)((char*)self + 0x1C) = &lbl_1_data_BB0;
    *(void**)((char*)self + 0x1C) = &lbl_1_data_BE0;
    *(void**)((char*)self + 0x1C) = &lbl_1_data_C10;
    if (size > 0) {
        fn_80006E00(self);
    }
    return self;
}
