// REL unit .text 0x2665BC..0x26675C: fn_1_2665BC destroys
// *arg0 through fn_1_266ED0(arg0,*arg0) when non-null
// and stores fn_1_266F5C(arg0,arg1,arg2,0) at *arg0.
// fn_1_266624 looks up arg1 through fn_1_2667C0(&slot,
// arg0,arg1): returns 0 when slot is arg0+4, else calls
// fn_1_267A20(arg0,&slotCopy) and returns 1.
// fn_1_26668C is the tree find-or-insert returning
// node+0xC (insert via fn_1_267888(prev,flags,&ctx{key,
// zeroes}) when not found).

typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_1_2665BC(u32* arg0, s32 arg1, s32 arg2);
s32 fn_1_266624(void* arg0, void* arg1);
void* fn_1_26668C(void* arg0, u32* arg1);
void fn_1_266ED0(void* owner, void* node);
u32 fn_1_266F5C(u32* arg0, s32 arg1, s32 arg2, s32 zero);
void fn_1_2667C0(void** out, void* arg0, void* arg1);
void fn_1_267A20(void* arg0, void** slot);
void* fn_1_267888(void* prev, s32 flag5, s32 flag6, void* ctx);
}

struct InsertCtx68C {
    u32 key;
    s32 w[10];
};

extern "C" void fn_1_2665BC(u32* arg0, s32 arg1, s32 arg2) {
    if (*arg0 != 0) {
        fn_1_266ED0(arg0, *(void**)arg0);
    }
    *arg0 = fn_1_266F5C(arg0, arg1, arg2, 0);
}

extern "C" s32 fn_1_266624(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* slot;
    fn_1_2667C0(&slot, arg0_, arg1);
    void* copy = slot;
    if (slot == (void*)(arg0 + 4)) {
        return 0;
    }
    fn_1_267A20(arg0_, &copy);
    return 1;
}

extern "C" void* fn_1_26668C(void* arg0_, u32* arg1) {
    char* arg0 = (char*)arg0_;
    char* prev = arg0 + 4;
    char* found = 0;
    s32 flag5 = 1;
    s32 flag6 = 1;
    char* node = *(char**)(arg0 + 4);
    while (node != 0) {
        prev = node;
        if (*arg1 < *(u32*)(node + 0xC)) {
            node = *(char**)(node + 0);
            flag5 = 1;
        } else {
            found = node;
            node = *(char**)(node + 4);
            flag5 = 0;
            flag6 = 0;
        }
    }
    if (found == 0 || *(u32*)(found + 0xC) < *arg1) {
        InsertCtx68C ctx;
        ctx.key = *arg1;
        for (int i = 0; i < 10; i++) {
            ctx.w[i] = 0;
        }
        return (char*)fn_1_267888(prev, flag5, flag6, &ctx) + 0xC;
    }
    return found + 0xC;
}
