// REL unit .text 0x288DF0..0x288FB0 region:
// fn_1_288DF0 resizes the 8-byte list at arg0 (+4
// count, +8 data): grow via fn_1_289C4C with a zero
// pair {0, *(f32*)lbl_1_rodata_1AD48}, shrink via
// fn_1_289AFC(list,begin,end).
// fn_1_288E64 resizes the 0x10 list: grow via
// fn_1_28A12C with a fn_1_288F98-zeroed temp,
// releasing tmp+0xC when non-null, shrink via
// fn_1_28A018(list,begin,end).
// fn_1_288F14 deleting dtor: fn_1_236D24(*(arg0+0xC))
// when non-null, fn_1_236F64(arg0,0x10,0xF) for a
// positive s16 flag. fn_1_288F98 zeroes 16 bytes.

typedef short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern float lbl_1_rodata_1AD48;

extern "C" {
void fn_1_288DF0(void* arg0, u32 arg1);
void fn_1_288E64(void* arg0, u32 arg1);
void* fn_1_288F14(void* arg0, s16 arg1);
void fn_1_288F98(void* tmp);

void fn_1_289C4C(void* list, void* pos, u32 count, void* pair);
void fn_1_289AFC(void* list, void* begin, void* end);
void fn_1_28A12C(void* list, void* pos, u32 count, void* tmp);
void fn_1_28A018(void* list, void* begin, void* end);
void fn_1_236D24(void* ptr);
void fn_1_236F64(void* ptr, s32 size, s32 align);
}

extern "C" void fn_1_288DF0(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 4);
    if (arg1 > count) {
        struct Pair {
            s32 w;
            f32 f;
        };
        Pair pair;
        pair.w = 0;
        pair.f = lbl_1_rodata_1AD48;
        fn_1_289C4C(arg0_,
                    *(char**)(arg0 + 8) + count * 8,
                    arg1 - count, &pair);
        return;
    }
    if (arg1 < count) {
        char* data = *(char**)(arg0 + 8);
        fn_1_289AFC(arg0_, data + arg1 * 8, data + count * 8);
    }
}

extern "C" void fn_1_288E64(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 4);
    if (arg1 > count) {
        char tmp[0x10];
        fn_1_288F98(tmp);
        fn_1_28A12C(arg0_,
                    *(char**)(arg0 + 8) + count * 0x10,
                    arg1 - count, tmp);
        if (*(void**)(tmp + 0xC) != 0) {
            fn_1_236D24(*(void**)(tmp + 0xC));
        }
        return;
    }
    if (arg1 < count) {
        char* data = *(char**)(arg0 + 8);
        fn_1_28A018(arg0_, data + arg1 * 0x10,
                    data + count * 0x10);
    }
}

extern "C" void* fn_1_288F14(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        char* obj = (char*)arg0;
        if (*(void**)(obj + 0xC) != 0) {
            fn_1_236D24(*(void**)(obj + 0xC));
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, 0x10, 0xF);
        }
    }
    return arg0;
}

extern "C" void fn_1_288F98(void* tmp_) {
    char* tmp = (char*)tmp_;
    *(s32*)(tmp + 4) = 0;
    *(s32*)(tmp + 8) = 0;
    *(s32*)(tmp + 0xC) = 0;
    *(s32*)tmp = 0;
}
