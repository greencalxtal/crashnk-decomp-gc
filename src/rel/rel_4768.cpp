// REL unit .text 0x4768..0x4C10 (from tu_004768).
//
// The handle-pool manager: 11 typed handles at +0x58 over the allocator at
// +0x54, and the per-handle "pool" objects created by fn_1_485C.
// fn_1_4768 switches every handle (and the 4 allocator objects) to a mode.
// fn_1_485C creates one pool handle: it names it, allocates its memory (the
// engine heap for entries flagged in lbl_1_data_C40, else the global
// allocator at lbl_1_bss_888) and runs the five setup virtuals.
// fn_1_4A48 destroys one pool handle; fn_1_4BD0 calls one virtual on it and
// fn_1_4B58 tears down the fixed set of indices.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Manager {
    u8 pad00[0x54];
    void* alloc;        // 0x54
    void* handles[11];  // 0x58
    u8 pad84[0xA74 - 0x84];
    u8 mode;            // 0xA74
};

struct Handle {
    void** vt;          // 0x00
    s32 refs;           // 0x04
};

typedef void (*VRet1)(void*, void*, int);
typedef void (*VRet2)(void*, void*, int, int);
typedef void (*VRet5)(void*, void*, int, int, int, int, int);
typedef void (*VThis)(void*);
typedef void* (*VThisRet)(void*);
typedef void* (*VThisArg)(void*, int);

extern "C" {
extern Manager* lbl_1_bss_888;
extern int lbl_1_bss_89C;
extern char* lbl_1_data_60[11];
extern u8 lbl_1_data_C40[11][0x10];
extern char lbl_1_data_D00[];
extern u32 lbl_80297520;
extern u32 lbl_80297524;

void* fn_1_136A10(void*, int);
void* fn_1_23C908(void*);
void fn_1_23D1F4(void*, char*);
void fn_800590E4(void*);
s32 fn_80195358(u32, u32);
int sprintf(char*, const char*, ...);

void fn_1_4BD0(Manager* self, int index);

void fn_1_4768(Manager* self, u8 mode) {
    Handle* global = (Handle*)lbl_1_bss_888;
    u8 ret0[0x10];
    (*(VRet1*)(*(u8**)global + 0x7C))(ret0, global, mode);

    for (int i = 0; i < 11; i++) {
        Handle* h = (Handle*)self->handles[i];
        if (h != 0) {
            u8 ret[0x10];
            (*(VRet1*)(*(u8**)h + 0x7C))(ret, h, mode);
        }
    }

    for (int j = 0; j < 4; j++) {
        void* p = fn_1_136A10(self->alloc, j);
        if (mode != 0)
            (*(VThis*)(*(u8**)p + 0x50))(p);
        else
            (*(VThis*)(*(u8**)p + 0x54))(p);
    }
    self->mode = mode;
}

void fn_1_485C(Manager* self, int index, s32 size, u32 mem) {
    char name[0x118];
    sprintf(name, lbl_1_data_D00, lbl_1_data_60[index], index, lbl_1_bss_89C);

    Handle* h = (Handle*)fn_1_23C908(lbl_1_bss_888);
    self->handles[index] = h;
    fn_1_23D1F4(h, lbl_1_data_60[index]);

    int flag = 0;
    if (mem == 0) {
        if (lbl_1_data_C40[index][1] != 0) {
            u32 bytes = ((u32)size + 0xFFF) & 0xFFFFF000;
            if (bytes > lbl_80297524 || fn_80195358(lbl_80297520, bytes) == 0) {
                mem = 0;
            } else {
                mem = lbl_80297520;
                lbl_80297524 -= bytes;
                lbl_80297520 += bytes;
            }
        } else {
            void* global = lbl_1_bss_888;
            mem = (u32)(*(VThisArg*)(*(u8**)global + 0xB4))(global, size);
            flag = 1;
        }
    }

    {
        u8 ret4[4], ret3[4], ret2[4], ret1[4];
        (*(VRet5*)(*(u8**)h + 0x54))(ret4, h, (int)mem, 0, 0, size, flag);
        (*(VRet2*)(*(u8**)h + 0x98))(ret3, h, 0, size);
        (*(VRet1*)(*(u8**)h + 0x88))(ret2, h, 4);
        (*(VRet1*)(*(u8**)h + 0x7C))(ret1, h, self->mode);
        (*(VThis*)(*(u8**)h + 0x6C))(h);
    }
}

void fn_1_4A48(Manager* self, int index, u8 release) {
    if (lbl_1_data_C40[index][1] != 0) {
        Handle* h = (Handle*)self->handles[index];
        (*(VThis*)(*(u8**)h + 0x70))(h);
        return;
    }

    Handle* h = (Handle*)self->handles[index];
    void* owner = (*(VThisRet*)(*(u8**)h + 0x5C))(h);
    {
        u8 ret[4];
        (*(VRet1*)(*(u8**)h + 0x7C))(ret, h, 0);
    }
    (*(VThis*)(*(u8**)h + 0x74))(h);

    h->refs--;
    if ((h->refs & 0x7FFFFF) == 0)
        fn_800590E4(h);

    self->handles[index] = 0;
    if (release != 0) {
        void* global = lbl_1_bss_888;
        (*(VThisArg*)(*(u8**)global + 0xE4))(global, (int)owner);
    }
}

void fn_1_4B58(Manager* self) {
    fn_1_4BD0(self, 0);
    fn_1_4BD0(self, 2);
    fn_1_4BD0(self, 3);
    fn_1_4BD0(self, 4);
    fn_1_4BD0(self, 6);
    fn_1_4BD0(self, 5);
    fn_1_4BD0(self, 0xA);
}

void fn_1_4BD0(Manager* self, int index) {
    Handle* h = (Handle*)self->handles[index];
    if (h != 0)
        (*(VThis*)(*(u8**)h + 0xA4))(h);
}
} // extern "C"
