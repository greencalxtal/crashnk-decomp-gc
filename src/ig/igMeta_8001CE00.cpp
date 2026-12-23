// Engine unit .text 0x8001CE00..0x8001D238: the engine context initialiser
// (1 function, 0x438 bytes). Runs once from fn_8001CA00 while the context is
// built: it initialises the class-meta singletons, registers them by name,
// fills the context's registry pointers and runs every subsystem's init.
// Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched. The
// call order, the arguments, the string offsets and the fields written are
// from the retail code; register allocation and inlining differ (one
// 0x438-byte straight-line block).

#include "ig/ig_object.h"

// The context while it is being built (only offsets this function touches).
struct CtxInit {
    igU8 _00;
    igU8 _01[3];
    igU32 _04;
    igU32 _08;
    igU8 _0C[0x14 - 0x0C];
    igU8 _14;
    igU8 _15[0x18 - 0x15];
    igU8* _18;
    igU8 _1C[0x24 - 0x1C];
    igU8* _24;
    igU8* _28;
    igU8* _2C;
    igU8 _30[0x390 - 0x30];
    igU32 _390;
};

// The singleton at lbl_802334F8: virtual slots at 8 + 4*n (mwcc layout).
struct EngineSingleton {
#ifdef PORT
    /* mwcc's vptr points at the table start, the host ABI's past two header
     * words: the dummies make the host read slot n at mwcc offset 8 + 4n. */
    virtual void _portHeader0();
    virtual void _portHeader1();
#endif
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void* v18();
};

extern "C" {
// Strings of this init, one blob at lbl_801F0A78; offsets are the retail ones.
extern char lbl_801F0A78[];

// Pointer globals (the code loads the pointer stored at the symbol).
extern EngineSingleton* lbl_802334F8;
extern void* lbl_80233650;
extern void* lbl_80233398;
extern void* lbl_802337FC;
extern void* lbl_802335F8;
extern void* lbl_80233614;
extern void* lbl_80233628;
extern void* lbl_8023362C;
extern void* lbl_80233630;
extern void* lbl_80232A44;
extern void* lbl_80233618;
extern void* lbl_802335FC;
extern void* lbl_802335F0;
extern void* lbl_80233934;
extern igU32 lbl_80233944;

// Class-meta slots (fn_8001CDB4 takes their address).
extern void* lbl_80232A00;
extern void* lbl_80232A40;
extern void* lbl_802339E8;
extern void* lbl_80233D60;
extern void* lbl_80233390;
extern void* lbl_80233D30;
extern void* lbl_80233D48;
extern void* lbl_80233940;
extern void* lbl_80233930;
extern void* lbl_80232C80;
extern void* lbl_802335B0;
extern void* lbl_80233ADC;
extern void* lbl_80233850;

void fn_8006F920();
void* fn_80006E4C(igU32 size);
void* fn_8004FB34(void* p);
void* fn_800575B0(int arg);
void fn_800564E0(void* meta, const char* name);
void fn_8001CDB4(void* slot, const char* name);
void fn_80058D94();
void* fn_800463D4(void* arg);
igU32 fn_8004B34C(void* p);
void fn_80045F98(void* p, igU32 n);
void fn_80046340(void* registry, void* value);
void fn_80058CAC();
void fn_80055B94();
void fn_8001F558();
void fn_80021798();
void fn_80066B8C();
void fn_80072FC8();
void fn_80045CE0();
void fn_80071C74();
void fn_80072624();
void fn_80061558();
void fn_80060C3C();
void fn_800320B0();
void fn_80053D98();
void fn_8006A1CC();
void fn_8005DE90();
void fn_8002153C(void* p, int arg);
void fn_800577A8();
void fn_80046578();
void fn_80052610();
void fn_80054760();
void fn_8004ACDC();
void fn_8001C550();
void fn_800245C8();
void fn_800264EC();
void fn_80027358();
void fn_8006D344();
void fn_8006E5C4();
void fn_80020174();
void fn_80020CA8();
void fn_8003AC20();
void fn_800479E0();
void fn_800373E4();
void fn_8003A334();
void fn_800483D4();
void fn_80071258();
}

// u32/u16/u8 field access on opaque pointers, by retail offset.
static inline igU32& fld32(void* p, igU32 off) { return *(igU32*)((char*)p + off); }
static inline igU16& fld16(void* p, igU32 off) { return *(igU16*)((char*)p + off); }
static inline igU8& fld8(void* p, igU32 off) { return *(igU8*)((char*)p + off); }

