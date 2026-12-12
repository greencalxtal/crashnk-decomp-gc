// REL unit .text 0x13EF18..0x13F0E8 (inside auto/tu_13e864): synchronous file
// read with a DVD retry loop.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Checks the handle, clamps the request to the bytes left
// (position at +0x38 minus the consumed count at +0x40), starts the transfer
// through fn_1_13E290 and waits on the virtual slot 0x44; while the transfer
// is not done it pokes the drive through fn_1_13BB20 and retries, giving up
// with error 100 after a second failed poll. The virtual table pointer is at
// +4 (the +0 word is compared with the handle). Names are local
// placeholders.

struct VVFile {
    char _00[0x4];
    void** vtable;  // 0x04
    char _08[0x30];
    unsigned int pos38;  // 0x38
    char _3C[4];
    unsigned int pos40;  // 0x40
    char _44[0x38E - 0x44];
    unsigned char flag38E;  // 0x38E
};

extern "C" {
extern void* lbl_1_bss_48BE0;
void fn_1_13BB20(void* handle, int a, int b, int c);
void fn_1_13BC68(VVFile* self, int code);
void fn_1_13E290(VVFile* self, void* buf, unsigned int a5, unsigned int len);
int DVDCheckDisk(void);
unsigned int fn_1_13EF18(VVFile* self, int* handle, unsigned int a5,
                         unsigned int len);
}

extern "C" unsigned int fn_1_13EF18(VVFile* self, int* handle,
                                    unsigned int a5, unsigned int len) {
    if (handle == 0 || a5 == 0 || len == 0 || (VVFile*)*handle != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    unsigned int avail = *(unsigned int*)((char*)handle + 0x38) -
                         *(unsigned int*)((char*)handle + 0x40);
    unsigned int n = len;
    if (avail < n)
        n = avail;
    if (n == 0) {
        fn_1_13BC68(self, 0x67);
        return 0;
    }
    if (self->flag38E) {
        fn_1_13E290(self, handle, a5, n);
        return n;
    }
    fn_1_13E290(self, handle, a5, n);

    int retried = 0;
    for (;;) {
        if (((int (*)(VVFile*, int*))self->vtable[0x44 / 4])(self, handle) == 1) {
            if (retried)
                fn_1_13BB20(lbl_1_bss_48BE0, 2, 3, 0);
            return n;
        }
        if (DVDCheckDisk() == 0) {
            fn_1_13BB20(lbl_1_bss_48BE0, 2, retried ? 2 : 1, 0);
            retried = 1;
        }
        if (((int (*)(VVFile*, int*))self->vtable[0x44 / 4])(self, handle) != 0)
            continue;
        if (retried)
            fn_1_13BB20(lbl_1_bss_48BE0, 2, 3, 0);
        fn_1_13BC68(self, 100);
        return 0;
    }
}
