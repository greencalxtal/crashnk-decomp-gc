// cri unit .text 0x801DF680-0x801DFADC: the per-frame player update
// (fn_801DF680, fn_801DF80C), vtable forwards (fn_801DF8C4, fn_801DF984),
// the state-word helpers, and the mwPly create / setup entry points.
// Object vtable slots are reached by byte offset (VFN); self fields by I32AT/PTRAT.

#define I32AT(base, off) (*(int*)((char*)(base) + (off)))
#define PTRAT(base, off) (*(void**)((char*)(base) + (off)))
#define VFN(obj, off) (*(void**)(*(char**)(obj) + (off)))

struct Buf {
    char* base;
    int len;
};
struct Span {
    char* ptr;
    int n;
};

extern const char lbl_801ECA00[];
extern const char lbl_801ECA08[];
extern const char lbl_801EC9B8[];
extern const char lbl_801EC9C0[];
extern const char lbl_801ECA10[];
extern const char lbl_801ECB40[];

extern "C" {
void* memcpy(void*, const void*, unsigned long);
void* fn_801AB114(const void* in, const char* name, const char* name2, void* out);
int fn_801DA980(void* self, int slot, int a, int b);
void fn_801AED68(void* p, void* a, int b);
void* fn_801AAE04(void* buf, int size, int xsize);
void fn_801AEE18(void* p, int a, int b);
int fn_801E3D28(void* self);
void fn_801DF184(const char* fmt, ...);
void MWSFCRE_DestroySfd(void* self);
}

// clears the playback words and marks the state as idle (value 1 at 0x100)
static void reset_state(void* self) {
    I32AT(self, 0x104) = 0;
    I32AT(self, 0x108) = 0;
    I32AT(self, 0x100) = 1;
}

// obj->vt[0x24](obj, 1); the player update reads the frame count from it
#pragma dont_inline on
extern "C" void fn_801DF680(void* self) {
    void* obj = PTRAT(self, 0xe8);
    int r = ((int (*)(void*, int))VFN(obj, 0x24))(obj, 1);
    if (r == 0) {
        reset_state(self);
        return;
    }
    Buf in = {(char*)PTRAT(self, 0xec), r};
    Span out;
    if (fn_801AB114(&in, lbl_801ECA00, lbl_801ECA08, &out) == 0) {
        reset_state(self);
        return;
    }
    if (PTRAT(self, 0xf4) != 0) {
        memcpy(PTRAT(self, 0xf4), out.ptr, out.n);
        I32AT(self, 0x104) = (int)PTRAT(self, 0xf4);
        I32AT(self, 0x108) = out.n;
        I32AT(self, 0x100) = 1;
        Span res;
        ((void (*)(void*, int, int, Span*))VFN(obj, 0x18))(obj, 1, 0x7fffffff, &res);
        ((void (*)(void*, int, Span*))VFN(obj, 0x20))(obj, 0, &res);
        ((void (*)(void*))VFN(obj, 0x14))(obj);
    } else {
        I32AT(self, 0x104) = (int)out.ptr;
        I32AT(self, 0x108) = out.n;
        I32AT(self, 0x100) = 1;
        if (I32AT(self, 0xc) != 2 && PTRAT(self, 0xe8) != 0) {
            fn_801DA980(PTRAT(self, 0x40), 2, 0, 0);
        }
    }
}

#pragma dont_inline reset
// runs the player update, then forwards the stored span to fn_801AED68
extern "C" void fn_801DF80C(void* self) {
    if (PTRAT(self, 0xe8) == 0) {
        return;
    }
    fn_801DF680(self);
    void* p = PTRAT(self, 0xa8);
    int h = I32AT(self, 0x104);
    if (h == 0) {
        fn_801AED68(p, 0, 0);
        return;
    }
    Buf in;
    in.base = (char*)h;
    in.len = I32AT(self, 0x108);
    Span out;
    if (fn_801AB114(&in, lbl_801EC9B8, lbl_801EC9C0, &out) == 0) {
        fn_801AED68(p, 0, 0);
        return;
    }
    fn_801AED68(p, out.ptr, out.n);
}

// obj->vt[0x14](obj) when the object is set
extern "C" void fn_801DF8C4(void* self) {
    void* obj = PTRAT(self, 0xe8);
    if (obj != 0) {
        ((void (*)(void*))VFN(obj, 0x14))(obj);
    }
}

extern "C" void fn_801DF8FC(void* self) {
    I32AT(self, 0x100) = 0;
    I32AT(self, 0x104) = 0;
    I32AT(self, 0x108) = 0;
    I32AT(self, 0xfc) = -1;
}

// 0 when the state is 2 or the object is missing, else -1 when fn_801DA980 is nonzero
extern "C" int fn_801DF918(void* self) {
    if (I32AT(self, 0xc) == 2) {
        return 0;
    }
    void* obj = PTRAT(self, 0xe8);
    if (obj == 0) {
        return 0;
    }
    int x = fn_801DA980(PTRAT(self, 0x40), 2, (int)obj, 0);
    return x != 0 ? -1 : 0;
}

// obj->vt[0x0c](obj) when the object is set
extern "C" void fn_801DF984(void* self) {
    void* obj = PTRAT(self, 0xe8);
    if (obj != 0) {
        ((void (*)(void*))VFN(obj, 0x0c))(obj);
    }
}

// create: state 0 or 0x101 only, then fn_801AAE04; on failure report and destroy
extern "C" void* mwPlyCreate(void* self) {
    int st = I32AT(self, 0x2c);
    if (st != 0 && st != 0x101) {
        return 0;
    }
    void* sj = fn_801AAE04(PTRAT(self, 0xec), I32AT(self, 0xf0), 0);
    if (sj != 0) {
        return sj;
    }
    fn_801DF184(lbl_801ECA10);
    MWSFCRE_DestroySfd(self);
    return 0;
}

extern "C" int fn_801DFA48(void* self) {
    int st = I32AT(self, 0x20);
    return st == 0 || st == 0x101;
}

// fn_801AEE18 when the player check passes, else report
extern "C" void mwPlyFxSetOutBufSize(void* self, int a, int b) {
    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801ECB40);
        return;
    }
    fn_801AEE18(PTRAT(self, 0xa8), a, b);
}
