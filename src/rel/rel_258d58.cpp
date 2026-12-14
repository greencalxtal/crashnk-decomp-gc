// REL unit .text 0x258D58..0x259098: fn_1_258D58 base
// ctor (fn_1_2349E8(self), stamp 355E4, fields at
// +0x14/+0x18/+0x1C/+0x20, lbl_1_rodata_19CB4 floats at
// +0x24/+0x28, registration through fn_1_2A6C20/
// fn_1_231E50 for both bodies); fn_1_258E8C destructor
// (slot+0xC, fn_1_2A6B1C, +0x14 zero, stamps
// 33EC4/33E84/3CF0, fn_1_2321F8 on +8, free for arg1>0);
// fn_1_258F78 slot+0x1C(self,0) when *(self+0x14) set;
// fn_1_258FB4 slot+0x8 on *(self+0x14) then clears it;
// fn_1_259004 defaults pair from fn_1_258B84 holder+8;
// fn_1_259070 counts non-null bodies at +0x1C/+0x20.

typedef signed int s32;
typedef signed short s16;
typedef float f32;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_355E4[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_19CB4;

typedef void (*SlotCFn)(void* self);
typedef void (*SlotOneFn)(void* self, int one);
typedef void (*SlotZeroFn)(void* self, int zero);

struct InsertCtxD58 {
    void* p;
    unsigned char b[4];
};

extern "C" {
void* fn_1_258D58(void* self, void* arg1, void* arg2, s32 arg3);
void* fn_1_258E8C(void* self, s16 arg1);
void fn_1_258F78(void* self);
void fn_1_258FB4(void* self);
void fn_1_259004(void* self, void** out);
s32 fn_1_259070(void* self);
void fn_1_2349E8(void* self);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(void* self, void* a, s32 one, void* ctx);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* self, int zero);
void fn_1_236F64(void* p, void* a, int flag);
void* fn_1_258B84();
}

extern "C" void* fn_1_258D58(void* self_, void* arg1, void* arg2, s32 arg3) {
    char* self = (char*)self_;
    fn_1_2349E8(self_);
    *(void**)(self + 0) = lbl_1_data_355E4;
    *(void**)(self + 0x14) = 0;
    *(void**)(self + 0x18) = (void*)arg3;
    *(f32*)(self + 0x24) = lbl_1_rodata_19CB4;
    *(f32*)(self + 0x28) = lbl_1_rodata_19CB4;
    *(void**)(self + 0x1C) = arg1;
    *(void**)(self + 0x20) = arg2;
    void* body1 = *(void**)(self + 0x1C);
    if (body1 != 0 && fn_1_2A6C20(body1, self_) == 0) {
        InsertCtxD58 ctx;
        ctx.p = self_;
        ctx.b[1] = 0;
        ctx.b[3] = 0;
        fn_1_231E50((char*)body1 + 8,
                    *(char**)((char*)body1 + 0x10) +
                        *(s32*)((char*)body1 + 0xC) * 8,
                    1, &ctx);
    }
    void* body2 = *(void**)(self + 0x20);
    if (body2 != 0 && fn_1_2A6C20(body2, self_) == 0) {
        InsertCtxD58 ctx;
        ctx.p = self_;
        ctx.b[1] = 0;
        ctx.b[3] = 0;
        fn_1_231E50((char*)body2 + 8,
                    *(char**)((char*)body2 + 0x10) +
                        *(s32*)((char*)body2 + 0xC) * 8,
                    1, &ctx);
    }
    return self_;
}

extern "C" void* fn_1_258E8C(void* self_, s16 arg1) {
    char* self = (char*)self_;
    if (self != 0) {
        *(void**)(self + 0) = lbl_1_data_355E4;
        ((SlotCFn*)(*(char**)self))[3](self);
        fn_1_2A6B1C(self_, 1);
        *(void**)(self + 0x14) = 0;
        if (self != 0) {
            *(void**)(self + 0) = lbl_1_data_33EC4;
            if (self != 0) {
                *(void**)(self + 0) = lbl_1_data_33E84;
                fn_1_2A6B1C(self_, 1);
                if (self + 8 != 0) {
                    if (self + 8 != 0) {
                        if (self + 8 != 0) {
                            fn_1_2321F8(self + 8, 0);
                        }
                    }
                }
                if (self != 0) {
                    *(void**)(self + 0) = lbl_1_data_3CF0;
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(self_, *(void**)(self + 4), 0x11);
        }
    }
    return self_;
}

extern "C" void fn_1_258F78(void* self_) {
    char* self = (char*)self_;
    if (*(void**)(self + 0x14) != 0) {
        ((SlotZeroFn*)(*(char**)self))[7](self_, 0);
    }
}

extern "C" void fn_1_258FB4(void* self_) {
    char* self = (char*)self_;
    void* temp = *(void**)(self + 0x14);
    if (temp != 0) {
        ((SlotOneFn*)(*(char**)temp))[2](temp, 1);
    }
    *(void**)(self + 0x14) = 0;
}

extern "C" void fn_1_259004(void* self_, void** out) {
    char* self = (char*)self_;
    void* def = *(void**)((char*)fn_1_258B84() + 8);
    void* a = *(void**)(self + 0x1C);
    if (a == 0) {
        a = def;
    }
    out[0] = a;
    void* b = *(void**)(self + 0x20);
    if (b == 0) {
        b = def;
    }
    out[1] = b;
}

extern "C" s32 fn_1_259070(void* self_) {
    char* self = (char*)self_;
    return (*(void**)(self + 0x1C) != 0) + (*(void**)(self + 0x20) != 0);
}
