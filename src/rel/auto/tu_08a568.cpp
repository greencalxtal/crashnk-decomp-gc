// main_rel unit .text 0x8A568-0x8A5BC
// Same as fn_1_8A2EC with the 0x100-byte object handed to fn_1_8AB2C.
typedef signed int s32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* fn_1_8AB2C(void* obj, void* owner);

typedef void* (*FnGet)(void*, s32);

extern "C" void* fn_1_8A568(void* self) {
    void* p = VCALL(FnGet, self, 0x1c)(self, 0x100);
    if (p == 0) {
        return 0;
    }
    return fn_1_8AB2C(p, self);
}
