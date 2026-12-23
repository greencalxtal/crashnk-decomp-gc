// REL unit .text 0x1E09A0..0x1E0ACC: same shape as fn_1_1E03A8 with the second
// render-state slot (lbl_1_bss_55130 / lbl_1_bss_55518, callback fn_1_1E090C). Equivalent, not matched.

typedef unsigned long u32;

// Release of an intrusive refcount at +4 (frees at zero, low 9 bits).
#define RC_RELEASE(p) do { void* _p = (p); if (_p) { \
    u32 _n = *(u32*)((char*)_p + 4) - 1; *(u32*)((char*)_p + 4) = _n; \
    if ((_n & 0x1FF) == 0) fn_800590E4(_p); } } while (0)

extern "C" {
void* fn_8004E1C0(void);
void* fn_80100948(void* v);
void fn_1_1DF1AC(void);
void fn_801361BC(void* a, void* b, void* c);
void* fn_800924F0(void* pool);
void fn_1_1E090C(void);
void fn_800590E4(void* p);
extern void* lbl_1_bss_55130;
extern void* lbl_1_bss_55518;
}

extern "C" void fn_1_1E09A0(void) {
    void* tmp = fn_80100948(fn_8004E1C0());
    void* r31 = tmp;
    if (lbl_1_bss_55130 == 0 || !(*(u32*)((char*)lbl_1_bss_55130 + 0x24) & 4)) {
        fn_1_1DF1AC();
    }
    fn_801361BC(r31, lbl_1_bss_55130, (void*)fn_1_1E090C);
    RC_RELEASE(tmp);

    r31 = fn_8004E1C0();
    RC_RELEASE(lbl_1_bss_55518);
    lbl_1_bss_55518 = fn_800924F0(r31);

    void** vt = *(void***)lbl_1_bss_55518;
    ((void (*)(void*, int))vt[0x74 / 4])(lbl_1_bss_55518, 0);
}
