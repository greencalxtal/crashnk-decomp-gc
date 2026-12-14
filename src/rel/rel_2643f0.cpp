// REL unit .text 0x2643F0..0x264850: fn_1_2643F0 slot
// getter (fn_1_26675C lookup in +0x1C tree, miss or
// null +0x10 -> 0, else bump +0x24 counter and return
// +0x10); fn_1_264468 release (decrement +0x24, free
// +0x10 when zero, fn_1_266DB0 erase when all five
// counters +0x24..+0x34 are zero); fn_1_264544 miss
// constructor (alloc 0x1C object via fn_1_236D64 with
// stamp chain 3CF0/361C0/361A8, fn_1_2B50E8 setup,
// fn_1_280FB4/BC/88 params from arg0+0x2C into a
// fn_1_2B44C8 block, fn_1_26668C insert,
// fn_1_2B4228 store, slot-2 activation call,
// fn_1_2A6C20-gated fn_1_231E50 append).

typedef unsigned int u32;
typedef short s16;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_361A8[];
extern char lbl_1_data_361C0[];
extern char lbl_1_data_3CF0[];
extern void* lbl_1_rodata_1A5C0;
extern f32 lbl_1_rodata_1A5C4;
extern f32 lbl_1_rodata_1A5C8;
extern f32 lbl_1_rodata_1A5CC;
extern f32 lbl_1_rodata_1A5D0;

typedef void (*Slot2Fn)(void* self, int one);

extern "C" {
void* fn_1_2643F0(void* arg0, void* arg1);
void fn_1_264468(void* arg0, void* arg1);
void fn_1_264544(void* arg0, void* arg1);
void* fn_1_26675C(void** slot, void* container, void** saved);
void* fn_1_26668C(void* container, void** saved);
void fn_1_266DB0(void* container, void** node);
void fn_1_236D24(void* ptr);
void* fn_1_236D64(u32 size, int align);
void* fn_1_236CD0(s32 a, int b);
void fn_1_2B50E8(void* out, void** pair, int one, void** global, s32 a,
                 s32 b);
void fn_1_2B45A8(void* out, int zero);
void fn_1_2B5194(f32* out, int zero);
void fn_1_2B450C(void* c0, f32* p54, void* p);
void fn_1_2B44C8(void* c0, f32* p90, f32 a, f32 b, f32 c);
void fn_1_2B75A0(void* out, int zero);
void fn_1_2B4540(void* c0, void* p40);
s32 fn_1_2B4478(void* c0, void* p6c);
s32 fn_1_2B4228(void* c0, void* p6c, void* a, s32 b);
void fn_1_2B456C(void* c0, int minus1);
void fn_1_2B5004(void* p6c, int minus1);
f32 fn_1_280FB4(s32 h, void* a, void* b, void* c, f32 x, f32 y, f32 z);
f32 fn_1_280FBC(s32 h);
f32 fn_1_280F88(s32 h);
void fn_1_280F90(f32* out, s32 h);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(void* self, void* end, int one, void** item);
}

extern "C" void* fn_1_2643F0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* slot;
    void* saved = arg1;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot == (void*)(arg0 + 0x20)) {
        return 0;
    }
    if (*(u32*)((char*)slot + 0x10) == 0) {
        return 0;
    }
    *(s32*)((char*)slot + 0x24) = *(s32*)((char*)slot + 0x24) + 1;
    return *(void**)((char*)slot + 0x10);
}

extern "C" void fn_1_264468(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* slot;
    void* node;
    void* saved = arg1;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    node = slot;
    if (slot != (void*)(arg0 + 0x20)) {
        u32 counter = *(u32*)((char*)slot + 0x24);
        if (counter != 0) {
            *(u32*)((char*)slot + 0x24) = counter - 1;
        }
        if (*(u32*)((char*)node + 0x24) == 0) {
            fn_1_236D24(*(void**)((char*)node + 0x10));
            *(void**)((char*)node + 0x10) = 0;
        }
        if (*(u32*)((char*)node + 0x24) == 0 &&
            *(u32*)((char*)node + 0x28) == 0 &&
            *(u32*)((char*)node + 0x2C) == 0 &&
            *(u32*)((char*)node + 0x30) == 0 &&
            *(u32*)((char*)node + 0x34) == 0) {
            void* eraseNode = node;
            fn_1_266DB0(arg0 + 0x1C, &eraseNode);
        }
    }
}

