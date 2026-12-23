// REL unit .text 0x1F280C..0x1F291C: load, release and setter of the shared
// reference counted object at lbl_1_bss_59824. Names are local placeholders.
typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    void** vt;
    u32 rc;
    u8 pad8[0x30 - 8];
    int count;  // 0x30
};

struct Request {
    u8 flag;
    u8 pad1[3];
    u8 name[1];  // 0x04
};

struct Owner {
    u8 pad0[0x10];
    int f10;
};

extern "C" {
void fn_800590E4(void* p);
Obj* fn_1_1F0698(void* self);
void fn_1_1F13BC(Obj* obj, const u8* name);
extern u8 lbl_1_bss_59820;
extern Obj* lbl_1_bss_59824;
extern Owner* lbl_1_bss_58FB8;
int fn_1_1F28EC(int n);

int fn_1_1F280C(void* self, const Request* req) {
    if (req->flag != 0) {
        Owner* owner = lbl_1_bss_58FB8;
        lbl_1_bss_59824 = fn_1_1F0698(self);
        fn_1_1F13BC(lbl_1_bss_59824, req->name);
        fn_1_1F28EC(owner->f10);
    }
    lbl_1_bss_59820 = 1;
    return 1;
}

int fn_1_1F2880() {
    Obj* o = lbl_1_bss_59824;
    if (o) {
        o->rc--;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
    lbl_1_bss_59824 = 0;
    lbl_1_bss_59820 = 0;
    return 1;
}

int fn_1_1F28EC(int n) {
    if (lbl_1_bss_59824) lbl_1_bss_59824->count = n > 0 ? n : 1;
    return 1;
}
}
