// REL unit .text 0x169918..0x1699A8 (whole auto/tu_169918): setters of the
// object at self+0x04 and two wrappers that store a pair of globals into the
// singleton at lbl_1_bss_49064 and forward it to the serialiser at self+0x08.

extern "C" {
extern char lbl_1_bss_49064[];
void fn_1_16AFB0(int a, void* b, void* c, void* d);
void fn_1_16B130(int a, void* b, void* c, void* d);

void fn_1_169918(char* self, float value) {
    *(float*)(*(char**)(self + 0x04) + 0x28) = value;
}

void fn_1_169924(char* self, int value) {
    *(int*)(*(char**)(self + 0x04) + 0x1C) = value;
}

void fn_1_169930(char* self, int a, int b) {
    *(int*)(lbl_1_bss_49064 + 0x9E8) = a;
    *(int*)(lbl_1_bss_49064 + 0x9EC) = b;
    fn_1_16AFB0(*(int*)(self + 0x08), lbl_1_bss_49064, lbl_1_bss_49064,
                lbl_1_bss_49064);
}

void fn_1_16996C(char* self, char* message, int a, int b) {
    *(int*)(lbl_1_bss_49064 + 0x9E8) = a;
    *(int*)(lbl_1_bss_49064 + 0x9EC) = b;
    fn_1_16B130(*(int*)(self + 0x08), message, lbl_1_bss_49064,
                lbl_1_bss_49064);
}
}
