// CRI ADXT: pause, error code, server tick and output volume/pan accessors
// (.text 0x801A2DB8..0x801A3118). Pool: lbl_8025F3B4, 16 slots of 0xC0.

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" {
void fn_8019E588(const char* msg);
void fn_8019D7E8(void);  // lock
void fn_8019D7C8(void);  // unlock
void fn_801987B0(void);
void ADXT_ExecHndl(void* self);
void fn_801A5F5C(void);
void fn_801A5FBC(void* c, int v);
void fn_801A5EFC(void* c, int v);
short fn_80198580(void* h);
void fn_801A32D0(void* self, int* a, int* b);
extern char lbl_801E9148[];
extern char lbl_801E928C[];
extern char lbl_801E9490[];
extern char lbl_801E94BC[];
extern char lbl_801E94E8[];
extern char lbl_801E9574[];
extern int lbl_8025F3B0;
extern char lbl_8025F3B4[];
extern int lbl_80264C60;
extern int lbl_80264C64;  // server re-entry guard
extern int lbl_80264C8C;
}

extern "C" void ADXT_Pause(void* adxt, int sw) {
    if (adxt == 0) {
        fn_8019E588(lbl_801E9148);
        return;
    }
    int stat = FLD(signed char, adxt, 0x1);
    if (sw == FLD(signed char, adxt, 0x72)) return;
    fn_8019D7E8();
    FLD(signed char, adxt, 0x72) = sw;
    if (stat == 3 || stat == 4) {
        if (sw == 1) {
            fn_801A5FBC(FLD(void*, adxt, 0xC), 0);
        } else {
            fn_801A5FBC(FLD(void*, adxt, 0xC), 1);
            FLD(int, adxt, 0xA0) = lbl_8025F3B0;
        }
        int save = lbl_80264C60;
        lbl_80264C60 = 0;
        int a, b;
        fn_801A32D0(adxt, &a, &b);
        float r = (float)a / (float)b;
        float t = (float)lbl_80264C8C * r;
        lbl_80264C60 = save;
        FLD(unsigned int, adxt, 0x9C) = t;
    }
    fn_8019D7C8();
}

extern "C" int ADXT_GetErrCode(void* adxt) {
    if (adxt == 0) {
        fn_8019E588(lbl_801E928C);
        return -1;
    }
    return FLD(short, adxt, 0x60);
}

extern "C" void fn_801A2F44(void) {
    fn_8019D7E8();
    if (lbl_80264C64 != 0) {
        fn_8019D7C8();
        return;
    }
    lbl_80264C64 = 1;
    fn_8019D7C8();
    fn_8019D7E8();
    fn_801987B0();
    lbl_80264C64 = 2;
    for (int i = 0; i < 16; i++) {
        char* p = lbl_8025F3B4 + i * 0xC0;
        if (*p == 1) ADXT_ExecHndl(p);
    }
    lbl_80264C64 = 3;
    fn_801A5F5C();
    lbl_80264C64 = 0;
    fn_8019D7C8();
}

extern "C" void fn_801A2FFC(void* adxt, int v) {
    FLD(char, adxt, 0x6D) = v;
}

extern "C" void ADXT_SetSvrFreq(void* adxt, int freq) {
    if (adxt == 0) {
        fn_8019E588(lbl_801E9490);
        return;
    }
    FLD(int, adxt, 0x38) = freq;
}

extern "C" int ADXT_GetOutVol(void* adxt) {
    if (adxt == 0) {
        fn_8019E588(lbl_801E94BC);
        return 0;
    }
    return FLD(short, adxt, 0x40);
}

extern "C" void ADXT_SetOutVol(void* adxt, int vol) {
    if (adxt == 0) {
        fn_8019E588(lbl_801E94E8);
        return;
    }
    FLD(short, adxt, 0x40) = vol;
    short v = fn_80198580(FLD(void*, adxt, 0x4));
    fn_801A5EFC(FLD(void*, adxt, 0xC), FLD(short, adxt, 0x40) + v);
}

extern "C" int ADXT_GetOutPan(void* adxt, int ch) {
    if (adxt == 0) {
        fn_8019E588(lbl_801E9574);
        return 0;
    }
    return FLD(short, adxt, 0x42 + ch * 2);
}
