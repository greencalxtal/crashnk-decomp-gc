// REL unit .text 0x264928..0x264F48 region: three
// refcounted slot families over the tree at arg0+0x1C
// (fn_1_26675C lookup, fn_1_26668C insert, fn_1_266DB0
// erase when all counters at +0x24..+0x34 are zero).
// Slots at node+0x14 (counter +0x28, alloc 4/0x15 via
// fn_1_283378, counter arg0+0x4C, hit count +0x48),
// node+0x18 (counter +0x2C, alloc 8/0x15 via
// fn_1_2671AC, arg0+0x54/+0x50) and node+0x1C (counter
// +0x30, slot+0x8 destroy). Plus the two deleting
// wrappers fn_1_264BC8/fn_1_264EA8.

typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

typedef void (*SlotOneFn)(void* self, int one);

struct InsertCtx928 {
    void* p;
    unsigned char b[4];
};

extern "C" {
u32 fn_1_264928(void* arg0, void* arg1);
void fn_1_2649A0(void* arg0, void* arg1);
void fn_1_264A80(void* arg0, void* arg1);
void fn_1_264BC8(void* self);
u32 fn_1_264BF0(void* arg0, void* arg1);
void fn_1_264C68(void* arg0, void* arg1);
void fn_1_264D48(void* arg0, void* arg1);
void fn_1_264EA8(void* self);
u32 fn_1_264ED0(void* arg0, void* arg1);
void fn_1_264F48(void* arg0, void* arg1);
void fn_1_26675C(void** out, void* container, void** saved);
void* fn_1_26668C(void* container, void** saved);
void fn_1_266DB0(void* container, void** slot);
void fn_1_283538(void* obj, s32 one);
void* fn_1_283378(void* made, void* arg1);
void* fn_1_2671AC(void* made, void* a, void* b, void* c);
void* fn_1_236D64(int size, int align);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(void* self, void* a, s32 one, void* ctx);
void fn_1_266550(void* self, s16 arg1);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" u32 fn_1_264928(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot == (void*)(arg0 + 0x20)) {
        return 0;
    }
    if (*(u32*)((char*)slot + 0x14) == 0) {
        return 0;
    }
    *(s32*)((char*)slot + 0x28) = *(s32*)((char*)slot + 0x28) + 1;
    return *(u32*)((char*)slot + 0x14);
}

extern "C" void fn_1_2649A0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    void* node = slot;
    if (slot != (void*)(arg0 + 0x20)) {
        u32 count = *(u32*)((char*)slot + 0x28);
        if (count != 0) {
            *(u32*)((char*)slot + 0x28) = count - 1;
        }
        if (*(u32*)((char*)node + 0x28) == 0) {
            fn_1_283538(*(void**)((char*)node + 0x14), 1);
            *(void**)((char*)node + 0x14) = 0;
        }
        if (*(u32*)((char*)node + 0x24) == 0 &&
            *(u32*)((char*)node + 0x28) == 0 &&
            *(u32*)((char*)node + 0x2C) == 0 &&
            *(u32*)((char*)node + 0x30) == 0 &&
            *(u32*)((char*)node + 0x34) == 0) {
            void* spC = node;
            fn_1_266DB0(arg0 + 0x1C, &spC);
        }
    }
}

extern "C" void fn_1_264A80(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot != (void*)(arg0 + 0x20)) {
        if (*(u32*)((char*)slot + 0x14) == 0) {
            s32 ctr = *(s32*)(arg0 + 0x4C);
            *(s32*)(arg0 + 0x4C) = ctr + 1;
            char* made = (char*)fn_1_236D64(4, 0x15);
            if (made != 0) {
                fn_1_283378(made, saved);
            }
            *(void**)((char*)slot + 0x14) = made;
            return;
        }
        *(s32*)(arg0 + 0x48) = *(s32*)(arg0 + 0x48) + 1;
        return;
    }
    s32 ctr2 = *(s32*)(arg0 + 0x4C);
    *(s32*)(arg0 + 0x4C) = ctr2 + 1;
    char* made2 = (char*)fn_1_236D64(4, 0x15);
    void* var2 = made2;
    if (var2 != 0) {
        fn_1_283378(made2, saved);
    }
    *(void**)((char*)fn_1_26668C(arg0 + 0x1C, &saved) + 8) = var2;
    void* var31 = arg0_;
    if (arg0 != 0) {
        var31 = arg0 + 8;
    }
    if (fn_1_2A6C20(saved, var31) == 0) {
        InsertCtx928 ctx;
        ctx.p = var31;
        ctx.b[1] = 0;
        ctx.b[3] = 0;
        fn_1_231E50((char*)saved + 8,
                    *(char**)((char*)saved + 0x10) +
                        *(s32*)((char*)saved + 0xC) * 8,
                    1, &ctx);
    }
}

