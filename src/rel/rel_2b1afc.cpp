// REL unit .text 0x2B1AFC..0x2B1C54 (carved from auto/tu_2b1afc):
// constructor of the encoder at 0x2B1CB4's object.  It stores the two
// arguments, runs the base vtable slot 0x18 on the sub-object at +0x30, then
// sizes the bit buffer from the source count at arg1+0x28 (bit length,
// half, and a multiple of the +0x60 cap) and builds five working buffers
// through the helper functions of tu_2b1cb4.
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct Sub30 {
    u8 data[0x30];
};

struct Enc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(u8 *src, Sub30 *sub);
    virtual void v5();
    s32 f4;          // 0x04
    s32 f8;          // 0x08
    s32 fC;          // 0x0C
    s32 bits;        // 0x10
    s32 half;        // 0x14
    s32 f18;         // 0x18
    s32 f1C;         // 0x1C
    s32 f20;         // 0x20
    u8 pad24[0xC];   // 0x24
    Sub30 sub30;     // 0x30
    s32 f60;         // 0x60
};

struct Buf48 {
    u8 data[0x48];
};

struct Buf60 {
    u8 data[0x60];
};

extern "C" {
void fn_1_2B1AFC(Enc *obj, u8 *src, s32 a2, s32 a3);
void fn_1_2B2008(Buf48 *a, u8 *src, Sub30 *sub);
void fn_1_2B1CB4(Buf48 *dst, Buf48 *a, u8 *src, Sub30 *sub);
void fn_1_2B38E8(Enc *obj, u8 *src, Buf48 *a, Buf48 *b);
void fn_1_2B1C84(Buf60 *a, u8 *src, Sub30 *sub);
void fn_1_2B1C54(Buf60 *dst, Buf60 *a, u8 *src, Sub30 *sub);
void fn_1_2B3398(Enc *obj, u8 *src, Buf60 *a, Buf60 *b);
void fn_1_2B2A5C(Enc *obj, u8 *src, Buf48 *a, Buf48 *b);

void fn_1_2B1AFC(Enc *obj, u8 *src, s32 a2, s32 a3) {
    Buf48 bufA;
    Buf48 bufB;
    Buf60 bufC;
    Buf60 bufD;
    Buf48 bufE;
    u32 n;

    obj->f8 = a2;
    obj->f20 = 0;
    obj->f1C = a3;
    obj->v4(src, &obj->sub30);
    if (src != 0) {
        obj->bits = 0;
        n = *(u32 *)(src + 0x28);
        while (n != 0) {
            obj->bits++;
            n >>= 1;
        }
        obj->half = obj->bits >> 1;
        obj->bits = (obj->bits / obj->f60) * obj->f60;
        obj->bits = obj->bits + obj->f60 + obj->f60 - 1;
        fn_1_2B2008(&bufA, src, &obj->sub30);
        fn_1_2B1CB4(&bufB, &bufA, src, &obj->sub30);
        fn_1_2B38E8(obj, src, &bufA, &bufB);
        fn_1_2B1C84(&bufC, src, &obj->sub30);
        fn_1_2B1C54(&bufD, &bufC, src, &obj->sub30);
        fn_1_2B3398(obj, src, &bufC, &bufD);
        fn_1_2B1CB4(&bufE, &bufA, src, &obj->sub30);
        fn_1_2B2A5C(obj, src, &bufA, &bufE);
    }
}
}
