// main_rel unit .text 0xCC634-0xCCACC
// Tears down the ten pointer slots of a weapon/item object (self+0x20..0x38 and +0x40..0x48):
// each slot points to a record whose first word is an object holding two refcounted
// resources at +0xcc and +0xd0. Both resources are released, then the slot is handed
// to fn_1_69010 with the global pool and cleared. The retail flag test on self->+8->+0x38
// selects two identical copies of this body, so it is dropped here (only a null-deref
// check would differ).

extern "C" void fn_800590E4(void* p);
extern "C" void fn_1_69010(void* pool, void* p);
extern "C" void* lbl_1_bss_16CB0;

static void drop_res(char* obj, unsigned long off) {
    char* r = *(char**)(obj + off);
    if (r) {
        *(unsigned long*)(r + 4) = *(unsigned long*)(r + 4) - 1;
        if ((*(unsigned long*)(r + 4) & 0x7fffff) == 0) {
            fn_800590E4(r);
        }
    }
    *(void**)(obj + off) = 0;
}

#define RELEASE_BODY(self, off, slot)            \
    {                                            \
        char* obj_ = *(char**)(slot);            \
        drop_res(obj_, 0xcc);                    \
        drop_res(obj_, 0xd0);                    \
        fn_1_69010(lbl_1_bss_16CB0, (slot));     \
        *(void**)((self) + (off)) = 0;           \
    }

static void release_slot(char* self, unsigned long off) {
    char* slot = *(char**)(self + off);
    if (!slot) {
        return;
    }
    if (((unsigned char*)*(void**)(self + 8))[0x38]) {
        RELEASE_BODY(self, off, slot)
    } else {
        RELEASE_BODY(self, off, slot)
    }
}

extern "C" void fn_1_CC634(void* self) {
    char* s = (char*)self;
    unsigned long i;
    for (i = 0; i < 3; i++) {
        release_slot(s, 0x40 + i * 4);
    }
    release_slot(s, 0x20);
    release_slot(s, 0x24);
    for (i = 0; i < 5; i++) {
        release_slot(s, 0x28 + i * 4);
    }
}
