// REL unit .text 0x23703C..0x237090: registers the global object
// at lbl_1_bss_611B0 (self-linked at +0xC, zero at +4,
// 0x8000001B at +8) with __register_global_object.

typedef unsigned int u32;
typedef signed long s32;

extern char lbl_1_bss_611B0[];
extern char lbl_1_bss_611A4[];

extern "C" {
void fn_1_237090(void* arg0, short flag);
void __register_global_object(void* obj, void* dtor, void* slot, int zero, void* tail);
}

extern "C" void fn_1_23703C() {
    char* obj = lbl_1_bss_611B0;
    void* tail = obj + 0xC;
    *(void**)(obj + 0) = tail;
    *(s32*)(obj + 4) = 0;
    *(u32*)(obj + 8) = 0x8000001B;
    __register_global_object(obj, (void*)fn_1_237090, lbl_1_bss_611A4, 0, tail);
}
