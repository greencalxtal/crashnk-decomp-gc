//@ reference: fn_1_21AC8
// forwards the address of the subobject at +0x14 to ${s1} (the addi variant
// of fwd_14, which loads the pointer at +0x14)
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self) {
    ${s1}((char*)self + 0x14);
}
