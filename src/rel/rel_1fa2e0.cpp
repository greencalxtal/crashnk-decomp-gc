// REL unit .text 0x1FA2E0..0x1FA4A4 (452 B, four functions).
//
// fn_1_1FA2E0 (0xB4): virtual-dispatch method. Unless the byte at +0x54 is
//     set, it calls vtable slots 0x9C, 0x98 (keeps the result) and 0x64 on
//     self; then it always calls slot 0xA0 with the arg and the global
//     g_5A1E4. Retail returns r31: that is the slot-0x98 result on the
//     first path, and on the +0x54-set path it is whatever the caller left
//     in r31 (an uninitialised read in the C sense, kept on purpose so the
//     register allocation stays the same).
// fn_1_1FA394 (0x50): if g_5A1E8 == 1 return 0; else return
//     self2->vt[0x94](self2, self1) with the two arguments swapped.
// fn_1_1FA3E4 (0x7C): one-shot setup. Gets an object from fn_80100948(0),
//     registers fn_1_1FA394 with fn_801361BC, calls fn_8004E1C0, stores
//     fn_800A22E0()'s result in g_5A1E4, then drops one reference on the
//     object from fn_80100948 (word +4, low 23 bits zero frees it through
//     fn_800590E4).
// fn_1_1FA460 (0x44): drops one reference on g_5A1E4 (word +4) and frees it
//     through fn_800590E4 when the low 23 bits reach zero. Byte-exact.
//
// fn_1_1FA2E0, fn_1_1FA394 and fn_1_1FA3E4 are EQUIVALENT, not matching: same
// calls, constants and flag tests as retail, but MWCC picks other registers
// and instruction order (rows in docs/EQUIVALENT.md).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef void* (*FnThis)(void* self);
typedef void* (*FnThisArg)(void* self, void* arg);
typedef void* (*FnThisArgArg)(void* self, void* arg, void* g);
typedef void* (*FnThisU2)(void* self, unsigned a, unsigned b);

struct Obj1FA2E0 {
    void** vt;               // 0x00
    unsigned char pad4[0x54 - 4];
    unsigned char f54;       // 0x54
};

extern "C" {
    extern void* lbl_1_bss_5A1E4;        // current ref-counted object
    extern unsigned char lbl_1_bss_5A1E8; // one-byte flag
    extern unsigned int lbl_1_bss_59E04;  // word passed to fn_801361BC
    void* fn_80100948(unsigned int a);
    void fn_801361BC(void* obj, unsigned int v, void* fn);
    void* fn_8004E1C0(void);
    void* fn_800A22E0(void* pool);
    void fn_800590E4(void* obj);
    void* fn_1_1FA394(void* a, void* b);
}

extern "C" void* fn_1_1FA2E0(Obj1FA2E0* self, void* arg) {
    void* r;
    if (self->f54 == 0) {
        ((FnThis)(*(void***)self)[0x9C / 4])(self);
        r = ((FnThisArg)(*(void***)self)[0x98 / 4])(self, arg);
        ((FnThisU2)(*(void***)self)[0x64 / 4])(self, 0xC, 0);
    }
    ((FnThisArgArg)(*(void***)self)[0xA0 / 4])(self, arg, lbl_1_bss_5A1E4);
    return r;
}

extern "C" void* fn_1_1FA394(void* a, void* b) {
    if (lbl_1_bss_5A1E8 == 1) {
        return 0;
    }
    return ((FnThisArg)(*(void***)b)[0x94 / 4])(b, a);
}

extern "C" void fn_1_1FA3E4(void) {
    void* volatile p = fn_80100948(0);
    fn_801361BC(p, lbl_1_bss_59E04, (void*)fn_1_1FA394);
    lbl_1_bss_5A1E4 = fn_800A22E0(fn_8004E1C0());
    if (p != 0) {
        unsigned int* rc = (unsigned int*)((char*)p + 4);
        *rc = *rc - 1;
        if ((*rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1FA460(void) {
    char* p = (char*)lbl_1_bss_5A1E4;
    *(unsigned int*)(p + 4) = *(unsigned int*)(p + 4) - 1;
    if ((*(unsigned int*)(p + 4) & 0x7FFFFF) == 0) {
        fn_800590E4(p);
    }
}
