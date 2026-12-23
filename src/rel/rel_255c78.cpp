// REL unit .text 0x255C78..0x255D08: fn_1_255C78 reads an
// s32 through fn_1_255F44(arg0,&tmp) and stores its low
// halfword at *(arg1+0) (sth); fn_1_255CC0 stores the
// full word. Both return arg0.

typedef unsigned short u16;
typedef signed int s32;

extern "C" {
void* fn_1_255C78(void* arg0, void* arg1);
void* fn_1_255CC0(void* arg0, void* arg1);
void fn_1_255F44(void* self, s32* out);
}

extern "C" void* fn_1_255C78(void* arg0, void* arg1) {
    s32 tmp;
    fn_1_255F44(arg0, &tmp);
    *(u16*)arg1 = tmp;
    return arg0;
}

extern "C" void* fn_1_255CC0(void* arg0, void* arg1) {
    s32 tmp;
    fn_1_255F44(arg0, &tmp);
    *(s32*)arg1 = tmp;
    return arg0;
}
