// main_rel unit .text 0x8A2EC-0x8A340
// Asks the virtual at +0x1c for a 0x14-byte object and hands it to fn_1_8A4B4
// when one comes back. Same shape as fn_1_89F7C.
typedef signed int s32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* fn_1_8A4B4(void* obj, void* owner);

typedef void* (*FnGet)(void*, s32);

extern "C" void* fn_1_8A2EC(void* self) {
    void* p = VCALL(FnGet, self, 0x1c)(self, 0x14);
    if (p == 0) {
        return 0;
    }
    return fn_1_8A4B4(p, self);
}
