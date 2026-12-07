// F2 seed (round 4): fn_800A9F60, DOL .text:0x800A9F60, size 0x5C.
// Sphere-style overlap test reconstructed from retail asm:
//
//   python3 scripts/mwcc_sweep.py --source tools/seeds/fn_800A9F60_sph_test.c \
//       --section .text --offset 0xA45E0 --size 0x5C
//
// Retail shape: early-out on b->w < glob (float global 0x801E7038), then
// dot = a.xyz . b.xyz, d = dot - a.w, return d <= b.w (compiled with
// fcmpo + cror eq,lt,eq + mfcr/rlwinm bool extract).

typedef unsigned char u8;
typedef int bool32;

struct Sph {
    float pad[2];
    float x, y, z, w;
};

extern float lbl_801E7038; // float constant at 0x801E7038 (r5 = 0x801E0000 + 0x7038)

bool32 sph_test(struct Sph* a, struct Sph* b) {
    float dot, d;
    if (b->w < lbl_801E7038)
        return 0;
    dot = a->x * b->x + a->y * b->y + a->z * b->z;
    d = dot - a->w;
    return d <= b->w;
}
