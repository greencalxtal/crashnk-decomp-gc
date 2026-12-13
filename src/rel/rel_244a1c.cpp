// REL unit .text 0x244A1C..0x244B5C: vector reserve for
// 4-byte elements. Grows arg0+0 capacity to arg1 (length
// error above 0x3FFFFFFF), copies the arg0+4 live words
// (8-word unrolled blocks plus remainder) to the new
// buffer and frees the old one.

typedef unsigned int u32;
typedef signed int s32;

extern char __files[];
extern char lbl_1_rodata_182E8[];

extern "C" {
void fn_1_244A1C(void* arg0, u32 arg1);
void* fn_1_236CD0(s32 size, int align);
void fn_1_236D24(void* p);
int fprintf(void* fp, const char* fmt, ...);
void abort();
}

extern "C" void fn_1_244A1C(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg1 > *(u32*)(arg0 + 0)) {
        if (arg1 > 0x3FFFFFFFu) {
            fprintf((void*)((char*)__files + 0xA0), lbl_1_rodata_182E8,
                    __files);
            abort();
        }
        s32* temp_r31 = *(s32**)(arg0 + 8);
        s32* newBuf = (s32*)fn_1_236CD0((s32)(arg1 * 4), 0xE);
        *(s32**)(arg0 + 8) = newBuf;
        if (temp_r31 != 0) {
            s32* var_r5 = temp_r31;
            s32* var_r6 = newBuf;
            s32* temp_r4 = temp_r31 + *(s32*)(arg0 + 4);
            u32 var_r3 = (u32)(((char*)temp_r4 + 3) - (char*)temp_r31) >> 2;
            if (temp_r31 < temp_r4) {
                u32 temp_r0 = var_r3 >> 3;
                u32 var_ctr = temp_r0;
                if (temp_r0 != 0) {
                    do {
                        var_r6[0] = var_r5[0];
                        var_r6[1] = var_r5[1];
                        var_r6[2] = var_r5[2];
                        var_r6[3] = var_r5[3];
                        var_r6[4] = var_r5[4];
                        var_r6[5] = var_r5[5];
                        var_r6[6] = var_r5[6];
                        var_r6[7] = var_r5[7];
                        var_r5 += 8;
                        var_r6 += 8;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r3 &= 7;
                    if (var_r3 != 0) {
                        goto remainder;
                    }
                } else {
                remainder:
                    var_r3 = var_r3 & 7 ? var_r3 : var_r3;
                    {
                        u32 var_ctr_2 = var_r3;
                        do {
                            *var_r6 = *var_r5;
                            var_r5 += 1;
                            var_r6 += 1;
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                    }
                }
            }
            fn_1_236D24(temp_r31);
        }
        *(u32*)(arg0 + 0) = arg1;
    }
}
