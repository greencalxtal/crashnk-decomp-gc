// REL unit .text 0x235F58..0x2360B4: fn_1_235F58 queries slot
// 0x1C (with 8) and initialises a nonzero result through
// fn_1_2360BC(result, arg0); fn_1_235FAC resets through
// fn_1_2360DC(arg0, -1) then slot 0x2C; fn_1_235FF4 forwards
// large sizes to fn_8004B15C else slot 0x20; fn_1_236040 tries
// slot 0x58 then slot 0x2C, else fn_8004B2E0.

typedef unsigned int u32;
typedef unsigned short u16;
typedef signed long s32;

extern "C" {
s32 fn_1_235F58(void* arg0);
void fn_1_235FAC(void* arg0);
void* fn_1_235FF4(void* arg0, u32 arg1, u16 arg2);
void fn_1_236040(void* arg0, s32 arg1);
void* fn_1_2360BC(void* arg0, void* arg1);
void fn_1_2360DC(void* arg0, int minus1);
void* fn_8004B15C(u32 size, u32 align);
void fn_8004B2E0(s32 arg);
}

struct VtObj {
    void** vt;
};

extern "C" s32 fn_1_235F58(void* arg0_) {
    s32 result = ((s32 (**)(void*, int))((VtObj*)arg0_)->vt)[0x1C / 4](arg0_, 8);
    if (result != 0) {
        result = (s32)fn_1_2360BC((void*)result, arg0_);
    }
    return result;
}

extern "C" void fn_1_235FAC(void* arg0_) {
    fn_1_2360DC(arg0_, -1);
    void* obj4 = *(void**)((char*)arg0_ + 4);
    ((void (**)(void*, void*))((VtObj*)obj4)->vt)[0x2C / 4](obj4, arg0_);
}

extern "C" void* fn_1_235FF4(void* arg0_, u32 arg1, u16 arg2) {
    if (arg1 > 0x100000) {
        return fn_8004B15C(arg1, arg2);
    }
    void* obj4 = *(void**)((char*)arg0_ + 4);
    return ((void* (**)(void*, u32, u16))((VtObj*)obj4)->vt)[0x20 / 4](obj4, arg1, arg2);
}

extern "C" void fn_1_236040(void* arg0_, s32 arg1) {
    void* obj4 = *(void**)((char*)arg0_ + 4);
    u32 r = ((u32 (**)(void*, s32))((VtObj*)obj4)->vt)[0x58 / 4](obj4, arg1);
    if ((r & 0xFF) != 0) {
        void* obj4b = *(void**)((char*)arg0_ + 4);
        ((void (**)(void*, s32))((VtObj*)obj4b)->vt)[0x2C / 4](obj4b, arg1);
        return;
    }
    fn_8004B2E0(arg1);
}
