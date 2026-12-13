// REL unit .text 0x1E5148..0x1E5264 (fn_1_1E5148): splits a string on
// newlines through fn_1_1E547C, evaluates fn_80147CD8 per line keeping
// the maximum in *arg2 and accumulating arg0->f24 * arg0->fC into
// *arg3 per line, then releases the pooled buffer through slot 2C.
// Call arguments were verified against the retail disassembly (the
// m2c draft drops the strchr first argument). Type and member names
// are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef signed char s8;
typedef signed long s32;
typedef float f32;

struct Obj5148 {
    u8 pad00[0xC];
    f32 fC;           // +0x0C
    u8 pad10[0x24 - 0x10];
    f32 f24;          // +0x24
};

struct Vt136 {
    u8 pad00[0x1C];
    void* (*slot1C)(void* self, s32 n);       // +0x1C
    u8 pad20[0x2C - 0x20];
    void (*slot2C)(void* self, void* arg);    // +0x2C
};

struct Glob730 {
    u8 pad000[0x54];
    void* f54;        // +0x54
};

extern "C" {
void* fn_1_136A10(void* a, s32 b);
char* fn_1_1E547C(char* a, const char* b, s8 c, s32* d);
f32 fn_80147CD8(void* a, char* b);
char* strchr(const char* s, int c);
extern Glob730* lbl_1_bss_730;
}

extern "C" void fn_1_1E5148(Obj5148* arg0, char* arg1, f32* arg2, f32* arg3) {
    s32 sp8;
    char* res = fn_1_1E547C(arg1, "\n", 10, &sp8);
    *arg3 = arg0->fC;
    if (res == 0) {
        *arg2 = fn_80147CD8(arg0, arg1);
        return;
    }
    char* cursor = res;
    char* nl = strchr(cursor, 10);
    *arg2 = 0.0f;
    for (;;) {
        *nl = 0;
        f32 v = fn_80147CD8(arg0, cursor);
        if (*arg2 < v)
            *arg2 = v;
        cursor = nl + 1;
        *nl = 10;
        nl = strchr(cursor, 10);
        *arg3 = *arg3 + arg0->f24 * arg0->fC;
        if (nl == 0)
            break;
    }
    void* obj = fn_1_136A10(lbl_1_bss_730->f54, 2);
    ((Vt136*)*(void***)obj)->slot2C(obj, res);
}
