// REL unit .text 0x2417E0..0x2419F0: fn_1_2417E0 frees
// arg0+0x14 then re-interns arg1 into it; fn_1_241830 lazily
// creates the lbl_1_bss_66478 default and selects it when
// arg0 is null; fn_1_2418B4 pushes a CLASS entry, repairs a
// missing name to "<no_name>", fans out slot 0xC over the
// lbl_1_bss_6648C list and pops; fn_1_2419B0 calls slot 0x8
// on *lbl_1_bss_6647C. Arguments checked against the retail
// registers (free/intern calls take the loaded pointer).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern void* lbl_1_bss_66474;
extern void* lbl_1_bss_66478;
extern void** lbl_1_bss_6647C;
extern char lbl_1_bss_6648C[];
extern char lbl_1_rodata_17E10[];
extern char lbl_1_rodata_17E18[];
extern char lbl_1_rodata_17E2C[];

extern "C" {
void fn_1_2417E0(void* arg0, void* arg1);
void fn_1_241830(void* arg0);
s32 fn_1_2418B4(void* arg0, void* arg1);
void fn_1_2419B0();
void fn_1_236D24(void* p);
void* fn_1_23960C(void* s);
s32 fn_1_2395CC(u8* s);
void* fn_1_236D64(int size, int align);
void* fn_1_23A598(void* arg0);
void fn_1_23FA88(void* list, void* a, void* b);
void fn_1_23F88C(void* list, void* msg);
u8 fn_1_23FA04(void* list);
}

extern "C" void fn_1_2417E0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    if (*(void**)(arg0 + 0x14) != 0) {
        fn_1_236D24(*(void**)(arg0 + 0x14));
    }
    *(void**)(arg0 + 0x14) = fn_1_23960C(arg1);
}

extern "C" void fn_1_241830(void* arg0) {
    if (lbl_1_bss_66478 == 0) {
        char* made = (char*)fn_1_236D64(0x14, 0xD);
        *(s32*)(made + 4) = 0x14;
        void* res = made;
        if (made != 0) {
            res = fn_1_23A598(made);
        }
        lbl_1_bss_66478 = res;
    }
    lbl_1_bss_66474 = arg0 != 0 ? arg0 : lbl_1_bss_66478;
}

extern "C" s32 fn_1_2418B4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1, lbl_1_rodata_17E10, *(void**)(arg0 + 0x14));
    if (*(void**)(arg0 + 0x14) == 0 ||
        fn_1_2395CC((u8*)*(void**)(arg0 + 0x14)) == 0) {
        fn_1_23F88C(arg1, lbl_1_rodata_17E18);
        if (*(void**)(arg0 + 0x14) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x14));
        }
        *(void**)(arg0 + 0x14) = fn_1_23960C(lbl_1_rodata_17E2C);
    }
    char** items = *(char***)((char*)lbl_1_bss_6648C + 8);
    char** end = items + *(s32*)((char*)lbl_1_bss_6648C + 4);
    char** cur = items;
    while (cur < end) {
        void* obj = *cur;
        ((void (**)(void*, void*, void*))*(void**)obj)[0xC / 4](
            obj, arg0_, arg1);
        cur += 1;
    }
    return fn_1_23FA04(arg1) == 0;
}

extern "C" void fn_1_2419B0() {
    if (*lbl_1_bss_6647C != 0) {
        void* obj = *lbl_1_bss_6647C;
        ((void (**)(void*))*(void**)obj)[8 / 4](obj);
    }
}
