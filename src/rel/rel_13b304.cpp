// REL unit .text 0x13B304..0x13B5B4: the VV file-device singleton. The release
// loop fn_1_13B304 was already carved; this unit now covers the rest of
// auto/tu_13b304 (0x13B388..0x13B5B4) as well.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_80006E00(void* self);

extern "C" void* fn_1_13B304(char* self, short arg1) {
    if (self != 0) {
        for (int i = 0; i < *(int*)(self + 4); i++) {
            char* object = *(char**)(self + 0x20 + i * 4);
            void (*release)(void*) =
                *(void (**)(void*))((char*)*(void**)(object + 4) + 0xC);
            release(object);
        }
        if (arg1 > 0)
            fn_80006E00(self);
    }
    return self;
}

// The rest of the region: singleton setup, the device state machine and the
// (handler, argument) table append. Names are local placeholders: only
// offsets, vtable slots and call targets are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;

struct VObject {
    void** vtable;
};

extern "C" char* lbl_1_bss_48BE0;
extern "C" char lbl_1_data_1AF88[];
extern "C" char lbl_1_data_1AF8C[];

extern "C" void fn_1_13BB20(void* self, int index, void* a, void* b);
extern "C" int fn_1_13B570(void* self, void* a, void* b);
extern "C" void* vvFsDeviceGCNDvd_getMetaObject(void* self);
extern "C" void* vvFsDeviceGob_getMetaObject(void* self);

extern "C" void* fn_1_13B388(void* self) {
    if (lbl_1_bss_48BE0 == 0) {
        void** vt = *(void***)self;
        char* p = (char*)((void* (*)(void*, int))vt[0x1C / 4])(self, 0x6C);
        if (p != 0) {
            *(void**)p = self;
            *(u32*)(p + 4) = 0;
            *(u32*)(p + 0x38) = 0;
            for (int k = 0; k < 3; k++) {
                *(u32*)(p + 0x54 + k * 8) = 0;
            }
        }
        lbl_1_bss_48BE0 = p;
        fn_1_13B570(lbl_1_bss_48BE0, lbl_1_data_1AF88, vvFsDeviceGCNDvd_getMetaObject(self));
        fn_1_13B570(lbl_1_bss_48BE0, lbl_1_data_1AF8C, vvFsDeviceGob_getMetaObject(self));
    }
    return lbl_1_bss_48BE0;
}

extern "C" void fn_1_13B468(void* self) {
    char* p = (char*)self;
    u8 any = 0;
    for (;;) {
        u8 changed = 0;
        int n = *(int*)(p + 0x38);
        for (int i = 0; i < n; i++) {
            void* obj = *(void**)(p + 0x3C + i * 4);
            void** vt = *(void***)((char*)obj + 4);
            int state = ((int (*)(void*))vt[0x90 / 4])(obj);
            int done = (state == 1 || state == 0x13 || (state >= 0xD && state < 0x10));
            if (!done) {
                if (any != 0) {
                    if (((u8 (*)(void*))vt[0x94 / 4])(obj) != 0) {
                        continue;
                    }
                }
            }
            fn_1_13BB20(p, 0, (void*)(any != 0 ? 2 : 1), 0);
            any = 1;
            changed = 1;
        }
        if (changed == 0) {
            break;
        }
    }
    if (any != 0) {
        fn_1_13BB20(p, 0, (void*)3, 0);
    }
}

extern "C" int fn_1_13B570(void* self, void* a, void* b) {
    char* p = (char*)self;
    if (*(int*)(p + 4) >= 6) {
        return 0;
    }
    int i = *(int*)(p + 4);
    *(void**)(p + 8 + i * 4) = a;
    i = *(int*)(p + 4);
    *(void**)(p + 0x20 + i * 4) = b;
    *(int*)(p + 4) = i + 1;
    return 1;
}