extern "C" void fn_8001CE00(void* ctxRaw) {
    CtxInit* ctx = (CtxInit*)ctxRaw;
    char* str = lbl_801F0A78;

    fld8(ctx, 0x14) = 1;
    fn_8006F920();
    ctx->_390 = 0;
    if (lbl_802334F8 == 0) {
        void* p = fn_80006E4C(0x140);
        if (p)
            p = fn_8004FB34(p);
        lbl_802334F8 = (EngineSingleton*)p;
    }
    lbl_802334F8->v7();

    lbl_80233650 = fn_800575B0(0);
    fn_800564E0(lbl_80233650, str + 0x160);
    lbl_80233398 = fn_800575B0(0);
    fn_800564E0(lbl_80233398, str + 0x170);
    lbl_802337FC = fn_800575B0(0);
    fn_800564E0(lbl_802337FC, str + 0x188);
    lbl_802335F8 = fn_800575B0(0);
    fn_800564E0(lbl_802335F8, str + 0x194);

    fn_8001CDB4(&lbl_80232A00, str + 0x1A0);
    fn_8001CDB4(&lbl_80232A40, str + 0x1B0);
    fn_8001CDB4(&lbl_802339E8, str + 0x1C0);
    fn_8001CDB4(&lbl_80233D60, str + 0x1D4);
    fn_8001CDB4(&lbl_80233390, str + 0x1F0);
    fn_8001CDB4(&lbl_80233D30, str + 0x200);
    fn_8001CDB4(&lbl_80233D48, str + 0x218);
    fn_8001CDB4(&lbl_80233940, str + 0x230);
    fn_8001CDB4(&lbl_80233930, str + 0x240);
    fn_8001CDB4(&lbl_80232C80, str + 0x254);
    fn_8001CDB4(&lbl_802335B0, str + 0x264);
    fn_8001CDB4(&lbl_80233ADC, str + 0x27C);
    fn_8001CDB4(&lbl_80233850, str + 0x290);

    fn_80058D94();
    fld32(lbl_80233398, 0x38) = (igU32)lbl_802337FC;

    ctx->_18 = (igU8*)fn_800463D4(0);
    if (ctx->_18) {
        void* sub = *(void**)(ctx->_18 + 8);
        igU32 n = sub ? fn_8004B34C(sub) >> 2 : 0;
        if (n <= 1024)
            fn_80045F98(ctx->_18, 1024);
    }
    ctx->_24 = (igU8*)fn_800463D4(0);
    ctx->_28 = (igU8*)fn_800463D4(0);
    ctx->_2C = (igU8*)fn_800463D4(0);
    fn_80046340(ctx->_18, lbl_802337FC);
    fn_80046340(ctx->_18, lbl_80233650);
    fn_80046340(ctx->_18, lbl_802335F8);
    lbl_802335F0 = fn_800463D4(0);
    fn_80058CAC();
    fn_80055B94();
    fn_8001F558();
    fn_80021798();
    fn_80066B8C();
    fn_80072FC8();
    fn_80045CE0();
    fn_80071C74();
    fn_80072624();
    fn_80061558();
    fn_80060C3C();
    fn_800320B0();
    fn_80053D98();
    fn_8006A1CC();
    fn_8005DE90();

    fld8(lbl_80233614, 0x28) = 1;
    fn_8002153C(lbl_80233628, 1);
    fn_8002153C(lbl_8023362C, 0);
    fn_8002153C(lbl_80233630, 0);
    fn_800577A8();
    fn_80046578();
    fn_80052610();
    if (lbl_80232A44 == 0)
        fn_80021798();
    fld32(lbl_80233618, 0x3C) = (igU32)lbl_80232A44;
    void* r = ((EngineSingleton*)lbl_802335FC)->v18();
    fld16(lbl_802335FC, 0x10) = *(igS16*)((char*)r + 0x12);
    ctx->_00 = 1;
    ctx->_04 = fld32(ctx->_18, 0x0C);
    ctx->_08 = fld32(lbl_802335F0, 0x0C);

    fn_80054760();
    fn_8004ACDC();
    fn_8001C550();
    fn_800245C8();
    fn_800264EC();
    fn_80027358();
    fn_8006D344();
    fn_8006E5C4();
    fn_80020174();
    fn_80020CA8();
    fn_8003AC20();
    fn_800479E0();
    fn_800373E4();
    fn_8003A334();
    fn_800483D4();
    fn_80071258();

    if (lbl_80233934 == 0)
        fn_80060C3C();
    lbl_80233944 = (igU32)lbl_80233934;
    lbl_802334F8->v8();
}
