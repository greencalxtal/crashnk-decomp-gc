// REL unit .text 0xFC8C..0xFE58 (inside auto/tu_00fc8c): initialises the boot
// renderer: allocates the 0x164-byte object, builds the +0xC handle, sizes the
// buffers from its four metrics, resolves the display object and stores the
// frame stamp at lbl_1_bss_4608.

extern "C" {
extern char lbl_1_data_2174;
extern void* lbl_1_bss_730;
extern void* lbl_80233850;
extern void* lbl_1_bss_4608;
void* fn_1_AC6BC(void*);
void fn_800590E4(void*);
int fn_1_ACFB4(void*);
int fn_1_ACFBC(void*);
int fn_1_ACFC4(void*);
int fn_1_ACFCC(void*);
void fn_1_1E7CD8(int, int);
void* fn_80056688(void*, void*);
unsigned char fn_8005A5AC(void*, void*);
void* fn_1_1E9C8C(void*);
void* fn_1_1E97C8(void*);
void fn_8005D484(void*, void*, void*);
void fn_1_ACF34(void*);
void fn_1_AD1B4(void*);

void fn_1_FC8C(char* self) {
    *(void**)(self + 4) = 0;
    void* p = (*(void* (**)(void*, int))(*(char**)*(void**)self + 0x1C))(*(void**)self, 0x164);
    if (p != 0)
        p = fn_1_AC6BC(p);
    *(void**)(self + 8) = p;

    void* q = *(void**)(*(char**)(self + 8) + 4);
    char* r = (char*)(*(void* (**)(void*))(*(char**)q + 0x8C))(q);
    if (r != 0)
        *(int*)(r + 4) = *(int*)(r + 4) + 1;

    char* old = *(char**)(self + 0xC);
    if (old != 0) {
        int c = *(int*)(old + 4) - 1;
        *(int*)(old + 4) = c;
        if ((c & 0x7FFFFF) == 0)
            fn_800590E4(old);
    }
    *(void**)(self + 0xC) = r;

    *(int*)(self + 0x34) = fn_1_ACFB4(*(void**)(self + 8));
    *(int*)(self + 0x38) = fn_1_ACFBC(*(void**)(self + 8));
    int t = *(int*)(self + 0x38) * fn_1_ACFC4(*(void**)(self + 8));
    int u = *(int*)(self + 0x34) * fn_1_ACFCC(*(void**)(self + 8));
    fn_1_1E7CD8(u, t);

    void* g = *(void**)((char*)lbl_1_bss_730 + 0x7C);
    void* obj = *(void**)(self + 8);
    void* inner = *(void**)obj;
    void* vr = (*(void* (**)(void*))(*(char**)inner + 0x4C))(inner);
    void* m = fn_80056688(vr, &lbl_1_data_2174);
    void* keep = 0;
    if (m != 0 && fn_8005A5AC(m, *(void**)&lbl_80233850) != 0)
        keep = m;
    void* stamp = fn_1_1E9C8C(g);
    fn_8005D484(keep, *(void**)obj, stamp);
    lbl_1_bss_4608 = fn_1_1E97C8(g);
    fn_1_ACF34(*(void**)(self + 8));
    fn_1_AD1B4(*(void**)(self + 8));
    *(int*)(self + 0x18) = -1;
    *(int*)(self + 0x14) = -1;
    if (stamp != 0) {
        char* o = (char*)stamp;
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((c & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}
}
