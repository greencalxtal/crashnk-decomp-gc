// REL unit .text 0x20C4B8..0x20C554: static initializer of the three handles
// at lbl_1_bss_5CA40 +0x334/0x344/0x354 (used by rel_20bdd4), listed in .ctors.
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned long u32;
typedef float f32;

struct Node {
    void** vt;  // 0x0
    u32 rc;     // 0x4
};

extern "C" void fn_800590E4(void* object);

static inline void release(Node* o) {
    if (o != 0) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" {
extern char lbl_1_bss_5CA40[];
void fn_1_1129C();
void fn_1_11140();
void fn_1_1EADE0();
void __register_global_object(void* object, void* dtor, void* regmem);
void fn_1_20C4B8();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_20C4B8;
#pragma force_active off

#define HANDLE(off) (*(Node**)(lbl_1_bss_5CA40 + off))

extern "C" void fn_1_20C4B8() {
    HANDLE(0x334) = 0;
    __register_global_object(&HANDLE(0x334), (void*)fn_1_1129C, lbl_1_bss_5CA40 + 0x328);
    HANDLE(0x344) = 0;
    __register_global_object(&HANDLE(0x344), (void*)fn_1_11140, lbl_1_bss_5CA40 + 0x338);
    HANDLE(0x354) = 0;
    __register_global_object(&HANDLE(0x354), (void*)fn_1_1EADE0, lbl_1_bss_5CA40 + 0x348);
}
