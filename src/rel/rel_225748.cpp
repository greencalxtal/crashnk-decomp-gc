// REL unit .text 0x225748..0x225848: clear +0x88; when arg1 and the
// byte at +0x80 are set, store vtable slot +0xA8(arg0, *(arg0+0x8C))
// there; set +0x3C=1, call fn_1_1F8484, register the +0x84 list items
// (stride 0xC) into the +0x90 object, then move that holder into
// +0xC (addref new, release old).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_1_1F8484(void* arg0, u8 arg1);
void fn_800A2254(void* obj, void* list);
void fn_800A21B8(void* obj, void* item);
void fn_800590E4(void* p);
}

extern "C" void fn_1_225748(void* arg0, u8 arg1) {
    char* p = (char*)arg0;
    *(u32*)(p + 0x88) = 0;
    if (arg1 != 0 && *(u8*)(p + 0x80) != 0) {
        *(u32*)(p + 0x88) = ((u32 (**)(void*, void*))*(void**)arg0)[0xA8 / 4](arg0, *(void**)(p + 0x8C));
    }
    *(u32*)(p + 0x3C) = 1;
    fn_1_1F8484(arg0, arg1);
    void* list = *(void**)(p + 0x84);
    s32 count = *(s32*)((char*)list + 8);
    fn_800A2254(*(void**)(p + 0x90), list);
    for (s32 i = 0; i < count; i++) {
        fn_800A21B8(*(void**)(p + 0x90), *(char**)((char*)*(void**)(p + 0x84) + 0x10) + i * 0xC);
    }
    RefObj* temp = *(RefObj**)(p + 0x90);
    if (temp != 0) {
        temp->refs++;
    }
    RefObj* old = *(RefObj**)(p + 0xC);
    if (old != 0) {
        old->refs--;
        if ((old->refs & 0x7FFFFF) == 0) fn_800590E4(old);
    }
    *(void**)(p + 0xC) = temp;
}
