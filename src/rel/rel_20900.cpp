// REL unit .text 0x020900..0x0209B0 (whole auto/tu_020900): element getter of
// the array at self+0x728 and a walk of the list at self+0x738 that lets each
// element's virtual +0x14 consume one value and stores the updated value at
// self+0x71FC.

extern "C" {
void fn_1_20604(void* out, void* container);
void fn_1_205F8(void* out, void* container);

int fn_1_20900(char* self, int index) {
    return *(int*)(self + 0x728 + index * 4);
}

void fn_1_20910(char* self, int value) {
    int v = value;
    void* it;
    fn_1_20604(&it, self + 0x738);
    while (1) {
        void* end;
        fn_1_205F8(&end, self + 0x738);
        if (it == end)
            break;
        char* node = (char*)it;
        void* obj = *(void**)(node + 0x08);
        (*(void (**)(void*, int, int*, int))(*(char**)obj + 0x14))(obj, 0, &v, 0);
        it = *(void**)node;
    }
    *(int*)(self + 0x71FC) = v;
}
}
