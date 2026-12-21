// REL unit .text 0x239B44..0x239BF4 (Havok: serialisation).
//
// fn_1_239B44 is the destructor of a serialisable object: install its vtable,
// release the shared global entry (virtual slot +0x08 with flag 1, once) and
// null it, run the base teardown fn_1_23C698(self, 0), then for a positive
// short flag hand the +4 word to the finaliser fn_1_236F64 with 0xD.
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_239b44.s); names are local placeholders.

struct Elem239B44 {
    virtual void release(int one); // +0x08 (first virtual)
};

struct Obj239B44 {
    void* vt;  // 0x00
    void* f4;  // 0x04
};

extern "C" {
extern char lbl_1_data_341E4;
extern Elem239B44* lbl_1_bss_66474;
extern Elem239B44* lbl_1_bss_66478;

void fn_1_23C698(Obj239B44* self, int zero);
void fn_1_236F64(Obj239B44* self, void* p, int n);
}

extern "C" Obj239B44* fn_1_239B44(Obj239B44* self, short flag) {
    if (self != 0) {
        self->vt = &lbl_1_data_341E4;
        if (lbl_1_bss_66474 != lbl_1_bss_66478) {
            Elem239B44* p = lbl_1_bss_66478;
            if (p != 0)
                p->release(1);
            lbl_1_bss_66478 = 0;
        }
        fn_1_23C698(self, 0);
        if (flag > 0)
            fn_1_236F64(self, self->f4, 0xD);
    }
    return self;
}
