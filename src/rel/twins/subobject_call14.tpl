//@ reference: fn_1_21AC8
// forwards the address of the subobject at +0x14 to ${s1} (the addi variant
// of fwd_14, which loads the pointer at +0x14)
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* self, void* a1) {
    return ${s1}((char*)self + 0x14, a1);
}
