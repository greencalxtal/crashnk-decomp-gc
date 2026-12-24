// cri unit .text 0x8019CDEC-0x8019D0D0: object slot table (16 slots of 0xD8 bytes at lbl_80260994).
// Offsets from the retail asm: +0x0 in-use halfword, +0x8 handle, +0x38..+0x44 args,
// +0x78/+0x80 callbacks, +0x88/+0x8C running counters, +0xBC/+0xD0..+0xD4 state.

extern "C" {
void fn_801A5350(unsigned int);
unsigned int fn_801A542C(void);
void fn_801A5584(void);
void* memset(void*, int, unsigned long);
int memcmp(const void*, const void*, unsigned long);
extern char lbl_80260994[];
extern int lbl_80260980;
extern char lbl_801E9018[];
int fn_8019D024(void* arg0, int* arg1, int* arg2, int* arg3);
void fn_8019D008(void* arg0, int unused, int arg2);

void fn_8019CDEC(void* arg0) {
    char* p = (char*)arg0;
    if (p != 0) {
        unsigned int h = *(unsigned int*)(p + 0x8);
        *(unsigned int*)(p + 0x8) = 0;
        fn_801A5350(h);
        memset(p, 0, 0xD8);
        *(short*)p = 0;
    }
}

void* fn_8019CE40(int arg0, int arg1, int arg2, int arg3) {
    int used = 0;
        while (used < 16 && *(short*)(lbl_80260994 + used * 0xD8) != 0) {
        used++;
    }
    if (used == 16) {
        return 0;
    }
    char* t = lbl_80260994 + used * 0xD8;
    memset(t, 0, 0xD8);
    *(short*)t = 1;
    *(unsigned int*)(t + 0x8) = fn_801A542C();
    if (*(unsigned int*)(t + 0x8) == 0) {
        if (t != 0) {
            *(unsigned int*)(t + 0x8) = 0;
            fn_801A5350(0);
            memset(t, 0, 0xD8);
            *(short*)t = 0;
        }
        return 0;
    }
    *(int*)(t + 0x38) = arg0;
    *(int*)(t + 0x3C) = arg1;
    *(int*)(t + 0x40) = arg2;
    *(int*)(t + 0x44) = arg3;
    *(void**)(t + 0x78) = (void*)fn_8019D024;
    *(void**)(t + 0x7C) = t;
    *(void**)(t + 0x80) = (void*)fn_8019D008;
    *(void**)(t + 0x84) = t;
    *(int*)(t + 0xBC) = 0;
    *(short*)(t + 0xD0) = 0;
    *(short*)(t + 0xD2) = -0x80;
    *(short*)(t + 0xD4) = -0x80;
    memset(t + 0xC0, 0, 0x10);
    return t;
}

void fn_8019D008(void* arg0, int unused, int arg2) {
    *(int*)((char*)arg0 + 0x8C) += arg2;
    *(int*)((char*)arg0 + 0x88) += arg2;
}

int fn_8019D024(void* arg0, int* arg1, int* arg2, int* arg3) {
    char* p = (char*)arg0;
    *arg1 = *(int*)(p + 0x8C);
    *arg2 = *(int*)(p + 0x40) - *(int*)(p + 0x8C);
    *arg3 = *(int*)(p + 0x18) - *(int*)(p + 0x88);
    return *(int*)(p + 0x3C);
}

void fn_8019D054(void) {
    fn_801A5584();
    int old = lbl_80260980;
    lbl_80260980 = old + 1;
    memset(lbl_80260994, 0, 0xD80);
}

int fn_8019D09C(void* arg0) {
    return memcmp(arg0, lbl_801E9018, 4) == 0;
}
}
