// REL unit .text 0x1C76D4..0x1C7C8C (from tu_1c76d4).
//
// fn_1_1C76D4(arg0, arg1): fn_1_1A03F0(arg0, arg1) (both pass
//   through); memcpy(&sp14, *(arg1+0xC), 4); *(arg1+0xC) += 4;
//   *(u8*)(arg0+0x40) = (sp14 == 1); *(arg0+0x1C) =
//   fn_1_1BA1BC(arg1, old cursor); release *(arg0+0x20) if set;
//   *(arg0+0x20) = fn_80134B3C(*(lbl_1_bss_730+0x58));
//   fn_800A66FC(*(arg0+0x20)+0x20); then seven 4-byte memcpy reads
//   from the arg1 cursor into arg0+0x34/+0x38/+0x3C/+0x24/+0x28/
//   +0x2C/+0x30 (cursor advances between reads; temp_r5 is the
//   cursor before the final advance, kept in a register);
//   fn_1_1A2AF4(arg0+0x34, arg0+0x38) (two arguments -- the retail
//   r5 cursor value is a leftover); *(arg0+0x38) =
//   *lbl_1_rodata_17188 - *(arg0+0x38); sp10 = spC =
//   *(arg0+0x24) (float); fn_1_1A2AF4(&sp10, &spC);
//   fn_800A7450(*(arg0+0x20)+0x20, f28, f2C, f30);
//   sp18vec = {sp10, spC, *(arg0+0x24)}; fn_800A7194(
//   *(arg0+0x20)+0x20, &sp18vec) (two arguments);
//   fn_800A6EE0(*(arg0+0x20)+0x20, arg0+0x34); sp8 =
//   fn_80130168(*(lbl_1_bss_730+0x58)); slot90(sp8, (s32)(arg0+0x34)
//   as in retail r4, 0, 0); slot88(sp8, &lbl_1_rodata_1718C,
//   *lbl_1_rodata_1718C); fn_80112E94(*(arg0+0x20), sp8);
//   release sp8 (reloaded).
// fn_1_1C7978(arg0, arg1): fn_1_1C76D4(arg0, arg1); memcpy(&spC,
//   *(arg1+0xC), 4); *(arg1+0xC) += 4 (reload+advance); product =
//   spC * 0xF4240; *(arg0+0x4C) = product (low);
//   *(arg0+0x48) = product >> 31 (arithmetic); slot90(
//   fn_1_1C7C8C(arg0) (one argument), spC, *(arg0+0x48),
//   *(arg0+0x4C)); sp8 = fn_80134B3C(*(lbl_1_bss_730+0x58));
//   fn_80112E94(fn_1_1C7C8C(arg0), sp8); fn_1_1C7D74(arg0,
//   *lbl_1_bss_4F7C8); release sp8 if set.
// fn_1_1C7A6C(self): if (*(u8*)(self+0x51)==0) { =1;
//   slot88(fn_1_1C7C8C(self), &1718C, *1718C); fn_1_1C7BA8(self); }
// fn_1_1C7ACC(self): mirror with the byte cleared first.
// fn_1_1C7B2C(self, arg1): t1 = fn_1_1BAB18(*(self+0x1C), 0x200);
//   t2 = fn_1_1C9658(t1) (r3 pass-through); fn_1_1B8EB8(t1);
//   fn_1_1C7CC0(self, t2); if ((u8)arg1) fn_800A6EE0(
//   *(self+0x20)+0x20, self+0x34).
// fn_1_1C7BA8(self): if byte+0x51 == 0: t = fn_1_1BAB18(...);
//   r = fn_1_1C9658(t); fn_1_1B8EB8(t); fn_1_1C7CC0(self, r);
//   return. Else: t = fn_1_1BAB18(...); buf =
//   fn_1_1B8E40(strlen(t) + strlen(&lbl_1_data_2643C) + 1);
//   strcpy(buf, &lbl_1_data_2643C); strcat(buf, t); r =
//   fn_1_1C9658(buf); fn_1_1B8EB8(buf); fn_1_1B8EB8(t);
//   fn_1_1C7CC0(self, r).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Self {
    char pad0[0x1C];
    s32 f1C;       // 0x1C
    RefObj* f20;   // 0x20
    f32 f24;       // 0x24
    f32 f28;       // 0x28
    f32 f2C;       // 0x2C
    f32 f30;       // 0x30
    f32 f34;       // 0x34
    f32 f38;       // 0x38
    f32 f3C;       // 0x3C
    u8 f40;        // 0x40
    char pad41[7];
    s32 f48;       // 0x48
    s32 f4C;       // 0x4C
    char pad50;
    u8 f51;        // 0x51
};

