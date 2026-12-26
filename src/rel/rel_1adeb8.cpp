// REL unit .text 0x1ADEB8.. (array destructor helpers and object-array
// constructors, from tu_1adeb8).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

struct VObj {
    virtual void destroy(int flags);
};

extern "C" {
int memcmp(const void*, const void*, unsigned long);
void fn_1_1B8E20(void* ptr);
void fn_8014339C(s32, s32);
s32 fn_801433C0(s32);
void* fn_1_1AED28(void* obj, s16 flags);

bool fn_1_1ADEB8(s32 arg0, s32 arg1, s32 arg2) {
    (void)arg0;
    return memcmp((void*)arg1, (void*)arg2, 0x14) == 0;
}

bool fn_1_1ADEF0(s32 arg0, s32 arg1, s32 arg2) {
    (void)arg0;
    return memcmp((void*)arg1, (void*)arg2, 8) == 0;
}

void fn_1_1ADF28(s32 arg0) {
    for (s32 i = fn_801433C0(arg0) - 1; i >= 0; i--) {
        fn_8014339C(arg0, i);
    }
}

void fn_1_1ADF7C(void** arg0, s32 arg1) {
    if (*arg0 != 0) {
        for (s32 i = arg1 - 1; i >= 0; i--) {
            VObj* obj = ((VObj**)*arg0)[i];
            obj->destroy(-1);
        }
        fn_1_1B8E20(*arg0);
        *arg0 = 0;
    }
}

void fn_1_1AE000(void** arg0, s32 arg1) {
    if (*arg0 != 0) {
        for (s32 i = arg1 - 1; i >= 0; i--) {
            VObj* obj = ((VObj**)*arg0)[i];
            obj->destroy(-1);
        }
        fn_1_1B8E20(*arg0);
        *arg0 = 0;
    }
}

void fn_1_1AE084(void** arg0, s32 arg1) {
    if (*arg0 != 0) {
        for (s32 i = arg1 - 1; i >= 0; i--) {
            VObj* obj = ((VObj**)*arg0)[i];
            obj->destroy(-1);
        }
        fn_1_1B8E20(*arg0);
        *arg0 = 0;
    }
}

void fn_1_1AE108(void** arg0, s32 arg1) {
    if (*arg0 != 0) {
        for (s32 i = arg1 - 1; i >= 0; i--) {
            VObj* obj = ((VObj**)*arg0)[i];
            obj->destroy(-1);
        }
        fn_1_1B8E20(*arg0);
        *arg0 = 0;
    }
}

void fn_1_1AE18C(void** arg0, s32 arg1) {
    if (*arg0 != 0) {
        for (s32 i = arg1 - 1; i >= 0; i--) {
            fn_1_1AED28(((void**)*arg0)[i], -1);
        }
        fn_1_1B8E20(*arg0);
        *arg0 = 0;
    }
}

}
