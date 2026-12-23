// REL unit .text 0x1903A8..0x1907EC: fn_1_1903A8 (registers four pooled text entries on
// a list object of the owner) and fn_1_190730 (create / destroy of a 0x20-byte object
// whose +8 holds a 6-element array of 4-byte items, ctor fn_1_190860, dtor fn_1_1907EC).
// Equivalent: the retail null-object path reads the globals offset from address 0+off
// before the null test; the C returns 0 instead.
#include "rel/twins.h"

struct RelGlob {
    u8 pad0[0x34];
    void* p34;
    u8 pad38[0x390 - 0x38];
    u32 off390;
};

struct RefHdr {
    u32 f0;
    u32 refs;  // 0x04
};

struct TextList {
    u32 f0;
    u32 refs;  // 0x04
    u32 mode;  // 0x08
};

struct TextHdr {
    void* chunk;  // -0x8
    u32 count;    // -0x4
};

extern "C" {
extern RelGlob* lbl_802329D0;
extern void* lbl_802333A8;
extern char lbl_1_data_20160[];
extern char lbl_1_data_23048[];

void* fn_8004E1C0();
void* fn_80071A74(void* value);
void* fn_800ADCB4(void* value);
void* fn_800AEF70(void* value);
void* fn_80046988(s32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, char* text);
void fn_80054CEC(void* obj, void** name);
void fn_80054E54(void* obj);
void fn_8005B9F8(void* owner, void* list);
void fn_8006BD54(void* block, void* chunk);
void fn_800590E4(void* p);
void fn_1_190860();
void fn_1_1907EC();
void fn_80007024(void* array, void* ctor, void* dtor, u32 size, u32 count);
void fn_80006FAC(void* array, void* dtor, u32 size, u32 count);
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
}

static void refRelease(void* p) {
    if (p) {
        RefHdr* h = (RefHdr*)p;
        h->refs = h->refs - 1;
        if ((h->refs & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

static void setText(void* owner, void* list, char* text, u32 mode) {
    void* tmp = 0;
    if (text) {
        if (lbl_802333A8 == 0) {
            void* v = fn_80046988(0x10);
            lbl_802333A8 = v ? fn_8004679C(v) : 0;
        }
        tmp = fn_800468DC(lbl_802333A8, text);
    }
    fn_80054CEC(list, &tmp);
    if (tmp) {
        TextHdr* h = (TextHdr*)((char*)tmp - 8);
        h->count = h->count - 1;
        if (h->count == 0)
            fn_8006BD54(h->chunk, h);
    }
    ((TextList*)list)->mode = mode;
    fn_80054E54(list);
    fn_8005B9F8(owner, list);
    refRelease(list);
}

extern "C" void fn_1_1903A8(void* owner) {
    char* base = lbl_1_data_20160;
    setText(owner, fn_80071A74(fn_8004E1C0()), base + 0xA20, 0);
    setText(owner, fn_800ADCB4(fn_8004E1C0()), base + 0x21C, 4);
    setText(owner, fn_800AEF70(fn_8004E1C0()), base + 0x230, 0x10);
    setText(owner, fn_800ADCB4(fn_8004E1C0()), base + 0x228, 0x20);
}

extern "C" void* fn_1_190730() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_1_data_23048;
        fn_80007024(obj + 8, (void*)fn_1_190860, (void*)fn_1_1907EC, 4, 6);
    }
    void* result = obj ? *(void**)(obj + lbl_802329D0->off390) : 0;
    if (obj) {
        *(void**)obj = lbl_1_data_23048;
        fn_80006FAC(obj + 8, (void*)fn_1_1907EC, 4, 6);
        __dl__8igObjectFPv(obj);
    }
    return result;
}
