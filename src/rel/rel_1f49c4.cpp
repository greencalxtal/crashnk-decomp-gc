// REL unit .text 0x1F49C4..0x1F4BA4: VV fire particle pool clock rebase.
// Pool layout: see rel_1f4130.cpp. Retail puts back the untouched copy of the
// particle taken before fn_1_1F455C ran.

struct Pool;

struct Part {
    float f[31];
};

struct PoolVT {
    char pad[0x5C];
    Part* (*get)(Pool* self, unsigned int i);
    void (*put)(Pool* self, Part* p);
};

struct Pool {
    PoolVT* vt;            // 0x00
    char pad4[8];
    unsigned int count;    // 0x0C
    char pad10[0x48];
    float* stamp;          // 0x58
    char pad5C[0x10];
    float f6C;             // 0x6C
};

struct Src {
    float t;
    Part part;
};

extern "C" {
extern const float lbl_1_rodata_17488;
extern const float lbl_1_rodata_17494;
void fn_1_1F455C(Pool* self, Part* dst, float* src);
}

extern "C" void fn_1_1F49C4(Pool* self) {
    Src s;
    s.t = lbl_1_rodata_17488;
    for (unsigned int i = 0; i < self->count; i++) {
        Part* p = self->vt->get(self, i);
        s.part.f[0] = p->f[0];
        s.part.f[1] = p->f[1];
        s.part.f[2] = p->f[2];
        s.part.f[3] = p->f[3];
        s.part.f[4] = p->f[4];
        s.part.f[5] = p->f[5];
        s.part.f[6] = p->f[6];
        s.part.f[7] = p->f[7];
        s.part.f[8] = p->f[8];
        s.part.f[9] = p->f[9];
        s.part.f[10] = p->f[10];
        s.part.f[11] = p->f[11];
        s.part.f[12] = p->f[12];
        s.part.f[13] = p->f[13];
        s.part.f[14] = p->f[14];
        s.part.f[15] = p->f[15];
        s.part.f[16] = p->f[16];
        s.part.f[17] = p->f[17];
        s.part.f[18] = p->f[18];
        s.part.f[19] = p->f[19];
        s.part.f[20] = p->f[20];
        s.part.f[21] = p->f[21];
        s.part.f[22] = p->f[22];
        s.part.f[23] = p->f[23];
        s.part.f[24] = p->f[24];
        s.part.f[25] = p->f[25];
        s.part.f[26] = p->f[26];
        s.part.f[27] = p->f[27];
        s.part.f[28] = p->f[28];
        s.part.f[29] = p->f[29];
        s.part.f[30] = p->f[30];
        s.t = lbl_1_rodata_17494 * self->f6C;
        fn_1_1F455C(self, p, &s.t);
        self->vt->put(self, &s.part);
        self->stamp[i] -= self->f6C;
    }
    self->f6C = lbl_1_rodata_17488;
}
