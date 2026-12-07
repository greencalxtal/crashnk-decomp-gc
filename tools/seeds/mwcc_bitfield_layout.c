// F2 probe: mwcc bitfield struct layout (2.5 vs 2.6/2.7 discriminator).
//
// Found while cross-checking our round-5 "2.5/2.6/2.7 are code-identical"
// result against doldecomp/mweppc: 2.6 replaced the bitfield packing routine
// (`CMach_StructLayoutPackedBitfield`, backend/CMachine.c, gated
// `#if VERSION >= VERSION_GC_2_6`).  Structs whose bitfield members have
// different unit widths are laid out differently by 2.5 and 2.6, so
// {2.5,2.6,2.7} is a single codegen group only for bitfield-free code.
//
// Usage (compare the three objects; 2.6 and 2.7 are identical, 2.5 differs):
//
//   for v in 2.5 2.6 2.7; do
//     build/tools/wibo build/compilers/GC/$v/mwcceppc.exe \
//       -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off \
//       -fp_contract on -str reuse -enum int -proc gekko -nodefaults \
//       -align powerpc -sdata 0 -sdata2 0 -c \
//       tools/seeds/mwcc_bitfield_layout.c -o /tmp/bf_$v.o
//     build/tools/binutils/powerpc-eabi-objdump -d /tmp/bf_$v.o
//   done
//
// Expected (2.5 / 2.6+), measured 2026-12-07:
//   f3 (struct B4): `c` read at 5(r3) / 6(r3); sz(): li r3,48 / li r3,44
//
// Also useful as a reminder that sizeof() results appear as immediates in
// code, so a layout difference is visible without any DWARF.

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct B1 { u32 a:5; u32 b:11; u32 c:7; u32 d:9; };       // one u32 unit
struct B2 { u8 x:3; u8 y:5; u16 z:12; u32 w:20; };        // mixed units
struct B3 { u16 a:9; u32 b:30; u8 c:1; };
struct B4 { int n; u32 a:3; u8 b:2; u16 c:15; u32 d:1; }; // the discriminator
struct B5 { u32 a:31; u32 b:31; u32 c:31; };
#pragma options align=packed
struct P1 { u8 a:3; u32 b:20; u16 c:9; };
#pragma options align=reset
struct B6 { char c; u32 a:4; u32 b:4; short s; };

int f1(struct B2* p) { return p->y + p->z + p->w; }
int f3(struct B4* p) { return p->a + p->b + p->c + p->d + p->n; }
int f4(struct B5* p) { return p->a + p->b + p->c; }
int f5(struct P1* p) { return p->a + p->b + p->c; }
int f6(struct B6* p) { return p->c + p->a + p->b + p->s; }

void s1(struct B2* p, int v) { p->x = v; p->y = v; p->z = v; p->w = v; }
void s3(struct B6* p, int v) { p->a = v; p->b = v; p->s = v; }
void s4(struct P1* p, int v) { p->a = v; p->b = v; p->c = v; }

int sz(void) {
    return sizeof(struct B1) + sizeof(struct B2) + sizeof(struct B3) +
           sizeof(struct B4) + sizeof(struct B5) + sizeof(struct P1) +
           sizeof(struct B6);
}
