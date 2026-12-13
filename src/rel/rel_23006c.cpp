// REL unit .text 0x23006C..0x230858: builds nineteen ref-counted
// objects (each created through fn_8005A8B4(arg0) as the creator
// argument, except the two literal-zero creators fn_800924F0 and
// fn_8008ABC0), stamps them through vtable slots 0x58/0x74/0x78,
// groups six of them into fn_8008829C lists with fn_8005B9F8,
// registers the three pairs on arg0+0x24 through slot 0x54, calls
// fn_80127380 three times and slot 0x9C, then releases all nineteen.

typedef unsigned int u32;
typedef float f32;

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern float lbl_1_rodata_17A48;
extern float lbl_1_rodata_17A4C;

extern "C" {
void* fn_8005A8B4(void* self);
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, void* item);
void fn_80127380(void* arg0, int a, int b);
RefObj* fn_8009ACD8(void* ctx);
RefObj* fn_80089F80(void* ctx);
RefObj* fn_80089144(void* ctx);
RefObj* fn_8008AFB0(void* ctx);
RefObj* fn_80086BA8(void* ctx);
RefObj* fn_8008BA80(void* ctx);
RefObj* fn_8008CC54(void* ctx);
RefObj* fn_8008CFA0(void* ctx);
RefObj* fn_800924F0(int zero);
RefObj* fn_8008ABC0(int zero);
RefObj* fn_8008829C(void* ctx);
}

static inline void releaseRef(RefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_23006C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    RefObj* sp50 = fn_8009ACD8(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp50->vt)[0x58 / 4](sp50, 0);
    ((void (**)(void*, int))sp50->vt)[0x74 / 4](sp50, 0);
    RefObj* sp4C = fn_80089F80(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp4C->vt)[0x74 / 4](sp4C, 1);
    RefObj* sp48 = fn_80089144(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp48->vt)[0x58 / 4](sp48, 0);
    ((void (**)(void*, int))sp48->vt)[0x74 / 4](sp48, 0);
    ((void (**)(void*, int))sp48->vt)[0x78 / 4](sp48, 1);
    RefObj* sp44 = fn_80089144(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp44->vt)[0x58 / 4](sp44, 0);
    ((void (**)(void*, int))sp44->vt)[0x74 / 4](sp44, 8);
    ((void (**)(void*, int))sp44->vt)[0x78 / 4](sp44, 9);
    RefObj* sp40 = fn_80089F80(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp40->vt)[0x74 / 4](sp40, 0);
    RefObj* sp3C = fn_8008AFB0(fn_8005A8B4(arg0_));
    ((void (**)(void*, int, int, int, int))sp3C->vt)[0x74 / 4](sp3C, 0, 0, 0, 1);
    RefObj* sp38 = fn_80086BA8(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp38->vt)[0x74 / 4](sp38, 0);
    RefObj* sp34 = fn_8008BA80(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp34->vt)[0x78 / 4](sp34, 1);
    ((void (**)(void*, int))sp34->vt)[0x74 / 4](sp34, 0);
    RefObj* sp30 = fn_8008BA80(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp30->vt)[0x78 / 4](sp30, 1);
    ((void (**)(void*, int))sp30->vt)[0x74 / 4](sp30, 1);
    RefObj* sp2C = fn_8008CC54(fn_8005A8B4(arg0_));
    ((void (**)(void*, int))sp2C->vt)[0x74 / 4](sp2C, 0);
    RefObj* sp28 = fn_8008CFA0(fn_8005A8B4(arg0_));
    *(unsigned char*)((char*)sp28 + 0xC) = 1;
    *(unsigned char*)((char*)sp28 + 0xD) = 0;
    RefObj* sp24 = fn_800924F0(0);
    ((void (**)(void*, int))sp24->vt)[0x74 / 4](sp24, 0);
    RefObj* sp20 = fn_8008ABC0(0);
    f32 vec[4];
    vec[0] = lbl_1_rodata_17A48;
    vec[1] = lbl_1_rodata_17A48;
    vec[2] = lbl_1_rodata_17A48;
    vec[3] = lbl_1_rodata_17A4C;
    ((void (**)(void*, f32*, f32))sp20->vt)[0x74 / 4](sp20, vec, lbl_1_rodata_17A48);
    RefObj* sp1C = fn_8008829C(fn_8005A8B4(arg0_));
    fn_8005B9F8(sp1C, sp50);
    fn_8005B9F8(sp1C, sp2C);
    fn_8005B9F8(sp1C, sp40);
    fn_8005B9F8(sp1C, sp3C);
    fn_8005B9F8(sp1C, sp38);
    fn_8005B9F8(sp1C, sp34);
    fn_8005B9F8(sp1C, sp24);
    fn_8005B9F8(sp1C, sp20);
    RefObj* sp18 = fn_8008829C(fn_8005A8B4(arg0_));
    fn_8005B9F8(sp18, sp34);
    RefObj* sp14 = fn_8008829C(fn_8005A8B4(arg0_));
    fn_8005B9F8(sp14, sp30);
    fn_8005B9F8(sp14, sp28);
    RefObj* sp10 = fn_8008829C(fn_8005A8B4(arg0_));
    fn_8005B9F8(sp10, sp28);
    fn_8005B9F8(sp10, sp30);
    fn_8005B9F8(sp10, sp38);
    fn_8005B9F8(sp10, sp3C);
    fn_8005B9F8(sp10, sp40);
    RefObj* spC = fn_8008829C(fn_8005A8B4(arg0_));
    fn_8005B9F8(spC, sp4C);
    fn_8005B9F8(spC, sp44);
    fn_8005B9F8(spC, sp34);
    RefObj* sp8 = fn_8008829C(fn_8005A8B4(arg0_));
    fn_8005B9F8(sp8, sp34);
    fn_8005B9F8(sp8, sp44);
    fn_8005B9F8(sp8, sp4C);
    fn_8005B9F8(sp8, sp2C);
    fn_8005B9F8(sp8, sp50);
    fn_8005B9F8(sp8, sp24);
    fn_8005B9F8(sp8, sp20);
    void* mgr = *(void**)(arg0 + 0x24);
    ((void (**)(void*, void*, void*, int))*(void**)mgr)[0x54 / 4](mgr, sp1C, sp18, 0);
    ((void (**)(void*, void*, void*, int))*(void**)mgr)[0x54 / 4](mgr, sp14, sp10, 0);
    ((void (**)(void*, void*, void*, int))*(void**)mgr)[0x54 / 4](mgr, spC, sp8, 0);
    fn_80127380(arg0_, 0, 1);
    fn_80127380(arg0_, 1, 1);
    fn_80127380(arg0_, 2, 1);
    ((void (**)(void*, int))*(void**)arg0)[0x9C / 4](arg0_, 1);
    releaseRef(sp8);
    releaseRef(spC);
    releaseRef(sp10);
    releaseRef(sp14);
    releaseRef(sp18);
    releaseRef(sp1C);
    releaseRef(sp20);
    releaseRef(sp24);
    releaseRef(sp28);
    releaseRef(sp2C);
    releaseRef(sp30);
    releaseRef(sp34);
    releaseRef(sp38);
    releaseRef(sp3C);
    releaseRef(sp40);
    releaseRef(sp44);
    releaseRef(sp48);
    releaseRef(sp4C);
    releaseRef(sp50);
}
