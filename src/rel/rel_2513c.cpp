// REL unit .text 0x2513C..0x2559C: the four-slot selection widget.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// fn_1_2513C constructs the four 0xA0-byte slots and hands the object to its
// owner. fn_1_251A4 refreshes every slot from the input manager and the
// current game state. fn_1_25334 resets the slots when the interface state
// changes. fn_1_25444 accumulates a value into a slot, and fn_1_25500 decides
// whether the interface is in its active state. Names are local
// placeholders: only offsets, constants, vtable slots and call targets are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

struct VSlot {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28(int v);     // vtable +0x28
};

struct VOwner {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* p);   // vtable +0x2C
};

extern "C" void fn_80006FAC(void* ptr, void (*ctor)(void*), u32 size, u32 count);
extern "C" void fn_1_2464C();
extern "C" void fn_1_246CC(void* p, void* obj, void* val);
extern "C" void* fn_1_4ED10(void* mgr, int i);
extern "C" void* fn_1_4EDD8(void* mgr, int i);
extern "C" void* fn_1_208DC(void* input, int i);
extern "C" void* fn_1_20900(void* input, int i);
extern "C" u8 fn_1_25500();
extern "C" void fn_1_25334(char* self);

extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_7178;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_84C0;
extern "C" u8 lbl_1_bss_7FFD;
extern "C" char lbl_1_bss_8000[];

extern "C" void fn_1_2513C(void* self, VOwner* owner) {
    if (self != 0) {
        fn_80006FAC((char*)self + 4, (void (*)(void*))fn_1_2464C, 0xA0, 4);
    }
    owner->v2C(self);
}

extern "C" void fn_1_251A4(char* self) {
    fn_1_25334(self);
    if (self[0] == 0) {
        return;
    }
    void* mgr = lbl_1_bss_12C5C;
    void* input = lbl_1_bss_7178;
    int idx = 0;
    int off = 0;
    while (idx < 4) {
        void* obj = 0;
        void* val = 0;
        void* extra = 0;
        if (mgr != 0) {
            void* e = fn_1_4ED10(mgr, idx);
            if (e != 0 && (*(u32*)((char*)e + 0x10) & 4) != 0) {
                obj = e;
                val = *(void**)((char*)obj + 8);
                extra = fn_1_4EDD8(mgr, idx);
            }
        }
        void* sel;
        if (*(int*)((char*)lbl_1_bss_28B0 + 0x60) == 3) {
            sel = fn_1_208DC(input, idx);
        } else {
            sel = fn_1_20900(input, idx);
        }
        if (mgr == 0 || *(u8*)((char*)val + 0x20) == 0) {
            fn_1_246CC(self + off + 4, obj, extra);
        } else {
            ((VSlot*)sel)->v28(1);
            char* e = self + off;
            for (int k = 0; k < 8; k++) {
                *(u8*)(e + 0x20 + k * 0x10) = 0;
            }
            *(u8*)(e + 4) = 0;
            *(u8*)(e + 5) = 0;
            *(u32*)(e + 8) = 0;
            *(u32*)(e + 0xC) = 0;
            *(u32*)(e + 0x10) = 0;
            *(f32*)(e + 0x14) = 0.0f;
            *(f32*)(e + 0x18) = 9999.0f;
            *(u32*)(e + 0x1C) = 0xC;
            *(f32*)(e + 0xA0) = 0.0f;
        }
        idx++;
        off += 0xA0;
    }
}

extern "C" void fn_1_25334(char* self) {
    if (fn_1_25500() != 0) {
        self[0] = 1;
        return;
    }
    if (self[0] != 0) {
        void* input = lbl_1_bss_7178;
        for (int i = 0; i < 4; i++) {
            ((VSlot*)fn_1_208DC(input, i))->v28(1);
        }
        char* e = self + 4;
        for (int i = 0; i < 4; i++) {
            for (int k = 0; k < 8; k++) {
                *(u8*)(e + 0x1C + k * 0x10) = 0;
            }
            *(u8*)(e + 0) = 0;
            *(u8*)(e + 1) = 0;
            *(u32*)(e + 4) = 0;
            *(u32*)(e + 8) = 0;
            *(u32*)(e + 0xC) = 0;
            *(f32*)(e + 0x10) = 0.0f;
            *(f32*)(e + 0x14) = 9999.0f;
            *(u32*)(e + 0x18) = 0xC;
            *(f32*)(e + 0x9C) = 0.0f;
            e += 0xA0;
        }
    }
    self[0] = 0;
}

extern "C" void fn_1_25444(char* self, int index, u8 enable) {
    if (enable == 0) {
        return;
    }
    if (index < 0) {
        return;
    }
    if (index >= 4) {
        return;
    }
    if (lbl_1_bss_7FFD == 0) {
        return;
    }
    int n = *(int*)(lbl_1_bss_8000 + 0x124);
    f32 sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += *(f32*)(lbl_1_bss_8000 + i * 0xC + 0x94);
    }
    char* e = self + index * 0xA0;
    *(u8*)(e + 0x31) = 1;
    if (*(u8*)(e + 0x30) == 0) {
        *(u8*)(e + 0x30) = 1;
        *(f32*)(e + 0x3C) = sum;
        *(u32*)(e + 0x34) = 0;
        *(f32*)(e + 0x38) = 0.0f;
        return;
    }
    f32 cur = *(f32*)(e + 0x3C);
    *(f32*)(e + 0x3C) = cur > sum ? cur : sum;
}

extern "C" u8 fn_1_25500() {
    char* g = (char*)lbl_1_bss_28B0;
    u8 a = 0;
    if (*(int*)(g + 0x60) == 7 && *(int*)(g + 0x24C) == 6) {
        a = 1;
    }
    u8 b = 0;
    if (*(u8*)(g + 0x8C) == 0 && *(int*)(g + 0x180) != 5) {
        b = 1;
    }
    char* clk = (char*)lbl_1_bss_84C0;
    int ticks = *(int*)(*(char**)(clk + 4) + 8);
    u8 c = *(int*)(g + 0x60) == 3;
    if (a != 0 && b != 0 && ticks != 0) {
        return 1;
    }
    return c;
}
