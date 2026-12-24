// CRI SFX frame conversion: up-half selection and YUV422 dispatch
// (.text 0x801AEE2C..0x801AF43C).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
// The object A carries the format code at +4 and the state at +0x60; B is
// the frame descriptor (rows at +0x48, strides at +0x4..+0x28).
extern "C" {
void fn_801AF44C(void* a, void* b, const char* msg);
int fn_801AF434(void* B, const char* name);
void fn_801ACD38(const char* msg);
int fn_801AED20(char* p);
int fn_801AED18(char* p);
int fn_801AED28(char* p);
int fn_801AF43C(char* p);
int fn_801AFB4C(char* p);
int fn_801AFB20(char* p);
void fn_801AEE04(char* p, int* out1, int* out2);
void fn_801AEC6C(int* p, int n);
void fn_801AEC98(int* p, int n);
void fn_801E4C1C(void* a0, void* a1, void* a2);
void fn_801E5040(void* a0, void* a1);
void fn_801E53F4(int a0);
void fn_801E561C(void* a0);
extern const char lbl_801EB5E8[];
extern const char lbl_801EB618[];
extern const char lbl_801EB620[];
extern const char lbl_801EB650[];
}

// Shared test: 1 when the object wants the half-rate path (tag at +0x60).
static int cnv_half_select(char* A) {
    int r3 = fn_801AED20(A);
    if (r3 == 0) {
        return 0;
    }
    if (r3 > 0) {
        return r3 == 1 ? 1 : 0;
    }
    if (r3 == -1) {
        if (fn_801AFB4C(A) == 1 && fn_801AFB20(A) == 1 && fn_801AED18(A) == 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" {

// Build the local descriptors and run the 4C1C/5040 converter on them.
void sfxcnv_IsCnvUpHalf(char* A, int* B, unsigned int C, int D) {
    int S1[6];  // B copies at +4, +0x14, +0x24, +8, +0x18, +0x28
    int S2[7];  // C, B+0x44, B+0x48/2, A+8 or B+8, state, unused, A+0xC or B+0xC
    int* a = (int*)A;
    S1[0] = B[1];
    S1[1] = B[5];
    S1[2] = B[9];
    S1[3] = B[2];
    S1[4] = B[6];
    S1[5] = B[10];
    S2[0] = (int)C;
    S2[1] = B[17];

    int up;
    int type = a[1];
    switch (type) {
    case 0x11:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x1001:
        up = 0;
        break;
    case 0x21:
    case 0x101:
        up = 1;
        break;
    default:
        fn_801AF44C(0, 0, lbl_801EB5E8);
        up = 0;
        break;
    }

    S2[2] = (up == 1) ? B[18] / 2 : B[18];
    S2[3] = a[2] != 0 ? a[2] : B[2];
    S2[6] = a[3] != 0 ? a[3] : B[3];

    int sel = cnv_half_select(A);
    S2[4] = (sel == 1) ? 2 : 1;

    if (D == 1) {
        fn_801E4C1C(S1, S2, (void*)(long)a[14]);
    } else {
        fn_801E5040(S1, S2);
    }
}

// Dispatch on the format code: 0x11 and 0x101/0x1001 get their own paths.
void CnvToYuv422(char* A, int* B, unsigned int C) {
    int* a = (int*)A;
    int type = a[1];
    switch (type) {
    case 0x11:
        if (fn_801AED28(A) == 1) {
            int st = a[13];  // +0x34
            int want = 1;
            if (st == 0x64) {
                want = 0;
            } else if (st == 0x16) {
                want = 0;
            }
            if (want == 1) {
                a[13] = 0x16;
                fn_801E561C((void*)(long)a[14]);
            }
            sfxcnv_IsCnvUpHalf(A, B, C, 1);
        } else {
            sfxcnv_IsCnvUpHalf(A, B, C, 0);
        }
        break;
    case 0x101:
        sfxcnv_IsCnvUpHalf(A, B, C, 0);
        break;
    case 0x1001: {
        int st = a[13];
        int want = 1;
        if (st == 0x64) {
            want = 0;
        } else if (st == 0x15) {
            want = 0;
        }
        if (want == 1) {
            a[13] = 0x15;
            fn_801E53F4(a[14]);
        }
        sfxcnv_IsCnvUpHalf(A, B, C, 1);
        break;
    }
    default:
        fn_801AF44C(A, B, lbl_801EB620);
        break;
    }
}

// Set the converter tag once, then convert by plane format (3 = YUV422).
void SFX_CnvFrmYUV422(char* A, int* B, unsigned int C) {
    int* a = (int*)A;
    int planes = *B;
    if (a[1] == 0) {
        a[1] = fn_801AF434(B, lbl_801EB618);
    }
    if (planes == 3) {
        CnvToYuv422(A, B, C);
    } else {
        fn_801AF44C(A, B, lbl_801EB650);
    }
}

// Split the frame into halves and convert both.
void fn_801AF28C(char* A, int* B, unsigned int C) {
    int c12;
    int c8;
    int oldB48 = B[18];
    fn_801AEE04(A, &c12, &c8);
    int half = oldB48 / 2;
    B[18] = B[18] / 2;
    fn_801AEC6C(B, half);
    SFX_CnvFrmYUV422(A, B, C);
    fn_801AEC6C(B, oldB48);
    fn_801AEC98(B, half);
    SFX_CnvFrmYUV422(A, B, C + 2 * c12);
}

void fn_801AF338(char* A, int* B, unsigned int C) {
    if (fn_801AF43C(A) == 0 && cnv_half_select(A) == 1) {
        fn_801AF28C(A, B, C);
    } else {
        SFX_CnvFrmYUV422(A, B, C);
    }
}

int fn_801AF434(void* B, const char* name) {
    return 0x11;
}

}
