// cri unit .text 0x801E3D40-0x801E3F28: small mwPly forwarders and the
// decoder idle handshake (fn_801E3E7C).


#pragma optimize_for_size off

typedef int s32;

#define I32AT(p, off) (*(s32*)((char*)(p) + (off)))
#define PTRAT(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
void fn_801DF184(const char* fmt, ...);
void* fn_801E2EA8(void);
void fn_801DF5A4(void* stm, int thr, int ctx);
void fn_801DEF34(void* obj, int thr);  // thr is passed, the callee ignores it
void fn_801D8778(void* dec, int a, int b);
int fn_801D5DB0(void* dec, int v);
void fn_801DEE88(void* obj);
void fn_801DF160(void);
void fn_801DEE84(void);
void fn_801A5CEC(void);

extern char lbl_801EDAAC[];
extern char lbl_801EDADC[];
extern char lbl_801ED958[];

void fn_801E3D40(void* obj, int thr, int ctx);
void fn_801E3D88(void* obj, int a, int b);
void mwPlySetAudioCh(void* obj, int ch);
void* mwPlyGetSfdHn(void* obj);
void fn_801E3E7C(void* obj);
void fn_801E3F20(void* obj, int v);

static inline int mw_valid(void* obj) {
    return obj == 0 ? 0 : I32AT(obj, 4);
}

// fn_801DF5A4 gets the caller's third word as its ctx
void fn_801E3D40(void* obj, int thr, int ctx) {
    fn_801DF5A4(PTRAT(obj, 0x44), thr, ctx);
    fn_801DEF34(obj, thr);
}

void fn_801E3D88(void* obj, int a, int b) {
    fn_801D8778(obj != 0 ? PTRAT(obj, 0x40) : 0, a, b);
}

void mwPlySetAudioCh(void* obj, int ch) {
    if (mw_valid(obj) == 0) {
        fn_801DF184(lbl_801EDAAC);
        return;
    }
    if (fn_801D5DB0(PTRAT(obj, 0x40), ch) != 0) {
        fn_801DF184(lbl_801EDADC);
    }
}

void* mwPlyGetSfdHn(void* obj) {
    if (mw_valid(obj) == 0) {
        fn_801DF184(lbl_801ED958);
        return 0;
    }
    return PTRAT(obj, 0x40);
}

// waits (up to 10 pumps) until the decoder clears the busy word at +0x60
void fn_801E3E7C(void* obj) {
    fn_801DEE88(obj);
    void* ctx = fn_801E2EA8();
    I32AT(obj, 0x5C) = 1;
    I32AT(ctx, 0x24) = 1;
    fn_801DF160();
    ctx = fn_801E2EA8();
    I32AT(obj, 0x5C) = 0;
    I32AT(ctx, 0x24) = 0;
    fn_801DEE84();
    if (I32AT(obj, 0x60) != 1) {
        return;
    }
    for (s32 i = 0; i < 10; i++) {
        ctx = fn_801E2EA8();
        I32AT(obj, 0x5C) = 1;
        I32AT(ctx, 0x24) = 1;
        fn_801A5CEC();
        ctx = fn_801E2EA8();
        I32AT(obj, 0x5C) = 0;
        I32AT(ctx, 0x24) = 0;
        if (I32AT(obj, 0x60) == 0) {
            break;
        }
    }
}

void fn_801E3F20(void* obj, int v) {
    I32AT(obj, 0x64) = v;
}
}
