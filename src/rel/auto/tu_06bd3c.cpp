// REL unit .text 0x6BD3C..0x6BE90: bind an object and its resource to a pool
// slot and enter the requested state.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef int s32;
typedef unsigned char u8;

struct Vec3 {
    float x, y, z;
};

struct Times {
    s32 pad00[2];
    s32 time[2];  // +0x08
};

extern "C" {
extern const float lbl_1_rodata_14860;
void fn_800590E4(void* block);
void fn_1_18296C(void* res, void* obj);
u8 fn_1_1D8070(void* object, Vec3* v);
void* fn_1_21AFC0(void* object);
}

extern "C" void fn_1_6BD3C(char* self, char* obj, char* res, void* a6, s32 state) {
    if (res != 0) {
        ++*(s32*)(res + 4);
    }
    char* old = *(char**)(obj + 0x1C);
    if (old != 0) {
        --*(s32*)(old + 4);
        if ((*(unsigned*)(old + 4) & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    *(char**)(obj + 0x1C) = res;
    fn_1_18296C(res, obj);

    *(void**)(self + 4) = a6;
    *(char**)self = obj;
    Times* times = (Times*)self;
    for (s32 i = 0; i < 2; i++) {
        times->time[i] = 0;
    }
    *(u8*)(self + 0x1C) = 0;
    *(signed char*)(self + 0x1D) = -1;
    *(signed char*)(self + 0x1E) = -1;
    *(signed char*)(self + 0x1F) = -1;
    *(s32*)(self + 0x18) = 0;
    *(s32*)(self + 0x28) = state;
    *(u8*)(self + 0x30) = 0;

    switch (*(s32*)(self + 0x28)) {
    case 0:
        break;
    case 1: {
        Vec3 v;
        v.x = lbl_1_rodata_14860;
        v.y = lbl_1_rodata_14860;
        v.z = lbl_1_rodata_14860;
        if (!fn_1_1D8070(obj, &v)) {
            *(s32*)(self + 0x28) = 0;
        } else {
            *(u8*)(*(char**)self + 0x60) = 0;
            *(u8*)(*(char**)self + 0xE8) = 1;
        }
        break;
    }
    case 2:
        *(void**)(self + 0x2C) = fn_1_21AFC0(obj);
        break;
    }
}
