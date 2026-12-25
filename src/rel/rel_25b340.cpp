// REL unit .text 0x25B340..0x25B50C region: scale fields
// from lbl_1_data_358E8, list add/remove at +0x38 array
// (fn_1_23A1C8 append, fn_1_25AE08 erase), fn_1_25B42C
// slot+0x1C sweep gated by fn_1_25B50C, fn_1_25B4CC
// slot+0x1C forward, and fn_1_25B50C itself (early-out
// when *(arg0+0x1C) equals lbl_1_rodata_19F10; flag-byte
// at +0x5C selects the expand-and-test path vs the
// scan-for-flag path).

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern float lbl_1_data_358E8[];
extern float lbl_1_rodata_19F10;

typedef void (*Slot3Fn)(void* self, void* a, void* b);

extern "C" {
void fn_1_25B340(void* arg0, f32 farg0);
f32 fn_1_25B378(void* arg0);
void fn_1_25B38C(void* arg0, s32 arg1);
void fn_1_25B3D0(void* arg0, unsigned int arg1);
void fn_1_25B42C(void* arg0, void* arg1, void* arg2);
void fn_1_25B4CC(void* arg0, void* arg1, void* arg2);
u8 fn_1_25B50C(void* arg0, void* arg1);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void* fn_1_25AE08(void* arg0, void* elem);
u8 fn_1_2929A4(void* self, void* pair, s32 flag1, s32 flag2, void* vec);
}

extern "C" void fn_1_25B340(void* arg0_, f32 farg0) {
    char* arg0 = (char*)arg0_;
    *(f32*)(arg0 + 0x1C) = farg0 * lbl_1_data_358E8[0];
    *(f32*)(arg0 + 0x20) = farg0 * lbl_1_data_358E8[1];
    *(f32*)(arg0 + 0x24) = farg0 * lbl_1_data_358E8[2];
    *(f32*)(arg0 + 0x28) = farg0 * lbl_1_data_358E8[3];
}

extern "C" f32 fn_1_25B378(void* arg0_) {
    char* arg0 = (char*)arg0_;
    return *(f32*)(arg0 + 0x1C) / lbl_1_data_358E8[0];
}

extern "C" void fn_1_25B38C(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    s32 sp8 = arg1;
    fn_1_23A1C8(arg0 + 0x38,
                *(char**)(arg0 + 0x40) + *(s32*)(arg0 + 0x3C) * 4, 1, &sp8);
}

extern "C" void fn_1_25B3D0(void* arg0_, unsigned int arg1) {
    char* arg0 = (char*)arg0_;
    unsigned int* p = *(unsigned int**)(arg0 + 0x40);
    unsigned int* end = p + *(s32*)(arg0 + 0x3C);
    while (p != end && *p != arg1) {
        p++;
    }
    if (p != end) {
        fn_1_25AE08(arg0 + 0x38, p);
    }
}

extern "C" void fn_1_25B42C(void* arg0_, void* arg1, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    s32 pair[2];
    pair[0] = *(s32*)(arg2 + 0);
    pair[1] = *(s32*)(arg2 + 4);
    if (fn_1_25B50C(arg0_, pair) == 0) {
        s32 count = *(s32*)(arg0 + 0x30);
        for (s32 i = 0; i < count; i++) {
            void* entry = *(void**)(*(char**)(arg0 + 0x34) + i * 4);
            ((Slot3Fn*)(*(char**)entry))[7](entry, arg1, pair);
        }
    }
}

extern "C" void fn_1_25B4CC(void* arg0, void* arg1, void* arg2_) {
    char* arg2 = (char*)arg2_;
    s32 pair[2];
    pair[0] = *(s32*)(arg2 + 0);
    pair[1] = *(s32*)(arg2 + 4);
    ((Slot3Fn*)(*(char**)arg0))[7](arg0, arg1, pair);
}

extern "C" u8 fn_1_25B50C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    if (*(f32*)(arg0 + 0x1C) == lbl_1_rodata_19F10) {
        return 0;
    }
    if (*(u8*)(arg0 + 0x5C) != 0) {
        s32 flag1 = (f32)(*(s32*)(arg1 + 0) - *(s32*)(arg0 + 0x48)) +
                        (*(f32*)(arg1 + 4) - *(f32*)(arg0 + 0x4C)) >
                    *(f32*)(arg0 + 0x44);
        s32 flag2 = (f32)(*(s32*)(arg1 + 0) - *(s32*)(arg0 + 0x54)) +
                        (*(f32*)(arg1 + 4) - *(f32*)(arg0 + 0x58)) >
                    *(f32*)(arg0 + 0x50);
        if (flag1 == 0 && flag2 == 0) {
            return 0;
        }
        if (flag1 != 0) {
            *(s32*)(arg0 + 0x48) = *(s32*)(arg1 + 0);
            *(f32*)(arg0 + 0x4C) = *(f32*)(arg1 + 4);
        }
        if (flag2 != 0) {
            *(s32*)(arg0 + 0x54) = *(s32*)(arg1 + 0);
            *(f32*)(arg0 + 0x58) = *(f32*)(arg1 + 4);
        }
        u8 result = 1;
        s32 pair[2];
        pair[0] = *(s32*)(arg1 + 0);
        pair[1] = *(s32*)(arg1 + 4);
        s32 count = *(s32*)(arg0 + 0x3C);
        for (s32 i = 0; i < count; i++) {
            void* entry = *(void**)(*(char**)(arg0 + 0x40) + i * 4);
            result &= fn_1_2929A4(entry, pair, flag1, flag2, arg0 + 0x1C);
        }
        if (result == 0) {
            return 0;
        }
        *(u8*)(arg0 + 0x5C) = 0;
        for (s32 i = 0; i < count; i++) {
            void* entry = *(void**)(*(char**)(arg0 + 0x40) + i * 4);
            ((Slot3Fn*)(*(char**)entry))[7](entry, 0, (void*)1);
        }
        return 1;
    }
    s32 count = *(s32*)(arg0 + 0x3C);
    for (s32 i = 0; i < count; i++) {
        void* entry = *(void**)(*(char**)(arg0 + 0x40) + i * 4);
        if ((*(u8*)((char*)entry + 0x18) & 0x40) != 0) {
            *(u8*)(arg0 + 0x5C) = 1;
            for (s32 j = 0; j < count; j++) {
                void* e2 = *(void**)(*(char**)(arg0 + 0x40) + j * 4);
                ((Slot3Fn*)(*(char**)e2))[7](e2, (void*)1, (void*)1);
            }
            return 0;
        }
    }
    return 1;
}
