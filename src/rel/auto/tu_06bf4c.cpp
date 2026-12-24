// REL unit .text 0x6BF4C..0x6C0D8: switch the state of a pool slot, set the
// object's rate and advance the slot's timers.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef int s32;
typedef unsigned char u8;

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern void* lbl_1_bss_16CB0;
void fn_1_1D8454(void* object);
void fn_1_21B034(void* object);
void* fn_1_21AFC0(void* object);
void fn_800A6EFC(void* matrix, Vec3* out);
u8 fn_1_1D8070(void* object, Vec3* v);
void fn_1_68BB4(void* manager);
void fn_1_68BB8(void* manager);
void fn_1_6C754(void* object, void* record, s32 delta);
}

extern "C" s32 fn_1_6BF4C(char* self, s32 state) {
    if (*(s32*)(self + 0x28) == state) {
        return 1;
    }
    switch (*(s32*)(self + 0x28)) {
    case 0:
        break;
    case 1:
        fn_1_1D8454(*(void**)self);
        *(u8*)(*(char**)self + 0xE8) = 0;
        break;
    case 2:
        fn_1_21B034(*(void**)(self + 0x2C));
        break;
    }
    *(s32*)(self + 0x28) = state;
    switch (*(s32*)(self + 0x28)) {
    case 0:
        break;
    case 1: {
        Vec3 v;
        fn_800A6EFC(*(char**)self + 0x64, &v);
        if (!fn_1_1D8070(*(void**)self, &v)) {
            return 0;
        }
        *(u8*)(*(char**)self + 0xE8) = 1;
        *(u8*)(*(char**)self + 0x60) = 0;
        break;
    }
    case 2:
        *(void**)(self + 0x2C) = fn_1_21AFC0(*(void**)self);
        break;
    }
    *(u8*)(self + 0x30) = 0;
    return 1;
}

extern "C" void fn_1_6C054(char* self, float rate) {
    *(float*)(*(char**)self + 0x5C) = rate;
}

extern "C" void fn_1_6C060(char* self, s32 delta) {
    void* manager = lbl_1_bss_16CB0;
    fn_1_68BB4(manager);
    if (*(void**)(self + 4) != 0) {
        fn_1_6C754(*(void**)(self + 4), self, delta);
    }
    char* obj = *(char**)self;
    s32 extra = *(s32*)(obj + 0xE4);
    *(s32*)(self + 0x44) = *(s32*)(obj + 0xDC) + extra;
    fn_1_68BB8(manager);
}
