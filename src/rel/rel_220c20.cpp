// REL unit .text 0x220C20..0x220DC0: fn_8011CE18(self, arg1); when
// arg1 is zero, clear +0x30, build the local 0x10001 word, create an
// object via fn_1_1E8B78(0), call its slots +0x74(&local, *(self+0x2C),
// 0, 0) and +0x90(4, 0, 0), notify items at +0x34+lbl_58960*4 via
// slot +0x68(i, &lbl_80239B10), drain the list at +0x20 (release last
// item, fn_800288A4 shrink, zero the freed slot), append via
// fn_8005B9F8 and release the object.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_8011CE18(void* self, int arg);
void* fn_1_1E8B78(int v);
void fn_800288A4(void* list, s32 idx);
void fn_8005B9F8(void* list, void* item);
void fn_800590E4(void* p);
extern s32 lbl_1_bss_58960;
extern char lbl_80239B10[];
}

extern "C" void fn_1_220C20(void* arg0, u8 arg1) {
    char* p = (char*)arg0;
    fn_8011CE18(arg0, arg1);
    if (arg1 != 0) {
        return;
    }
    *(u32*)(p + 0x30) = 0;
    int spC;
    spC = 0;
    spC = 1;
    spC = 0x10001;
    RefObj* obj = (RefObj*)fn_1_1E8B78(0);
    ((void (**)(void*, int*, u32, int, int))obj->vt)[0x74 / 4](obj, &spC, *(u32*)(p + 0x2C), 0, 0);
    ((void (**)(void*, int, int, int))obj->vt)[0x90 / 4](obj, 4, 0, 0);
    s32 i = *(s32*)(p + 0x30);
    while (i < *(s32*)(p + 0x2C)) {
        RefObj* item = *(RefObj**)((char*)obj + lbl_1_bss_58960 * 4 + 0x34);
        ((void (**)(void*, s32, void*))item->vt)[0x68 / 4](item, i, (void*)lbl_80239B10);
        i++;
    }
    for (;;) {
        char* list = *(char**)(p + 0x20);
        s32 count = *(s32*)(list + 8);
        if (count == 0) {
            break;
        }
        RefObj* last = *(RefObj**)(*(char**)(list + 0x10) + (count - 1) * 4);
        if (last != 0) {
            last->refs--;
            if ((last->refs & 0x7FFFFF) == 0) fn_800590E4(last);
        }
        fn_800288A4(list, count - 1);
        *(void**)(*(char**)(list + 0x10) + *(s32*)(list + 8) * 4) = 0;
    }
    char* list = *(char**)(p + 0x20);
    fn_8005B9F8(list, obj);
    if (obj != 0) {
        obj->refs--;
        if ((obj->refs & 0x7FFFFF) == 0) fn_800590E4(obj);
    }
}
