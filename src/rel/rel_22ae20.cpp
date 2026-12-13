// REL unit .text 0x22AE20..0x22B058: doubly-linked list at
// lbl_1_bss_604D4 (next +0x54, prev +0x50): find by name check
// (fn_8003D81C), insert at head, unlink; fn_1_22AF2C forwards to
// slot +0xDC on the +0x28 object then per-item slot +0xBC over the
// +0x50 list.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern void* lbl_1_bss_604D4;
extern s32 lbl_8023B010;

extern "C" {
s32 fn_8003D81C(int a, int b);
u8 fn_8005A5AC(void* obj, int tag);
s32 fn_800CE068();
}

struct LNode {
    u8 pad0[0x50];
    void* prev;     // +0x50
    void* next;     // +0x54
};

extern "C" void* fn_1_22AE20(s32 arg0) {
    LNode* node = (LNode*)lbl_1_bss_604D4;
    for (;;) {
        if (node == 0) {
            return 0;
        }
        if (*(u32*)((char*)node + 8) != 0 && fn_8003D81C(*(s32*)((char*)node + 8), arg0) == 0) {
            return node;
        }
        node = (LNode*)node->next;
    }
}

extern "C" void fn_1_22AE90(LNode* arg0) {
    if (lbl_1_bss_604D4 == 0) {
        lbl_1_bss_604D4 = arg0;
        arg0->next = 0;
        arg0->prev = 0;
        return;
    }
    LNode* head = (LNode*)lbl_1_bss_604D4;
    arg0->next = head->next;
    if (arg0->next != 0) {
        ((LNode*)arg0->next)->prev = arg0;
    }
    head->next = arg0;
    arg0->prev = head;
}

extern "C" void fn_1_22AEE8(LNode* arg0) {
    if (lbl_1_bss_604D4 == arg0) {
        lbl_1_bss_604D4 = arg0->next;
    }
    if (arg0->next != 0) {
        ((LNode*)arg0->next)->prev = arg0->prev;
    }
    if (arg0->prev != 0) {
        ((LNode*)arg0->prev)->next = arg0->next;
    }
}

extern "C" s32 fn_1_22AF2C(void* arg0_, u32 arg3) {
    char* arg0 = (char*)arg0_;
    void* obj28 = *(void**)(arg0 + 0x28);
    s32 saved = fn_800CE068();
    s32 flags = ((s32 (**)(void*))*(void**)obj28)[0x58 / 4](obj28);
    flags = (flags & ~0xFFF0u) | 0x10000;
    void* validated = 0;
    if (arg3 != 0 && fn_8005A5AC((void*)arg3, lbl_8023B010) != 0) {
        validated = (void*)arg3;
    }
    ((void (**)(void*, s32*, void*, void*, void*))*(void**)obj28)[0xDC / 4](obj28, &flags, *(void**)((char*)obj28 + 0xC), *(void**)((char*)obj28 + 0x14), validated);
    s32 i = 0;
    s32 off = 0;
    for (;;) {
        char* list = *(char**)(arg0 + 0x50);
        if (i >= *(s32*)(list + 8)) {
            break;
        }
        float* srcFloats = (float*)*(void**)(*(char**)(arg0 + 0x54) + 0x10);
        float f1 = srcFloats[off / 4];
        float* dstFloats = (float*)*(void**)(list + 0x10);
        float spC = dstFloats[off / 4];
        float sp10 = f1;
        void* obj28b = *(void**)(arg0 + 0x28);
        ((void (**)(void*, int, s32, float*, float*, float))*(void**)obj28b)[0xBC / 4](obj28b, 0, i, &spC, srcFloats, f1);
        i++;
        off += 4;
    }
    return saved;
}
