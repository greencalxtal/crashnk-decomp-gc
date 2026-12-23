// REL unit .text 0x23D064..0x23D1B8: fn_1_23D064 is the
// meta fields-init for lbl_1_data_342F0+0x90 (fn_80056B18/
// fn_800566BC/fn_80056674/fn_80056738, lazy lbl_802339E0 id);
// fn_1_23D130/fn_1_23D174 call fn_80058A38/fn_8001B5A0(arg0)
// then dispatch vtable slots 0x50/0x54 of arg0+0x94's object
// with a stack out-slot.

typedef unsigned int u32;
typedef signed long s32;

extern s32 lbl_1_bss_6549C;
extern u32 lbl_802339E0;
extern void* lbl_802329D0;
extern char lbl_1_data_342F0[];

extern "C" {
void fn_1_23D064();
void fn_1_23D130(void* arg0);
void fn_1_23D174(void* arg0);
s32 fn_80056B18(s32 obj, void* data);
void fn_800566BC(s32 obj, void* data, int two);
void* fn_80056674(s32 obj, s32 index);
u32 fn_800575B0(s32 value);
void fn_80056738(s32 obj, void* a, void* b, void* c, s32 index);
void fn_80058A38(void* obj);
void fn_8001B5A0(void* obj);
}

extern "C" void fn_1_23D064() {
    s32 temp29 = lbl_1_bss_6549C;
    char* data = lbl_1_data_342F0;
    s32 temp28 = fn_80056B18(temp29, data);
    fn_800566BC(temp29, data + 0x90, 2);
    char* temp31 = (char*)fn_80056674(temp29, temp28 + 1);
    if (lbl_802339E0 == 0) {
        lbl_802339E0 = fn_800575B0(*(s32*)((char*)lbl_802329D0 + 0x34));
    }
    *(u32*)(temp31 + 0x38) = lbl_802339E0;
    *(unsigned char*)(temp31 + 0x34) = 1;
    fn_80056738(temp29, data + 0x98, data + 0xA0, data + 0xA8, temp28);
}

extern "C" void fn_1_23D130(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_80058A38(arg0_);
    void* obj94 = *(void**)(arg0 + 0x94);
    void* sp8;
    ((void (**)(void*, void*))*(void**)obj94)[0x50 / 4](&sp8, obj94);
}

extern "C" void fn_1_23D174(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_8001B5A0(arg0_);
    void* obj94 = *(void**)(arg0 + 0x94);
    void* sp8;
    ((void (**)(void*, void*))*(void**)obj94)[0x54 / 4](&sp8, obj94);
}
