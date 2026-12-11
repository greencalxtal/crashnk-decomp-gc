// REL unit .text 0x21728..0x21934 (hot census, "Input and controls"):
// controller slot queries over the per-port tables at +0x154/+0x158.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same table walks, switch
// counts and vtable/data stores; register colouring differs. fn_1_21728
// returns the two counters in r3/r4 (packed into u64 here); fn_1_218E0 stores
// both base and derived class tables in that order.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" {
s32 fn_1_215AC(void* self, s32 id);
void fn_1_215BC(void* p, s32 v);
void* fn_1_20C84(void* p);
s32 fn_1_20EB0(void* p);
s32 fn_1_22CF4(void* obj, s32 a, s32 b);
}

extern u8 lbl_1_data_26F8[];
extern u8 lbl_1_data_2738[];
extern void* lbl_1_bss_7178;
extern f32 lbl_1_rodata_14054;

struct InputSlots {
    u8 pad[0x154];
    u8* floats;        // 0x154
    u8* ids;           // 0x158
};

extern "C" u64 fn_1_21728(InputSlots* self, s32 slot) {
    s32 n = A<s32>(self->ids, slot * 0x14);
    s32 count0 = 0, count1 = 0;
    for (s32 i = 0; i < n; i++) {
        s32 id = A<s32>(self->ids, slot * 0x14 + 4 + i * 4);
        switch (fn_1_215AC(self, id)) {
        case 0: count0++; break;
        case 1: count1++; break;
        }
    }
    return ((u64)(u32)count1 << 32) | (u32)count0;
}

extern "C" s32 fn_1_21870(InputSlots* self, s32 slot);

extern "C" void fn_1_217DC(InputSlots* self, s32 slot, s32* out2, s32* out3, s32* out4) {
    s32 a = fn_1_21870(self, slot);
    s32 b = fn_1_20EB0(self);
    if (out2 != 0) *out2 = a;
    if (out3 != 0) *out3 = b;
    if (out4 != 0) {
        *out4 = fn_1_22CF4(fn_1_20C84(lbl_1_bss_7178), a, b);
    }
}

extern "C" s32 fn_1_21870(InputSlots* self, s32 slot) {
    s32 n = A<s32>(self->ids, slot * 0x14);
    if (n == 0) return -1;
    s32 best = -1;
    f32 best_f = lbl_1_rodata_14054;
    for (s32 i = 0; i < n; i++) {
        s32 id = A<s32>(self->ids, slot * 0x14 + 4 + i * 4);
        f32 f = A<f32>(self->floats, id * 0x14 + 0x10);
        if (f > best_f) {
            best_f = f;
            best = id;
        }
    }
    return best;
}

extern "C" void* fn_1_218E0(void* self) {
    A<void*>(self, 0) = lbl_1_data_2738;
    A<u8>(self, 4) = 1;
    A<void*>(self, 0) = lbl_1_data_26F8;
    fn_1_215BC(B(self, 0x14), 1);
    return self;
}
