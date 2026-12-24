// CRI SJ memory stream create/destroy and library init
// (.text 0x801AA4C8..0x801AA6CC).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#pragma auto_inline off  // retail calls these, it does not inline them

extern "C" {
void* memset(void* p, int v, unsigned long n);
void fn_801AA6CC(void* obj, int code);
extern char lbl_8022D4C0[];
extern const char lbl_801EAE18[];
extern int lbl_80271088;
extern char lbl_8027108C[];
}

struct SjMem {  // 0x24
    void* vt;       // +0x0
    int used;       // +0x4
    const void* uuid;  // +0x8
    int num;        // +0xC
    int pos;        // +0x10
    char* buf;      // +0x14
    int size;       // +0x18
    void (*err)(void* obj, int code);  // +0x1C
    void* errobj;   // +0x20
};

extern "C" void fn_801AA4C8(SjMem* h) {
    if (h) {
        memset(h, 0, 0x24);
        h->used = 0;
    }
}

extern "C" SjMem* fn_801AA508(char* buf, int size) {
    int i;
    for (i = 0; i < 32; i++) {
        if (((SjMem*)lbl_8027108C)[i].used == 0)
            break;
    }
    if (i == 32)
        return 0;
    SjMem* h = &((SjMem*)lbl_8027108C)[i];
    h->used = 1;
    h->vt = lbl_8022D4C0;
    h->buf = buf;
    h->size = size;
    h->uuid = lbl_801EAE18;
    h->err = fn_801AA6CC;
    h->errobj = h;
    h->num = h->size;
    h->pos = 0;
    return h;
}

extern "C" void fn_801AA630(void) {
    if (--lbl_80271088 == 0)
        memset(lbl_8027108C, 0, 0x480);
}

extern "C" void fn_801AA678(void) {
    if (lbl_80271088 == 0)
        memset(lbl_8027108C, 0, 0x480);
    lbl_80271088++;
}