struct Reader {
    char pad0[0xC];
    char* fC;  // 0x0C cursor
};

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_4F7C8;
extern char lbl_1_data_2643C[];
extern f32 lbl_1_rodata_17188;
extern f32 lbl_1_rodata_1718C;
void fn_1_1A03F0(void* a, void* b);
void* memcpy(void* dst, const void* src, u32 n);
s32 fn_1_1BA1BC(void* a, void* b);
void fn_800590E4(void* p);
void* fn_80134B3C(void* a);
void fn_800A66FC(void* a);
void fn_1_1A2AF4(f32* a, f32* b);
void fn_800A7450(void* out, f32 ax, f32 ay, f32 az);
void fn_800A7194(void* m, void* s);
void fn_800A6EE0(void* a, void* b);
void* fn_80130168(void* a);
void fn_80112E94(void* a, void* b);
void* fn_1_1C7C8C(char* self);
void fn_1_1C7D74(void* a, void* b);
void fn_1_1C7CC0(void* a, void* b);
char* fn_1_1BAB18(void* a, s32 b);
s32 fn_1_1C9658(void* a);
void fn_1_1B8EB8(void* a);
void* fn_1_1B8E40(s32 size);
u32 strlen(const char* a);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
void fn_1_1C76D4(Self* a, Reader* b);
void fn_1_1C7BA8(Self* a);
}

static void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

#define VAL58 (*(void**)((char*)lbl_1_bss_730 + 0x58))

extern "C" void fn_1_1C76D4(Self* arg0, Reader* arg1) {
    s32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp18[3];
    void* sp8;
    char* temp;
    char* next;

    fn_1_1A03F0(arg0, arg1);
    memcpy(&sp14, arg1->fC, 4);
    temp = arg1->fC;
    arg1->fC = temp + 4;
    arg0->f40 = (sp14 == 1);
    arg0->f1C = fn_1_1BA1BC(arg1, temp);
    refRelease(arg0->f20);
    arg0->f20 = (RefObj*)fn_80134B3C(VAL58);
    fn_800A66FC((char*)arg0->f20 + 0x20);
    memcpy(&arg0->f34, arg1->fC, 4);
    arg1->fC += 4;
    memcpy(&arg0->f38, arg1->fC, 4);
    arg1->fC += 4;
    memcpy(&arg0->f3C, arg1->fC, 4);
    arg1->fC += 4;
    memcpy(&arg0->f24, arg1->fC, 4);
    arg1->fC += 4;
    memcpy(&arg0->f28, arg1->fC, 4);
    arg1->fC += 4;
    memcpy(&arg0->f2C, arg1->fC, 4);
    arg1->fC += 4;
    next = arg1->fC;
    memcpy(&arg0->f30, arg1->fC, 4);
    arg1->fC = next + 4;
    fn_1_1A2AF4(&arg0->f34, &arg0->f38);
    arg0->f38 = lbl_1_rodata_17188 - arg0->f38;
    sp10 = arg0->f24;
    spC = arg0->f24;
    fn_1_1A2AF4(&sp10, &spC);
    fn_800A7450((char*)arg0->f20 + 0x20, arg0->f28, arg0->f2C, arg0->f30);
    sp18[0] = sp10;
    sp18[1] = spC;
    sp18[2] = arg0->f24;
    fn_800A7194((char*)arg0->f20 + 0x20, sp18);
    fn_800A6EE0((char*)arg0->f20 + 0x20, &arg0->f34);
    sp8 = fn_80130168(VAL58);
    {
        void** vt = *(void***)sp8;
        ((void (*)(void*, s32, s32, s32))vt[0x90 / 4])(
            sp8, (s32)(u32)(char*)&arg0->f34, 0, 0);
    }
    {
        void** vt = *(void***)sp8;
        ((void (*)(void*, void*, f32))vt[0x88 / 4])(
            sp8, (void*)&lbl_1_rodata_1718C, lbl_1_rodata_1718C);
    }
    fn_80112E94(arg0->f20, sp8);
    refRelease((RefObj*)sp8);
}

