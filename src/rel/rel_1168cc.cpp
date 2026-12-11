// REL unit .text 0x1168CC..0x1169C0 (inside auto/tu_116830): deleting
// destructor: tears down the two subobjects at +0x778 and +0x694, releases the
// handles at +0xC, +8 and +4, then deletes self when flag > 0.

extern "C" {
void fn_1_115E80(char*, int);
void fn_1_116348(char*, int);
void fn_800590E4(void*);
void fn_80006E00(void*);

static void release_handle(char* self, int off) {
    char* o = *(char**)(self + off);
    if (o != 0) {
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((c & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

char* fn_1_1168CC(char* self, short flag) {
    if (self != 0) {
        fn_1_115E80(self + 0x778, -1);
        fn_1_116348(self + 0x694, -1);
        release_handle(self, 0xC);
        release_handle(self, 8);
        release_handle(self, 4);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
}