extern "C" void fn_1_264544(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    void* slot;
    void* saved = arg1_;
    fn_1_26675C(&slot, arg0 + 0x1C, &saved);
    if (slot != (void*)(arg0 + 0x20)) {
        if (*(u32*)((char*)slot + 0x10) == 0) {
            *(s32*)(arg0 + 0x44) = *(s32*)(arg0 + 0x44) + 1;
            return;
        }
        *(s32*)(arg0 + 0x40) = *(s32*)(arg0 + 0x40) + 1;
        return;
    }
    s32 saved44 = *(s32*)(arg0 + 0x44);
    *(s32*)(arg0 + 0x44) = saved44 + 1;
    s32 key14 = *(s32*)(arg1 + 0x14);
    void* obj_ = fn_1_236D64(0x1C, 0x15);
    char* obj = (char*)obj_;
    *(s32*)(obj + 4) = 0x1C;
    if (obj != 0) {
        *(void**)(obj + 0) = lbl_1_data_3CF0;
        *(void**)(obj + 0) = lbl_1_data_361C0;
        *(void**)(obj + 0) = lbl_1_data_361A8;
    }
    *(void**)(obj + 0x18) = arg1_;
    *(s32*)(obj + 8) = 1;
    *(s16*)(obj + 0xC) = (s16)key14;
    *(s16*)(obj + 0xE) = 0x20;
    s32 key20 = *(s32*)(arg1 + 0x20);
    *(s32*)(obj + 0x10) = key20;
    *(s32*)(obj + 0x14) = key14 * 0x10 + 0x20;
    char local6C[0x24];
    void* tmp = lbl_1_rodata_1A5C0;
    tmp = obj_;
    fn_1_2B50E8(local6C, &tmp, 1, &lbl_1_rodata_1A5C0, key20, key14);
    char localC0[0x80];
    fn_1_2B45A8(localC0, 0);
    f32 local54[6];
    fn_1_2B5194(local54, 0);
    local54[0] = lbl_1_rodata_1A5C4;
    fn_1_2B450C(localC0, local54, &lbl_1_rodata_1A5C4);
    f32 local90[11];
    local90[0] = lbl_1_rodata_1A5C8;
    local90[1] = lbl_1_rodata_1A5CC;
    local90[2] = lbl_1_rodata_1A5C4;
    local90[4] = lbl_1_rodata_1A5CC;
    local90[5] = lbl_1_rodata_1A5CC;
    local90[6] = lbl_1_rodata_1A5D0;
    *(s32*)&local90[8] = 4;
    s32 handle = *(s32*)(arg0 + 0x2C);
    local90[0] = fn_1_280FB4(handle, &lbl_1_rodata_1A5C4,
                              &lbl_1_rodata_1A5CC, &lbl_1_rodata_1A5C8,
                              lbl_1_rodata_1A5C4, lbl_1_rodata_1A5CC,
                              lbl_1_rodata_1A5C8);
    local90[1] = fn_1_280FBC(handle);
    local90[2] = fn_1_280F88(handle);
    f32 local30[4];
    fn_1_280F90(local30, handle);
    local90[4] = local30[0];
    local90[5] = local30[1];
    local90[6] = local30[2];
    local90[7] = local30[3];
    fn_1_2B44C8(localC0, local90, local30[2], local30[1], local30[0]);
    char local40[0x14];
    fn_1_2B75A0(local40, 0);
    *(s32*)(local40 + 8) = 0x32;
    *(s32*)(local40 + 0xC) = 5;
    fn_1_2B4540(localC0, local40);
    s32 t27 = fn_1_2B4478(localC0, local6C);
    void* t28 = fn_1_236CD0(t27, 0x15);
    void* newNode = fn_1_26668C(arg0 + 0x1C, &saved);
    *(s32*)((char*)newNode + 4) = fn_1_2B4228(localC0, local6C, t28, t27);
    fn_1_236D24(t28);
    fn_1_2B456C(localC0, -1);
    if (obj != 0) {
        ((Slot2Fn*)(*(char**)obj))[2](obj_, 1);
    }
    void* var28 = arg0_;
    if (arg0 != 0) {
        var28 = arg0 + 8;
    }
    if (fn_1_2A6C20(arg1_, var28) == 0) {
        void* pair[2];
        pair[0] = var28;
        pair[1] = 0;
        fn_1_231E50(arg1 + 8,
                    *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0x0C) * 8, 1,
                    pair);
    }
    fn_1_2B5004(local6C, -1);
}