extern "C" void fn_1_1C7978(Self* arg0, Reader* arg1) {
    s32 spC;
    void* sp8;
    s32 product;

    fn_1_1C76D4(arg0, arg1);
    memcpy(&spC, arg1->fC, 4);
    arg1->fC += 4;
    product = spC * 0xF4240;
    arg0->f4C = product;
    arg0->f48 = product >> 31;
    {
        void* obj = fn_1_1C7C8C((char*)arg0);
        void** vt = *(void***)obj;
        ((void (*)(void*, s32, s32, s32))vt[0x90 / 4])(
            obj, spC, arg0->f48, arg0->f4C);
    }
    sp8 = fn_80134B3C(VAL58);
    fn_80112E94(fn_1_1C7C8C((char*)arg0), sp8);
    fn_1_1C7D74(arg0, lbl_1_bss_4F7C8);
    refRelease((RefObj*)sp8);
}

extern "C" void fn_1_1C7A6C(Self* arg0) {
    if (arg0->f51 == 0) {
        void* obj;
        void** vt;
        arg0->f51 = 1;
        obj = fn_1_1C7C8C((char*)arg0);
        vt = *(void***)obj;
        ((void (*)(void*, void*, f32))vt[0x88 / 4])(
            obj, (void*)&lbl_1_rodata_1718C, lbl_1_rodata_1718C);
        fn_1_1C7BA8(arg0);
    }
}

extern "C" void fn_1_1C7ACC(Self* arg0) {
    if (arg0->f51 != 0) {
        void* obj;
        void** vt;
        arg0->f51 = 0;
        obj = fn_1_1C7C8C((char*)arg0);
        vt = *(void***)obj;
        ((void (*)(void*, void*, f32))vt[0x88 / 4])(
            obj, (void*)&lbl_1_rodata_1718C, lbl_1_rodata_1718C);
        fn_1_1C7BA8(arg0);
    }
}

extern "C" void fn_1_1C7B2C(Self* arg0, u8 arg1) {
    void* t1 = fn_1_1BAB18(*(void**)((char*)arg0 + 0x1C), 0x200);
    void* t2 = (void*)fn_1_1C9658(t1);

    fn_1_1B8EB8(t1);
    fn_1_1C7CC0(arg0, t2);
    if (arg1 != 0) {
        fn_800A6EE0((char*)arg0->f20 + 0x20, &arg0->f34);
    }
}

extern "C" void fn_1_1C7BA8(Self* arg0) {
    if (arg0->f51 == 0) {
        void* t = fn_1_1BAB18(*(void**)((char*)arg0 + 0x1C), 0x200);
        void* r = (void*)fn_1_1C9658(t);

        fn_1_1B8EB8(t);
        fn_1_1C7CC0(arg0, r);
        return;
    }
    {
        char* t = fn_1_1BAB18(*(void**)((char*)arg0 + 0x1C), 0x200);
        char* buf = (char*)fn_1_1B8E40(strlen(t) + strlen(lbl_1_data_2643C) + 1);
        void* r;

        strcpy(buf, lbl_1_data_2643C);
        strcat(buf, t);
        r = (void*)fn_1_1C9658(buf);
        fn_1_1B8EB8(buf);
        fn_1_1B8EB8(t);
        fn_1_1C7CC0(arg0, r);
    }
}
