// REL unit .text 0x22AE20..0x22B058: four helpers on the intrusive list at
// lbl_604D4 (next at +0x54, prev at +0x50, name at +0x8).
//   fn_1_22AE20(name)  first node whose name matches (fn_8003D81C == 0), or 0
//   fn_1_22AE90(node)  push node after the head (or make it the head)
//   fn_1_22AEE8(node)  unlink node
//   fn_1_22AF2C        queries the entry, then fills the float pairs
#include "rel/twins.h"

extern "C" {
extern void* lbl_1_bss_604D4;
s32 fn_8003D81C(const char* a, const char* b);
s32 fn_800CE068(void* self, s32 a, s32 b, s32 c, float f1, float f2);
s32 fn_8005A5AC(void* p, void* meta);
extern void* lbl_8023B010;
}

#define FIELD(T, base, off) (*(T*)((char*)(base) + (off)))

typedef void* (*VtCall0)(void* self);
typedef void (*VtDC)(void* self, u32* x, void* a, void* b, u32 c);
typedef void (*VtBC)(void* self, u32 a, s32 b, float* c);

static void* vcall0(void* obj, u32 off) {
    return (*(VtCall0*)((char*)(*(void**)obj) + off))(obj);
}

extern "C" void* fn_1_22AE20(const char* name) {
    void* n = lbl_1_bss_604D4;
    while (n != 0) {
        const char* key = FIELD(const char*, n, 8);
        if (key != 0 && fn_8003D81C(key, name) == 0) {
            return n;
        }
        n = FIELD(void*, n, 0x54);
    }
    return 0;
}

extern "C" void fn_1_22AE90(void* node) {
    void* head = lbl_1_bss_604D4;
    if (head == 0) {
        lbl_1_bss_604D4 = node;
        FIELD(void*, node, 0x54) = 0;
        FIELD(void*, node, 0x50) = 0;
        return;
    }
    FIELD(void*, node, 0x54) = FIELD(void*, head, 0x54);
    void* nx = FIELD(void*, node, 0x54);
    if (nx != 0) {
        FIELD(void*, nx, 0x50) = node;
    }
    FIELD(void*, head, 0x54) = node;
    FIELD(void*, node, 0x50) = head;
}

extern "C" void fn_1_22AEE8(void* node) {
    if (lbl_1_bss_604D4 == node) {
        lbl_1_bss_604D4 = FIELD(void*, node, 0x54);
    }
    void* nx = FIELD(void*, node, 0x54);
    if (nx != 0) {
        FIELD(void*, nx, 0x50) = FIELD(void*, node, 0x50);
    }
    void* pv = FIELD(void*, node, 0x50);
    if (pv == 0) {
        return;
    }
    FIELD(void*, pv, 0x54) = FIELD(void*, node, 0x54);
}

extern "C" s32 fn_1_22AF2C(void* self, s32 a, s32 b, s32 d, float f1, float f2) {
    s32 r = fn_800CE068(self, a, b, d, f1, f2);
    void* A = FIELD(void*, self, 0x28);
    void* B = vcall0(A, 0x58);
    u32 w = *(u32*)B;
    u32 x = (w & 0xFFF0FFFF) | 0x00010000;
    u32 flag = 0;
    if (d != 0 && (fn_8005A5AC((void*)(u32)d, lbl_8023B010) & 0xFF) != 0) {
        flag = (u32)d;
    }
    void* A2 = FIELD(void*, self, 0x28);
    (*(VtDC*)((char*)(*(void**)A2) + 0xDC))(A2, &x, FIELD(void*, A2, 0xC), FIELD(void*, A2, 0x14), flag);

    for (s32 i = 0; i < FIELD(s32, FIELD(void*, self, 0x50), 8); ++i) {
        float tmp[2];
        tmp[0] = FIELD(float, FIELD(void*, FIELD(void*, self, 0x50), 0x10), 4 * i);
        tmp[1] = FIELD(float, FIELD(void*, FIELD(void*, self, 0x54), 0x10), 4 * i);
        void* B2 = FIELD(void*, self, 0x28);
        (*(VtBC*)((char*)(*(void**)B2) + 0xBC))(B2, 0, i, tmp);
    }
    return r;
}
