// REL unit .text 0x1DB248..0x1DB2B8 (VV rendering: a forwarding call and the
// header float statics initializer).
typedef unsigned char u8;
typedef float f32;

struct Target {
    void** vt;
};

extern "C" {
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern char lbl_1_bss_53950[];
void fn_1_1DB288();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1DB288;
#pragma force_active off

extern "C" void fn_1_1DB248(u8* self) {
    Target* t = *(Target**)(self + 0x68);
    if (t) ((void (*)(Target*, void*))t->vt[0x50 / 4])(t, self + 0x20);
}

extern "C" void fn_1_1DB288() {
    char* b = lbl_1_bss_53950;
    *(f32*)(b + 0x80) = *(f32*)__float_epsilon;
    *(f32*)(b + 0x84) = *(f32*)__float_max;
    *(f32*)(b + 0x88) = *(f32*)__float_min;
}
