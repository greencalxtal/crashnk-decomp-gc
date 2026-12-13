// REL unit .text 0x1EDA18..0x1EDB38: flag-bit helpers on the object
// at +0xC (clear/set 0x200 in its +0xE4 word, the former also calling
// fn_800A66FC on the +0x68 sub-object) and the activation sequence
// (slot 0x64 on +0xC, set 0x200, set the +0x18/+0x10 bytes, slot 0x74
// on +0x38 and +0x3C, slot 0x78 with the rodata float, clear bit 2 of
// the word at +0x44/+0xC, slot 0x11C on +8). Verified against the
// retail disassembly. Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct FlagObj {
    u8 pad00[0x18];
    u8 byte18;        // +0x18
    u8 pad19[0xE4 - 0x19];
    u32 fE4;          // +0xE4
};

struct Sub44 {
    u8 pad00[0xC];
    u32 fC;           // +0x0C
};

struct Self {
    u8 pad00[8];
    void* f8;         // +0x08
    FlagObj* fC;      // +0x0C
    u8 byte10;        // +0x10
    u8 pad11[0x38 - 0x11];
    void* f38;        // +0x38
    void* f3C;        // +0x3C
    u8 pad40[0x68 - 0x40];
    void* f68;        // +0x68
};

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, void* arg);    // +0x64
};

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a, void* b); // +0x74
    void (*slot78)(void* self, float* a, f32 b); // +0x78
};

struct Vt11C {
    u8 pad000[0x11C];
    void (*slot11C)(void* self, s32 a);       // +0x11C
};

extern "C" {
void fn_800A66FC(void* m);
extern float lbl_1_rodata_173D8;
}

extern "C" void fn_1_1EDA18(Self* arg0) {
    FlagObj* obj = arg0->fC;
    obj->fE4 = obj->fE4 & ~0x200u;
    fn_800A66FC(arg0->f68);
}

extern "C" void fn_1_1EDA4C(Self* arg0) {
    FlagObj* obj = arg0->fC;
    obj->fE4 = obj->fE4 | 0x200;
}

extern "C" void fn_1_1EDA60(Self* arg0) {
    FlagObj* obj = arg0->fC;
    ((Vt64*)*(void***)obj)->slot64(obj, arg0->f8);
    obj->fE4 = obj->fE4 | 0x200;
    obj->byte18 = 1;
    arg0->byte10 = 1;
    ((Vt74*)*(void***)arg0->f38)->slot74(arg0->f38, 4, obj);
    ((Vt74*)*(void***)arg0->f38)->slot78(arg0->f38, &lbl_1_rodata_173D8, lbl_1_rodata_173D8);
    ((Vt74*)*(void***)arg0->f3C)->slot74(arg0->f3C, 1, obj);
    Sub44* sub = *(Sub44**)((char*)obj + 0x44);
    sub->fC = sub->fC & ~4u;
    ((Vt11C*)*(void***)arg0->f8)->slot11C(arg0->f8, 0);
}
