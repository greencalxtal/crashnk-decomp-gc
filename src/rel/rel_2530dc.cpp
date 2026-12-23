// REL unit .text 0x2530DC..0x253160 (Havok subspace): returns the first
// non-zero result of vtable slot 0x38(arg) over the entity collections
// (count 0xFC, array 0x100). Sibling of fn_1_253160 (slot 0x34).

extern "C" {
void* fn_1_2530DC(char* self, void* arg) {
    void** p = *(void***)(self + 0x100);
    void* result = 0;
    while (p < *(void***)(self + 0x100) + *(int*)(self + 0xFC)) {
        void* obj = *p;
        result = (*(void* (**)(void*, void*))(*(char**)obj + 0x38))(obj, arg);
        if (result != 0)
            break;
        p++;
    }
    return result;
}
}