extern "C" void fn_1_264BC8(void* self) {
    fn_1_236F64(self, (void*)4, 0x15);
}

extern "C" u32 fn_1_264BF0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot == (void*)(arg0 + 0x20)) {
        return 0;
    }
    if (*(u32*)((char*)slot + 0x18) == 0) {
        return 0;
    }
    *(s32*)((char*)slot + 0x2C) = *(s32*)((char*)slot + 0x2C) + 1;
    return *(u32*)((char*)slot + 0x18);
}

extern "C" void fn_1_264C68(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    void* node = slot;
    if (slot != (void*)(arg0 + 0x20)) {
        u32 count = *(u32*)((char*)slot + 0x2C);
        if (count != 0) {
            *(u32*)((char*)slot + 0x2C) = count - 1;
        }
        if (*(u32*)((char*)node + 0x2C) == 0) {
            fn_1_266550(*(void**)((char*)node + 0x18), 1);
            *(void**)((char*)node + 0x18) = 0;
        }
        if (*(u32*)((char*)node + 0x24) == 0 &&
            *(u32*)((char*)node + 0x28) == 0 &&
            *(u32*)((char*)node + 0x2C) == 0 &&
            *(u32*)((char*)node + 0x30) == 0 &&
            *(u32*)((char*)node + 0x34) == 0) {
            void* spC = node;
            fn_1_266DB0(arg0 + 0x1C, &spC);
        }
    }
}

extern "C" void fn_1_264D48(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot != (void*)(arg0 + 0x20)) {
        if (*(u32*)((char*)slot + 0x18) == 0) {
            s32 ctr = *(s32*)(arg0 + 0x54);
            *(s32*)(arg0 + 0x54) = ctr + 1;
            char* made = (char*)fn_1_236D64(8, 0x15);
            if (made != 0) {
                fn_1_2671AC(made, *(void**)((char*)saved + 0x18),
                            *(void**)((char*)saved + 0x24),
                            *(void**)((char*)saved + 0x20));
            }
            *(void**)((char*)slot + 0x18) = made;
            return;
        }
        *(s32*)(arg0 + 0x50) = *(s32*)(arg0 + 0x50) + 1;
        return;
    }
    s32 ctr2 = *(s32*)(arg0 + 0x54);
    *(s32*)(arg0 + 0x54) = ctr2 + 1;
    char* made2 = (char*)fn_1_236D64(8, 0x15);
    void* var2 = made2;
    if (var2 != 0) {
        fn_1_2671AC(made2, *(void**)((char*)saved + 0x18),
                    *(void**)((char*)saved + 0x24),
                    *(void**)((char*)saved + 0x20));
    }
    *(void**)((char*)fn_1_26668C(arg0 + 0x1C, &saved) + 0xC) = var2;
    void* var31 = arg0_;
    if (arg0 != 0) {
        var31 = arg0 + 8;
    }
    if (fn_1_2A6C20(saved, var31) == 0) {
        InsertCtx928 ctx;
        ctx.p = var31;
        ctx.b[1] = 0;
        ctx.b[3] = 0;
        fn_1_231E50((char*)saved + 8,
                    *(char**)((char*)saved + 0x10) +
                        *(s32*)((char*)saved + 0xC) * 8,
                    1, &ctx);
    }
}

extern "C" void fn_1_264EA8(void* self) {
    fn_1_236F64(self, (void*)8, 0x15);
}

extern "C" u32 fn_1_264ED0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot == (void*)(arg0 + 0x20)) {
        return 0;
    }
    if (*(u32*)((char*)slot + 0x1C) == 0) {
        return 0;
    }
    *(s32*)((char*)slot + 0x30) = *(s32*)((char*)slot + 0x30) + 1;
    return *(u32*)((char*)slot + 0x1C);
}

extern "C" void fn_1_264F48(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1;
    void* slot;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    void* node = slot;
    if (slot != (void*)(arg0 + 0x20)) {
        u32 count = *(u32*)((char*)slot + 0x30);
        if (count != 0) {
            *(u32*)((char*)slot + 0x30) = count - 1;
        }
        if (*(u32*)((char*)node + 0x30) == 0) {
            void* temp = *(void**)((char*)node + 0x1C);
            if (temp != 0) {
                ((SlotOneFn*)(*(char**)temp))[2](temp, 1);
            }
            *(void**)((char*)node + 0x1C) = 0;
        }
        if (*(u32*)((char*)node + 0x24) == 0 &&
            *(u32*)((char*)node + 0x28) == 0 &&
            *(u32*)((char*)node + 0x2C) == 0 &&
            *(u32*)((char*)node + 0x30) == 0 &&
            *(u32*)((char*)node + 0x34) == 0) {
            void* spC = node;
            fn_1_266DB0(arg0 + 0x1C, &spC);
        }
    }
}
