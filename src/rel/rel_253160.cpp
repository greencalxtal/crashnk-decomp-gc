// REL unit .text 0x253160..0x2531E4 (inside auto/tu_252ad4): scans the
// self->0x100 array of self->0xFC pointers and returns the first non-zero
// result of vtable slot 0x34(arg).

extern "C" {
int fn_1_253160(char* self, void* arg) {
    int count = *(int*)(self + 0xFC);
    char* p = *(char**)(self + 0x100);
    char* end = p + count * 4;
    int result = 0;
    while (p < end) {
        void* obj = *(void**)p;
        result = (*(int (**)(void*, void*))(*(char**)obj + 0x34))(obj, arg);
        if (result != 0)
            break;
        p += 4;
    }
    return result;
}
}
