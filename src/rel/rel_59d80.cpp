// REL unit .text 0x59D80..0x59F14 (unidentified race code): character group
// test and the camera/audio listener matrix setup.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): fn_1_59DE8 has the same calls and
// field offsets (the retail extra stack copies of the vector are dropped).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" {
u8* fn_1_59F14(void* self);
void fn_800A6E3C(s32 a, void* b);
void fn_800A6EE0(s32 a, void* b, ...);
void fn_800A76F8(s32 a, void* b);
}

extern "C" u8 fn_1_59D80(void* self) {
    s32 g;
    switch (*((u8*)self + 0xC)) {
    case 1: case 2: case 3: case 14:
        g = 0;
        break;
    case 4: case 5: case 6: case 13:
        g = 1;
        break;
    case 10: case 11: case 12: case 15:
        g = 2;
        break;
    case 7: case 8: case 9: case 16:
        g = 3;
        break;
    case 17: case 18: case 19: case 20: case 21: case 22:
        g = 4;
        break;
    case 23: case 24: case 25: case 26:
        g = 4;
        break;
    default:
        g = 0;
        break;
    }
    return g == 4;
}

extern "C" void fn_1_59DE8(void* self, s32 dst) {
    u32 m = W(self, 0xC90);
    if (m != 0) {
        fn_800A6EE0(dst, (u8*)m + 0x1C);
        fn_800A76F8(dst, (u8*)W(self, 0xC90) + 0x28);
        return;
    }
    if (W(self, 0xC84) != 0) {
        fn_800A6E3C(dst, fn_1_59F14(self));
        return;
    }
    fn_800A6E3C(dst, fn_1_59F14(self));
    u8* o = fn_1_59F14(self);
    f32 s = F(self, 0x8E0);
    f32 v[3];
    v[0] = F(o, 0x20) * s + F(self, 0x58);
    v[1] = F(o, 0x24) * s + F(self, 0x5C);
    v[2] = F(o, 0x28) * s + F(self, 0x60);
    fn_800A6EE0(dst, v);
    fn_800A76F8(dst, (u8*)self + 0x64);
}
