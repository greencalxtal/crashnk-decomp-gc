// Engine unit .text 0x8001E83C..0x8001E8F0: list teardown and lookup helpers
// (4 functions). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80046340(void* list, void* value);
extern "C" void* lbl_80233670;
extern "C" void* fn_8004606C(void* list, void* key, void* cmp);

extern "C" void fn_8001E83C(void* self, void* value) {
    fn_80046340(*(void**)((char*)self + 0x18), value);
}

extern "C" void* fn_8001E860(void* self, void* key) {
    if (*(unsigned char*)self != 0) {
        return fn_8004606C(*(void**)((char*)self + 0x18), lbl_80233670, key);
    }
    return 0;
}

extern "C" void fn_8001E8A8(void* self, void* value) {
    fn_80046340(*(void**)((char*)self + 0x24), value);
}

extern "C" void fn_8001E8CC(void* self, void* value) {
    fn_80046340(*(void**)((char*)self + 0x28), value);
}
