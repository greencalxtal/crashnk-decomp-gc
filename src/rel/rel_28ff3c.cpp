// main_rel unit .text 0x28FF3C-0x290890
// Per-frame motion update from a 3x4 transform. A zero diagonal entry takes the
// reciprocal-diagonal path; otherwise the 3x3 part is inverted in place. A
// non-finite rotation entry resets the transform to the engine default. The
// scaled result (by 1/dt) goes to +0x1F0, then fn_1_290890 runs.

typedef float Mtx34[3][4];
struct MtxBits { unsigned w[12]; };
static inline void CopyMtx(void* dst, const void* src) { *(MtxBits*)dst = *(const MtxBits*)src; }

struct Hk787Motion {
    void* vt;               // 0x000
    unsigned char pad04[0x2C];
    float pos[3];           // 0x030
    unsigned char pad3c[0x04];
    float quat[4];          // 0x040
    unsigned char pad50[0x10];
    float vel[3];           // 0x060
    unsigned char pad6c[0x04];
    float ang[3];           // 0x070
    unsigned char pad7c[0x34];
    float prev[3][4];       // 0x0B0
    float rot[4][3];        // 0x0E0
    unsigned char pad110[0x10];
    float out[3][4];        // 0x120
    unsigned char pad150[0x60];
    float dt;               // 0x1B0
    unsigned char pad1b4[0x0C];
    float cur[3][4];        // 0x1C0
    float vel34[3][4];      // 0x1F0
    unsigned char pad220[0x68];
    int cap288;             // 0x288
    int count;              // 0x28C
    void** items;           // 0x290
    int counter;            // 0x294
    unsigned char pad298[0x08];
    float acc[3];           // 0x2A0
};

extern "C" {
extern const float lbl_1_rodata_1B060;  // 0.0f
extern const float lbl_1_rodata_1B070;  // 1.0f
extern float lbl_1_bss_68BC0[3][4];     // engine default 3x4 transform
void fn_1_2396A0(void* dst, const void* src, unsigned int n);
void fn_1_2F10CC(Mtx34 m);
void fn_1_2F1188(Mtx34 m);
void fn_1_290890(Hk787Motion* self);
}

// Not NaN and not infinite (x - x is 0 only for finite x).
static inline bool Finite(float x) {
    return x - x == 0.0f;
}

static inline float Sanitize(float x) {
    return Finite(x) ? x : lbl_1_rodata_1B060;
}

static inline bool AllFinite3x3(const Mtx34 m) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (!Finite(m[r][c])) {
                return false;
            }
        }
    }
    return true;
}

extern "C" void fn_1_28FF3C(Hk787Motion* self, const Mtx34 in) {
    if (self->dt == lbl_1_rodata_1B060) {
        return;
    }
    CopyMtx(self->cur, in);
    CopyMtx(self->prev, self->cur);
    if (self->cur[0][0] == lbl_1_rodata_1B060 || self->cur[1][1] == lbl_1_rodata_1B060 ||
        self->cur[2][2] == lbl_1_rodata_1B060) {
        // Zero diagonal: diagonal of reciprocals of the input diagonal, zero
        // elsewhere in the 3x3 part; translation column stays as copied.
        fn_1_2F10CC(self->cur);
        self->cur[0][0] = Sanitize(lbl_1_rodata_1B070 / in[0][0]);
        self->cur[1][1] = Sanitize(lbl_1_rodata_1B070 / in[1][1]);
        self->cur[2][2] = Sanitize(lbl_1_rodata_1B070 / in[2][2]);
    } else {
        fn_1_2F1188(self->cur);
        if (!AllFinite3x3(self->cur)) {
            CopyMtx(self->prev, lbl_1_bss_68BC0);
            CopyMtx(self->cur, self->prev);
        }
    }
    // shortcut: retail copies uninitialised stack words into the translation
    // column of vel34; zero is written here instead.
    float scaled[3][4] = {};
    float inv = lbl_1_rodata_1B070 / self->dt;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            scaled[r][c] = self->cur[r][c] * inv;
        }
    }
    Mtx34 tmp;
    fn_1_2396A0(tmp, scaled, sizeof(Mtx34));
    CopyMtx(self->vel34, tmp);
    fn_1_290890(self);
}
