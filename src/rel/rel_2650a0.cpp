// REL unit .text 0x2650A0..0x265240: container insert.
// Looks up arg1 (saved at sp+8) through
// fn_1_26675C(&slot, arg0+0x1C, &saved). When slot is not
// the end marker (arg0+0x20): fills an empty element's
// +0x1C with a new 0x60 object (fn_1_284C00 primed from
// arg1 fields +0x18/+0x24/+0x20, counter at +0x5C) or
// bumps +0x58, then returns. At the end marker: creates
// the 0x60 object, appends it through fn_1_26668C
// (result+0x10), and when fn_1_2A6C20(arg1,var30)==0
// registers var30 (arg0+8 when arg0 non-null) through
// fn_1_231E50(arg1+8, *(arg1+0x10)+*(arg1+0xC)*8, 1,
// &stackStruct) with bytes 1/3 of the struct word zeroed.

typedef signed int s32;

extern char lbl_1_data_3616C[];
extern char lbl_1_data_3CF0[];

struct InsertCtx {
    void* p;
    unsigned char b[4];
};

extern "C" {
void fn_1_2650A0(void* arg0, void* arg1);
void fn_1_26675C(void** out, void* container, void** saved);
void* fn_1_26668C(void* container, void** saved);
void* fn_1_236D64(int size, int align);
void fn_1_284C00(void* made, void* a, void* b, void* c);
s32 fn_1_2A6C20(void* a, void* b);
void fn_1_231E50(void* self, void* a, s32 one, void* ctx);
}

extern "C" void fn_1_2650A0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot != (void*)(arg0 + 0x20)) {
        if (*(void**)((char*)slot + 0x1C) == 0) {
            s32 ctr = *(s32*)(arg0 + 0x5C);
            *(s32*)(arg0 + 0x5C) = ctr + 1;
            char* made = (char*)fn_1_236D64(0x60, 0x13);
            *(s32*)(made + 4) = 0x60;
            if (made != 0) {
                *(void**)(made + 0) = lbl_1_data_3CF0;
                *(void**)(made + 0) = lbl_1_data_3616C;
                fn_1_284C00(made, *(void**)((char*)saved + 0x18),
                            *(void**)((char*)saved + 0x24),
                            *(void**)((char*)saved + 0x20));
            }
            *(void**)((char*)slot + 0x1C) = made;
            return;
        }
        *(s32*)(arg0 + 0x58) = *(s32*)(arg0 + 0x58) + 1;
        return;
    }
    s32 ctr2 = *(s32*)(arg0 + 0x5C);
    *(s32*)(arg0 + 0x5C) = ctr2 + 1;
    char* made2 = (char*)fn_1_236D64(0x60, 0x13);
    *(s32*)(made2 + 4) = 0x60;
    void* var2 = made2;
    if (var2 != 0) {
        *(void**)(made2 + 0) = lbl_1_data_3CF0;
        *(void**)(made2 + 0) = lbl_1_data_3616C;
        fn_1_284C00(made2, *(void**)((char*)saved + 0x18),
                    *(void**)((char*)saved + 0x24),
                    *(void**)((char*)saved + 0x20));
    }
    *(void**)((char*)fn_1_26668C(arg0 + 0x1C, &saved) + 0x10) = var2;
    void* var30 = arg0_;
    if (arg0 != 0) {
        var30 = arg0 + 8;
    }
    if (fn_1_2A6C20(saved, var30) == 0) {
        InsertCtx ctx;
        ctx.p = var30;
        ctx.b[1] = 0;
        ctx.b[3] = 0;
        fn_1_231E50((char*)saved + 8,
                    *(char**)((char*)saved + 0x10) +
                        *(s32*)((char*)saved + 0xC) * 8,
                    1, &ctx);
    }
}
