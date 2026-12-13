// REL unit .text 0x25FECC..0x26008C: fn_1_25FECC calls
// fn_1_258D58(self,arg1,arg2,1), stamps lbl_1_data_35CD0,
// array-constructs at +0x30 (fn_1_2493F0, 0x10, 2) and
// stores lbl_1_rodata_1A248 at +0x30..+0x48 step 4 in
// retail order; returns self. fn_1_25FF48 builds a local
// bundle (array at +0x10, float pair lbl_1_rodata_1A248/
// lbl_1_rodata_1A24C overwritten by arg0+0x24..+0x48
// fields), then slot +0x34 on *(arg0+0x14) or creates a
// 0x50 object via fn_1_259004/fn_1_236D64/fn_1_297174.

typedef signed int s32;
typedef float f32;

extern char lbl_1_data_35CD0[];
extern float lbl_1_rodata_1A248;
extern float lbl_1_rodata_1A24C;

typedef void (*Slot34Fn)(void* self, void* arg);

extern "C" {
void* fn_1_25FECC(void* self, void* arg1, void* arg2);
void fn_1_25FF48(void* arg0, void* arg1);
void fn_1_258D58(void* self, void* a, void* b, s32 n);
void fn_80007024(void* ptr, void (*ctor)(void*), void (*dtor)(void*),
                 unsigned int size, unsigned int count);
void fn_1_2493F0(void* p);
void fn_1_25BF20(void* p);
void fn_1_259004(void* self, s32* out);
void* fn_1_236D64(int size, int align);
void fn_1_297174(void* made, void* arg1, void* bundle, s32 v6, s32 v7);
}

extern "C" void* fn_1_25FECC(void* self_, void* arg1, void* arg2) {
    char* self = (char*)self_;
    fn_1_258D58(self_, arg1, arg2, 1);
    *(void**)(self + 0) = lbl_1_data_35CD0;
    fn_80007024(self + 0x30, fn_1_2493F0, 0, 0x10, 2);
    *(f32*)(self + 0x38) = lbl_1_rodata_1A248;
    *(f32*)(self + 0x34) = lbl_1_rodata_1A248;
    *(f32*)(self + 0x30) = lbl_1_rodata_1A248;
    *(f32*)(self + 0x48) = lbl_1_rodata_1A248;
    *(f32*)(self + 0x44) = lbl_1_rodata_1A248;
    *(f32*)(self + 0x40) = lbl_1_rodata_1A248;
    return self_;
}

extern "C" void fn_1_25FF48(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char local[0x30] __attribute__((aligned(16)));
    char* base = local;
    fn_80007024(base + 0x10, fn_1_25BF20, 0, 0x10, 2);
    *(f32*)(base + 0x10) = lbl_1_rodata_1A248;
    *(f32*)(base + 4) = lbl_1_rodata_1A24C;
    *(f32*)(base + 0) = lbl_1_rodata_1A24C;
    *(f32*)(base + 0x14) = lbl_1_rodata_1A248;
    *(f32*)(base + 0x18) = lbl_1_rodata_1A248;
    *(f32*)(base + 0x20) = lbl_1_rodata_1A248;
    *(f32*)(base + 0x24) = lbl_1_rodata_1A248;
    *(f32*)(base + 0x28) = lbl_1_rodata_1A248;
    *(f32*)(base + 0) = *(f32*)(arg0 + 0x24);
    *(f32*)(base + 4) = *(f32*)(arg0 + 0x28);
    *(f32*)(base + 0x10) = *(f32*)(arg0 + 0x30);
    *(f32*)(base + 0x14) = *(f32*)(arg0 + 0x34);
    *(f32*)(base + 0x18) = *(f32*)(arg0 + 0x38);
    *(f32*)(base + 0x20) = *(f32*)(arg0 + 0x40);
    *(f32*)(base + 0x24) = *(f32*)(arg0 + 0x44);
    *(f32*)(base + 0x28) = *(f32*)(arg0 + 0x48);
    void* temp = *(void**)(arg0 + 0x14);
    if (temp != 0) {
        ((Slot34Fn*)(*(char**)temp))[13](temp, base);
    } else {
        s32 pair[2];
        fn_1_259004(arg0_, pair);
        char* made = (char*)fn_1_236D64(0x50, 0);
        *(s32*)(made + 4) = 0x50;
        void* var = made;
        if (var != 0) {
            fn_1_297174(made, arg1, base, pair[0], pair[1]);
        }
        *(void**)(arg0 + 0x14) = var;
    }
}
