// REL unit .text 0x23E4C0..0x23E708: fn_1_23E4C0 converts
// packed pixel quads through the fn_1_23E628 coefficient
// table (per-byte-index s32 coefficients at +0xAC/+0x4AC/
// +0x8AC/+0xCAC/+0x10AC, byte results from the +0x162C page,
// >>16 fixed-point sums, 0xFF alpha bytes); fn_1_23E628
// builds that table. Offsets and store widths read from the
// retail asm (lwz/lbzx/stb at the shown displacements).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_1_23E4C0(char* arg0, char* arg1, u8* arg2, s32 arg3, s32 arg4);
void fn_1_23E628(char* arg0);
}

extern "C" void fn_1_23E4C0(char* arg0, char* arg1_, u8* arg2, s32 arg3, s32 arg4) {
    char* var_r4 = arg1_;
    u8* var_r5 = arg2;
    s32 var_r28 = 0;
    s32 var_r11 = 0;
    while (var_r11 < arg4) {
        s32 var_r10 = 0;
        u32 var_ctr = (u32)(arg3 + 1) >> 1;
        if (arg3 > 0) {
            do {
                if (arg3 > 0x180) {
                    if (var_r10 < 0x180) {
                        var_r28 = (arg3 - 0x180) * 2;
                    } else {
                        var_r28 = -0x300;
                    }
                }
                char* temp_r9 = var_r4 + var_r28;
                u8 b3 = *(u8*)(temp_r9 + 3);
                var_r10 += 2;
                u8 b0 = *(u8*)(temp_r9 + 0);
                var_r4 += 4;
                u8 b1 = *(u8*)(temp_r9 + 1);
                s32 temp_r12_2 = *(s32*)(arg0 + b3 * 4 + 0xAC);
                s32 temp_r31 = *(s32*)(arg0 + b1 * 4 + 0x8AC);
                s32 temp_r24 = *(s32*)(arg0 + b0 * 4 + 0x10AC);
                s32 temp_r29 = *(s32*)(arg0 + b1 * 4 + 0x4AC);
                s32 temp_r30 = *(s32*)(arg0 + b3 * 4 + 0xCAC);
                var_r5[0] = 0xFF;
                var_r5[1] = *(u8*)(arg0 + (((temp_r24 + temp_r12_2) >> 16) + 0x162C));
                var_r5[2] = *(u8*)(arg0 + ((((temp_r24 - temp_r31) - temp_r30) >> 16) + 0x162C));
                var_r5[3] = *(u8*)(arg0 + (((temp_r24 + temp_r29) >> 16) + 0x162C));
                s32 temp_r25_2 = *(s32*)(arg0 + *(u8*)(temp_r9 + 2) * 4 + 0x10AC);
                var_r5[4] = 0xFF;
                var_r5[5] = *(u8*)(arg0 + (((temp_r25_2 + temp_r12_2) >> 16) + 0x162C));
                var_r5[6] = *(u8*)(arg0 + ((((temp_r25_2 - temp_r31) - temp_r30) >> 16) + 0x162C));
                var_r5[7] = *(u8*)(arg0 + (((temp_r25_2 + temp_r29) >> 16) + 0x162C));
                var_r5 += 8;
                var_ctr--;
            } while (var_ctr != 0);
        }
        var_r11++;
    }
}

extern "C" void fn_1_23E628(char* arg0) {
    s32 i = 0;
    s32 off = 0;
    s32 ctr = 0x100;
    do {
        s32 v = i - 0x80;
        s32 v2 = i - 0x10;
        char* entry = arg0 + off;
        *(s32*)(entry + 0xAC) = v * 0x19895;
        *(s32*)(entry + 0x4AC) = v * 0x20469;
        *(s32*)(entry + 0x8AC) = v * 0x644B;
        *(s32*)(entry + 0xCAC) = v * 0xD01F;
        *(s32*)(entry + 0x10AC) = v2 * 0x12A15;
        i++;
        off += 4;
        ctr--;
    } while (ctr != 0);
    s32 idx = 0;
    ctr = 0x180;
    do {
        *(u8*)(arg0 + idx + 0x14AC) = 0;
        idx++;
        ctr--;
    } while (ctr != 0);
    idx = 0x180;
    u8 val = 0;
    ctr = 0x100;
    do {
        *(u8*)(arg0 + idx + 0x14AC) = val;
        idx++;
        val++;
        ctr--;
    } while (ctr != 0);
    idx = 0x280;
    ctr = 0x180;
    do {
        *(u8*)(arg0 + idx + 0x14AC) = 0xFF;
        idx++;
        ctr--;
    } while (ctr != 0);
}
