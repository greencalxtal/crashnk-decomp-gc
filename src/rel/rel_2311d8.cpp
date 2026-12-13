// REL unit .text 0x2311D8..0x231290: fn_1_2311D8 scans the
// 0x10-stride record table at self+0x68 (count at self+0x6C) for a
// record whose +0 word equals key and returns its index or -1;
// fn_1_23121C releases obj's +0x20 child through vtable slot 8,
// clears the slot, then releases obj itself the same way. Its
// object arrives in the second argument register.

typedef unsigned int u32;
typedef signed long s32;

extern "C" s32 fn_1_2311D8(void* self_, u32 key) {
    char* self = (char*)self_;
    s32 count = *(s32*)(self + 0x6C);
    s32 i = 0;
    s32 off = 0;
    while (count > 0) {
        if (*(u32*)(*(char**)(self + 0x68) + off) == key) {
            return i;
        }
        i++;
        off += 0x10;
        count--;
    }
    return -1;
}

extern "C" void fn_1_23121C(void* ignored, void* obj_) {
    char* obj = (char*)obj_;
    (void)ignored;
    if (obj != 0) {
        void* child = *(void**)(obj + 0x20);
        if (child != 0) {
            ((void (**)(void*, int))*(void**)child)[8 / 4](child, 1);
            *(void**)(obj + 0x20) = 0;
        }
        ((void (**)(void*, int))*(void**)obj)[8 / 4](obj_, 1);
    }
}
