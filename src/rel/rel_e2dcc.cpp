// REL unit .text 0xE2DCC..0xE30AC (weapons: three functions of auto unit
// tu_0e285c: a sub-object constructor, a destructor and a buffer update).
//
// fn_1_E2DCC constructs the four 0x30-byte sub-objects at +0x14, +0x44,
// +0x74 and +0xA4 with fn_80007024(sub, fn_1_163A0, 0, 0xC, 4).
// fn_1_E2E68 is the destructor: it releases the two refcounted handles at
// +0x6A8 and +0x6A4 (twice each, the second pass through the inlined member
// destructors sees them cleared), then optionally frees the object.
// fn_1_E2F74 fills two 0x1C-byte buffers through virtual slots 0x60/0x64 of
// the object at +0x6A8 and copies 0x108 triples of floats from
// lbl_80239B10 into the first buffer's destination array, clearing one word of
// the second array per step, then clears +0x6AC.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0e285c.s. A handle's refcount sits at +4
// and fn_800590E4 runs when the low 23 bits of the decremented count are zero
// (retail `clrlwi. r0,r0,9`).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

struct Buf {
    u32 f0;   // 0x00
    u32 f4;   // 0x04
    u32 f8;   // 0x08
    u32 fC;   // 0x0C
    u32 f10;  // 0x10 destination array
    u32 f14;  // 0x14 destination stride
    u32 f18;  // 0x18 fn_800D84A4 clears 7 words
};

extern "C" {

extern float lbl_80239B10[];

void fn_1_163A0();
void fn_80007024(void* dst, void (*ctor)(), int a, int b, int c);
void fn_800D84A4(void* buf);
void fn_800590E4(void* obj);
void fn_80006E00(void* obj);

char* fn_1_E2DCC(char* self) {
    fn_80007024(self + 0x14, fn_1_163A0, 0, 0xC, 4);
    fn_80007024(self + 0x44, fn_1_163A0, 0, 0xC, 4);
    fn_80007024(self + 0x74, fn_1_163A0, 0, 0xC, 4);
    fn_80007024(self + 0xA4, fn_1_163A0, 0, 0xC, 4);
    return self;
}

static void release_handle(void** slot) {
    void* obj = *slot;
    if (obj != 0) {
        u32 count = *(u32*)((char*)obj + 4) - 1;
        *(u32*)((char*)obj + 4) = count;
        if ((count & 0x7FFFFF) == 0)
            fn_800590E4(obj);
    }
    *slot = 0;
}

char* fn_1_E2E68(char* self, s16 mode) {
    if (self != 0) {
        release_handle((void**)(self + 0x6A8));
        release_handle((void**)(self + 0x6A4));
        release_handle((void**)(self + 0x6A8));
        release_handle((void**)(self + 0x6A4));
        if (mode > 0)
            fn_80006E00(self);
    }
    return self;
}

void fn_1_E2F74(char* self) {
    Buf b1;
    Buf b2;
    void* obj;

    fn_800D84A4(&b1);
    b1.f0 = 0;
    b1.f4 = 2;
    b1.f8 = 0;
    b1.fC = 0x108;
    obj = *(void**)(self + 0x6A8);
    (*(void (**)(void*, Buf*, int))(*(char**)obj + 0x60))(obj, &b1, 1);

    fn_800D84A4(&b2);
    b2.f0 = 0;
    b2.f4 = 0;
    b2.f8 = 0;
    b2.fC = 0x108;
    obj = *(void**)(self + 0x6A8);
    (*(void (**)(void*, Buf*, int))(*(char**)obj + 0x60))(obj, &b2, 1);

    {
        char* dst2 = (char*)b2.f10;
        char* dst1 = (char*)b1.f10;
        for (int i = 0; i < 0x108; i++) {
            ((float*)dst2)[0] = lbl_80239B10[0];
            ((float*)dst2)[1] = lbl_80239B10[1];
            ((float*)dst2)[2] = lbl_80239B10[2];
            *(u32*)dst1 = 0;
            dst2 += b2.f14;
            dst1 += b1.f14;
        }
    }

    obj = *(void**)(self + 0x6A8);
    (*(void (**)(void*, Buf*, int))(*(char**)obj + 0x64))(obj, &b1, 0);
    obj = *(void**)(self + 0x6A8);
    (*(void (**)(void*, Buf*, int))(*(char**)obj + 0x64))(obj, &b2, 0);
    *(u32*)(self + 0x6AC) = 0;
}

}  // extern "C"
