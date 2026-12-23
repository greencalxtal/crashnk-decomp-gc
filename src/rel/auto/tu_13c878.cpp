// REL unit .text 0x13C878..0x13C9E4 (carved from auto/tu_13c44c).
//
// fn_1_13C878: rewrites path separators ('/' and '\\') in place to the
// separator stored at self+0x38C. fn_1_13C8AC: stream step driver, calls the
// object's virtual slots 0x18 and 0x88 and the state setter fn_1_13C9E4 with
// the state word at +0x390 of the inner object.
//
// Offsets and call targets are traced from the retail disassembly. Names are
// local placeholders.

// shortcut: vtable slot read through the +4 pointer like the rest of the REL, no type checks
#define REL_SLOT(obj, T, off) ((T)((*(void***)((char*)(obj) + 4))[(off) / 4]))

typedef int (*Fn_pvii)(void*, void*, int, int);
typedef int (*Fn_p)(void*);

extern "C" void fn_1_13C9E4(void* self, int a, int b, int c);

extern "C" void fn_1_13C878(char* self, char* p) {
    for (; *p != 0; p++) {
        if (*p == '\\' || *p == '/') {
            *p = *(self + 0x38C);
        }
    }
}

extern "C" int fn_1_13C8AC(void** self, int a, int b) {
    void* impl = *self;
    if (impl == 0) {
        return 0;
    }
    *(int*)((char*)impl + 0x390) = 0;
    int rc = REL_SLOT(impl, Fn_pvii, 0x18)(impl, self, a, b);
    int st = *(int*)((char*)*self + 0x390);
    if (st == 0 || st == 0x67) {
        return rc;
    }
    fn_1_13C9E4(self, 2, 1, 0);
    goto check;
body:
    fn_1_13C9E4(self, 2, 2, 0);
    impl = *self;
    *(int*)((char*)impl + 0x390) = 0;
    REL_SLOT(impl, Fn_p, 0x88)(impl);
    impl = *self;
    rc = REL_SLOT(impl, Fn_pvii, 0x18)(impl, self, a, b);
check:
    st = *(int*)((char*)*self + 0x390);
    if (st != 0 && st != 0x67) {
        goto body;
    }
    fn_1_13C9E4(self, 2, 3, 0);
    return rc;
}
