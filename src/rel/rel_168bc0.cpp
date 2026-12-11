// REL unit .text 0x168BC0..0x168DAC (auto/tu_168bc0): deleting destructor of a
// list-owning object, and the per-frame helpers that dispatch through its
// vtable slot 0x24 and feed a timestamp delta into the list visitor.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// fn_1_168BC0 stores vtable lbl_1_data_1E128 at +4, releases the reference at
// +0x30 twice around a clear (the second release sees the cleared pointer),
// destroys the list at +0x10 through fn_1_16887C and deletes itself when the
// flag is positive. fn_1_168C8C/CF4 call the +0x24 slot with the timestamp
// delta (or the argument), add the result to +0xC and visit the list.
// fn_1_168D64 divides the 64-bit clock from fn_1_4C3F8 by 1000000, stores the
// low word at +0x2C and returns the difference to the previous stamp.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_1E128[];
void fn_1_16887C(void* self, int flags);
void fn_1_1689A0(void* self, int arg);
void fn_80006E00(void* p);
void fn_800590E4(void* p);
long long fn_1_4C3F8(void);
int fn_1_168D64(char* self);
}

struct Ref {
    void* p;    // 0x00
};

static inline void release(Ref* r) {
    if (r != 0) {
        void* q = r->p;
        if (q != 0) {
            *(int*)((char*)q + 4) = *(int*)((char*)q + 4) - 1;
            if ((*(unsigned*)((char*)q + 4) & 0x7FFFFF) == 0) {
                fn_800590E4(q);
            }
        }
    }
}

typedef int (*Slot24)(void*, int);

extern "C" void* fn_1_168BC0(void* self, short flags) {
    if (self != 0) {
        char* p = (char*)self;
        *(void**)(p + 4) = lbl_1_data_1E128;
        release((Ref*)(p + 0x30));
        *(void**)(p + 0x30) = 0;
        release((Ref*)(p + 0x30));
        fn_1_16887C(self, 0);
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_168C8C(char* self) {
    int r = ((Slot24)(*(void***)(self + 4))[0x24 / 4])(self, fn_1_168D64(self));
    *(int*)(self + 8) = r;
    *(int*)(self + 0xC) += r;
    fn_1_1689A0(self, *(int*)(self + 8));
}

extern "C" void fn_1_168CF4(char* self, int arg) {
    fn_1_168D64(self);
    int r = ((Slot24)(*(void***)(self + 4))[0x24 / 4])(self, arg);
    *(int*)(self + 8) = r;
    *(int*)(self + 0xC) += r;
    fn_1_1689A0(self, *(int*)(self + 8));
}

extern "C" int fn_1_168D64(char* self) {
    int now = (int)(fn_1_4C3F8() / 1000000);
    int old = *(int*)(self + 0x2C);
    *(int*)(self + 0x2C) = now;
    return now - old;
}
