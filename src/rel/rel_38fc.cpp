// REL unit .text 0x38FC..0x3D80 (carved from auto/tu_0038fc).
//
// MT19937 pseudo random generator object plus range helpers.
//   +0x04 seed, +0x08 index (mti), +0x0C state[624]; vtable slot 0x2C
//   (n = 9) is the 31-bit generator (fn_1_39B0 is its implementation).
//   fn_1_38FC  seeds from the argument and runs the init_genrand recurrence
//   fn_1_3958  same recurrence, seeded from the stored seed at +4
//   fn_1_39B0  genrand_int32 >> 1 (reload of 624 words when mti >= 624)
//   fn_1_3AF8  integer in [lo, hi) style range via modulo (0 when both 0)
//   fn_1_3B64  value % n (0 when n == 0)
//   fn_1_3BB4  value % (2n) - n (0 when n == 0)
//   fn_1_3C0C  lerp(a, b, rand / 2^31)
//   fn_1_3C94  a * (rand / 2^31)
//   fn_1_3D04  a * (rand / 2^31) * 2 - a
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0038fc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" {
extern const u32 lbl_1_rodata_0[2];
extern const float lbl_1_rodata_18;  // 2^31 (as 2147483600)
extern const float lbl_1_rodata_1C;  // 2.0f
}

struct Mt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int next();  // 0x2C
    u32 seed;            // 0x04 (after the vptr)
    u32 mti;             // 0x08
    u32 mt[624];         // 0x0C
};

extern "C" {

void fn_1_38FC(Mt* r, u32 seed) {
    r->seed = seed;
    r->mt[0] = r->seed;
    r->mti = 1;
    for (; r->mti < 624; r->mti++)
        r->mt[r->mti] = 1812433253UL * (r->mt[r->mti - 1] ^ (r->mt[r->mti - 1] >> 30)) + r->mti;
}

void fn_1_3958(Mt* r) {
    r->mt[0] = r->seed;
    r->mti = 1;
    for (; r->mti < 624; r->mti++)
        r->mt[r->mti] = 1812433253UL * (r->mt[r->mti - 1] ^ (r->mt[r->mti - 1] >> 30)) + r->mti;
}

u32 fn_1_39B0(Mt* r) {
    u32 mag01[2];
    u32 y;
    int k;
    mag01[0] = lbl_1_rodata_0[0];
    mag01[1] = lbl_1_rodata_0[1];
    if (r->mti >= 624) {
        for (k = 0; k < 624 - 397; k++) {
            y = (r->mt[k] & 0x80000000UL) | (r->mt[k + 1] & 0x7FFFFFFFUL);
            r->mt[k] = r->mt[k + 397] ^ (y >> 1) ^ mag01[y & 1];
        }
        for (; k < 623; k++) {
            y = (r->mt[k] & 0x80000000UL) | (r->mt[k + 1] & 0x7FFFFFFFUL);
            r->mt[k] = r->mt[k + (397 - 624)] ^ (y >> 1) ^ mag01[y & 1];
        }
        y = (r->mt[623] & 0x80000000UL) | (r->mt[0] & 0x7FFFFFFFUL);
        r->mt[623] = r->mt[396] ^ (y >> 1) ^ mag01[y & 1];
        r->mti = 0;
    }
    y = r->mt[r->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680UL;
    y ^= (y << 15) & 0xEFC60000UL;
    y ^= y >> 18;
    return y >> 1;
}

int fn_1_3AF8(Mt* r, int lo, int hi) {
    if (hi == 0 && lo == 0)
        return 0;
    return lo + r->next() % (hi - lo);
}

int fn_1_3B64(Mt* r, int n) {
    if (n == 0)
        return 0;
    return r->next() % n;
}

int fn_1_3BB4(Mt* r, int n) {
    if (n == 0)
        return 0;
    return r->next() % (n * 2) - n;
}

float fn_1_3C0C(Mt* r, float a, float b) {
    float d = b - a;
    return d * ((float)r->next() / lbl_1_rodata_18) + a;
}

float fn_1_3C94(Mt* r, float a) {
    return a * ((float)r->next() / lbl_1_rodata_18);
}

float fn_1_3D04(Mt* r, float a) {
    return a * (lbl_1_rodata_1C * ((float)r->next() / lbl_1_rodata_18)) - a;
}
}
