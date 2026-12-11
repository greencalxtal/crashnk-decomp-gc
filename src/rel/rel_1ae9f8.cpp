// REL unit .text 0x1AE9F8..0x1AED28 (tail of auto/tu_1ae204): deleting
// destructor of an object holding nine 12-byte intrusive-pointer members.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Members at +0x60, +0x54, +0x48, +0x3C, +0x30, +0x24, +0x18, +0xC and +0 are
// destroyed high to low: the member vtable becomes lbl_1_data_24C0C, its +8
// handle is released (fn_1_1A12E4(h, -1), fn_1_1B8E20(h)) and cleared, then the
// vtable becomes lbl_1_data_24810. +0x6C gets -0x7BA and +0x70 the rodata
// float. A positive delete flag ends in fn_80006E00(self) (operator delete);
// the function returns self.

typedef unsigned int u32;

extern "C" {
void fn_1_1A12E4(void* h, int arg);
void fn_1_1B8E20(void* p);
void fn_80006E00(void* p);
extern char lbl_1_data_24C0C;
extern char lbl_1_data_24810;
extern float lbl_1_rodata_17098;
}

struct Member {
    void* vt;      // 0x0
    u32 pad;       // 0x4
    void* handle;  // 0x8
};

struct Big {
    Member m0;   // 0x00
    char pad04[4];
    Member mC;   // 0x0C
    Member m18;  // 0x18
    Member m24;  // 0x24
    Member m30;  // 0x30
    Member m3C;  // 0x3C
    Member m48;  // 0x48
    Member m54;  // 0x54
    Member m60;  // 0x60
    int f6C;     // 0x6C
    float f70;   // 0x70
};

static void destroy_member(Member* m) {
    m->vt = &lbl_1_data_24C0C;
    if (m->handle) {
        fn_1_1A12E4(m->handle, -1);
        fn_1_1B8E20(m->handle);
        m->handle = 0;
    }
    m->vt = &lbl_1_data_24810;
}

extern "C" Big* fn_1_1AE9F8(Big* self, short flag) {
    if (self) {
        self->f70 = lbl_1_rodata_17098;
        self->f6C = -0x7BA;
        destroy_member(&self->m60);
        destroy_member(&self->m54);
        destroy_member(&self->m48);
        destroy_member(&self->m3C);
        destroy_member(&self->m30);
        destroy_member(&self->m24);
        destroy_member(&self->m18);
        destroy_member(&self->mC);
        destroy_member(&self->m0);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
