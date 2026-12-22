// REL unit .text 0x7B6C..0x7C70 (tu_007b6c).
//
// fn_1_7B6C(unused, a): the request-side setup for one loader step. The first
// argument (r3) is overwritten before it is read and is not used. The request
// object's field +0x50 is the working entry; the function swaps the
// global slot lbl_802334E4 to the manager at lbl_1_bss_730+0x80 for the
// duration of the call, allocates two blocks (sizes 0x28 and 0x134), runs the
// setup helper fn_1_2397AC on them, stores the result back into +0x50, calls
// vtable +0xE4 of the manager on the old entry, and restores the slot.
//
// Every call argument, vtable offset and field offset follows the retail asm
// (build/GCNE7D/main_rel/asm/auto/tu_007b6c.s). The two unconditional
// "size" stores before the NULL tests are kept: retail performs them before
// the branch, so a NULL allocation faults there as well.
//
// Not byte-matched: MWCC swaps the registers of the request pointer (a in r28,
// the result in r29; retail a=r29, result=r28) and loads the vtable through
// r5 instead of r12. The 24-byte block buf[6] reproduces the retail frame (0x30).

typedef unsigned int u32;

extern "C" {
extern void* lbl_1_bss_730;
extern void* lbl_802334E4;
extern char lbl_1_data_1A60[];

void* fn_1_236D64(u32, int);
void fn_1_237544(void*, int, void*);
void fn_1_238EC8(void*, void*, void*, int);
void* fn_1_2397AC(void*, void*, void*, int, int);
void* fn_1_2556C8(void*);
}

extern "C" void fn_1_7B6C(void* unused, void* a) {
    (void)unused;
    void* req = *(void**)((char*)a + 0x50);
    void* saved = lbl_802334E4;
    lbl_802334E4 = *(void**)((char*)lbl_1_bss_730 + 0x80);

    void* buf[6];  // 24-byte request block at sp+8; word 0 is the first field
    fn_1_238EC8(buf, (char*)req + 4, *(void**)req, 0);

    void* node = fn_1_236D64(0x28, 0xD);
    *(u32*)((char*)node + 4) = 0x28;
    if (node != 0) {
        void* ext = fn_1_236D64(0x134, 0x1A);
        *(u32*)((char*)ext + 4) = 0x134;
        if (ext != 0) {
            ext = fn_1_2556C8(ext);
        }
        node = fn_1_2397AC(node, ext, buf, 1, 0x11C1);
    }
    *(void**)((char*)a + 0x50) = node;

    void* mgr = *(void**)((char*)lbl_1_bss_730 + 0x80);
    void** mgr_vt = *(void***)mgr;
    ((void (*)(void*, void*))mgr_vt[0xE4 / 4])(mgr, req);

    lbl_802334E4 = saved;
    buf[0] = lbl_1_data_1A60;
    fn_1_237544(buf, 0, &lbl_802334E4);
}
