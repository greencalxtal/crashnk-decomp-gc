// CRI ADXT (ADX transfer handle): pan step, stream stat update and the trap entry
// (.text 0x801A4C94..0x801A50C8). Field offsets are the retail ones.

#pragma optimize_for_size off

#define ADXT_NONE (-0x80)  // channel value the handle reports when unset
#define VFN(obj, off) (((void**)(*(void***)(obj)))[(off) / 4])

// ADXT object: handle at +0x4, stream at +0x8, c object at +0xC, vtable object at +0x14
struct AdxtObj {
    char pad0[2];
    char kind;   // 0x02: 2 = run the vtable step after the trap
    char pad1[1];
    void* handle;       // 0x04
    void* stm;          // 0x08: ADX stream slot
    void* cobj;         // 0x0C
    char pad2[4];       // 0x10
    void* obj;          // 0x14: reader object (vtable)
    char pad3[0x2A];    // 0x18..0x41
    short s42;          // 0x42: channel 0 pan
    short s44;          // 0x44: channel 1 pan
    char pad4[6];       // 0x46..0x4B
    int cnt;            // 0x4C: trap counter
    int lim;            // 0x50
    char pad5[0x18];    // 0x54..0x6B
    char flag;   // 0x6C
    char pad6[0x23];    // 0x6D..0x8F
    int diff;           // 0x90
};

extern "C" {
short fn_80198510(void* h, int ch);
int fn_80198710(void* h);
int fn_80198628(void* h);
int fn_8019865C(void* h);
int fn_80198604(void* h);
void fn_8019878C(void* h, int v);
void fn_8019877C(void* h, int v);
void fn_801987A0(void* h, int v);
void fn_80198784(void* h, int v);
void fn_801984C0(void* h);
void fn_8019E588(const char* msg);
void fn_801A1CEC(void* stm, int arg);
void fn_801A2004(void* stm, int ofs);
void fn_801A5EDC(void* c, int a, int b);
extern char lbl_801E97C4[];

// sets channel ch from the two values a (handle) and b (object); `none` when both are unset
static void setPan(void* c, int ch, int a, int b, int none) {
    if (a == ADXT_NONE && b == ADXT_NONE)
        fn_801A5EDC(c, ch, none);
    else if (a != ADXT_NONE && b == ADXT_NONE)
        fn_801A5EDC(c, ch, a);
    else if (a == ADXT_NONE)
        fn_801A5EDC(c, ch, b);
    else
        fn_801A5EDC(c, ch, a + b);
}

// pan step: mode 1 sets one pan from both channels, otherwise each channel gets its own
void fn_801A4C94(AdxtObj* p) {
    void* h = p->handle;
    int mode = fn_80198710(h);
    int t[2];
    for (int ch = 0; ch < 2; ch++)
        t[ch] = fn_80198510(h, ch);
    if (mode == 1) {
        setPan(p->cobj, 0, p->s42, t[0], 0);
        return;
    }
    setPan(p->cobj, 0, p->s42, t[0], -0xf);
    setPan(p->cobj, 1, p->s44, t[1], 0xf);
}

// stat update: divides the handle value by 2048 into the stream, or resets it
void fn_801A4EBC(AdxtObj* p) {
    if (p->stm == 0)
        return;
    if (p->handle == 0)
        return;
    int v = fn_80198628(p->handle);
    if (p->flag == 0) {
        fn_8019878C(p->handle, -1);
        fn_801A1CEC(p->stm, 0x7FFFFFFF);
    } else {
        fn_801A2004(p->stm, v / 2048);
    }
}

// trap: runs with the ADXT object as ctx, updates the pan and the counter
void adxt_trap_entry(AdxtObj* p) {
    void* h = p->handle;
    void* obj = p->obj;
    int a = fn_8019865C(h);
    int b = fn_80198628(h);
    int c = fn_80198604(h);
    if (p->stm == 0 && p->flag == 0) {
        fn_8019878C(p->handle, -1);
        return;
    }
    int t[2];
    ((void (*)(void*, int, int, int*))VFN(obj, 0x18))(obj, 1, p->lim, t);
    if (t[1] < p->lim)
        fn_8019E588(lbl_801E97C4);
    ((void (*)(void*, int, int*))VFN(obj, 0x20))(obj, 0, t);
    fn_80198784(h, 0);
    int d = c - a;
    p->diff = d;
    fn_8019878C(h, d);
    fn_8019877C(h, b);
    fn_801987A0(h, a);
    if (p->kind == 2) {
        ((void (*)(void*))VFN(obj, 0x14))(obj);
        ((void (*)(void*, int, int, int*))VFN(obj, 0x18))(obj, 1, b, t);
        ((void (*)(void*, int, int*))VFN(obj, 0x20))(obj, 0, t);
    }
    fn_801984C0(h);
    p->cnt++;
}
}
