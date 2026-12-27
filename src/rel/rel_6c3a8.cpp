// REL unit .text 0x6C3A8..0x6C3D0: forwards the object at +0, offset +0x64,
// to fn_800A76F8. EQUIVALENT, not matching (docs/EQUIVALENT.md).

extern "C" {
extern void fn_800A76F8(void*, void*);
}

extern "C" void fn_1_6C3A8(char* self, void* q) {
    fn_800A76F8(*(char**)self + 0x64, q);
}
