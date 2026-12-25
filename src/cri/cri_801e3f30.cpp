// CRI SFD movie player (.text 0x801E3F30..0x801E5890).
// The surrounding 0x801AF290..0x801E6100 range is CRI middleware
// (docs/CENSUS.md). The CRI work structures are not recovered, so fields are
// reached at their retail byte offsets through char* arithmetic.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Retail symbol names are kept for every function and data label.

extern "C" {
// CRI entry points outside this unit.
void* fn_801E2EA8();
void fn_801DF184(const char* fmt, ...);
void fn_801D7CC4(int, void**);
int fn_801D7DE4(int);
int fn_801D7D20();
void fn_801D7E0C();
int fn_801DF240(void*);
int fn_801DF2C4();
void fn_801DF2A4(int);
int fn_801A5658();
void fn_801E2AF8(int);
void MWSFCRE_SetSupplySj(void*);
int fn_801DF280();
int fn_801DF48C(int);
void fn_801DF500(int, int, int, int, int);
int fn_801DF4E0(int);
void fn_801DF260(int);
int fn_801D895C(int);
void mwPlySfdStart(void*);
void fn_801E2F10(void*, int);
int fn_801CE3F4(int);
void fn_801E49D4(void*, int);
int fn_801E4A60(void*);
int fn_801A954C(int);
int fn_801D6384(int);
int fn_801DF5CC(int);
int fn_801DEF60(int);
void fn_801DF608(void*);
int fn_801E4444(void*);
void fn_801D18A8(int, int, void*, int, int);
void fn_801E59FC(const float*, unsigned char*);
void fn_801E5B84(void*, void*, void*, ...);
void fn_801E5890(const float*, void*, void*);

// Data outside this unit.
extern char lbl_801EDB08[];
extern char lbl_801EDB3C[];
struct CriGlobal {
    void** vtable;  // 0x0
    int refcount;   // 0x4
};
extern CriGlobal lbl_8022E658;
extern CriGlobal lbl_8022E660;
extern const float lbl_801EDBF0[];
extern const float lbl_801EDC58[];
extern const float lbl_8022E668[];
extern const float lbl_8022E68C[];
extern unsigned char lbl_80295B20[];
extern unsigned char lbl_80296F28[];
extern int lbl_80294894;
extern int lbl_80295B10;
extern int lbl_80295B14;
extern void* lbl_80295B18;
}

// Work-structure field access at retail byte offsets (macros so that they
// expand regardless of the inline depth).
#define I32AT(base, off) (*(int*)((char*)(base) + (off)))
#define PTRAT(base, off) (*(void**)((char*)(base) + (off)))
#define U8AT(base, off) (*((unsigned char*)(base) + (off)))
#define W(base, off) (*(unsigned int*)((char*)(base) + (off)))
#define LW(p) (*(unsigned int*)(p))
#define F32AT(base, off) (*(float*)((char*)(base) + (off)))
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

// Retail keeps every call between these functions out of line; mwcc would
// inline the small ones at the default depth.
#pragma inline_depth(0)

extern "C" {

// 0x801E3F30
void fn_801E3F30(void* arg0) {
    PTRAT(fn_801E2EA8(), 0x54) = arg0;
}

// 0x801E3F60: pump one server handle; returns whether the stream is not done.
int fn_801E3F60(void* arg0) {
    int handle = I32AT(arg0, 0x40);
    I32AT(arg0, 0x60) = 1;
    if (I32AT(arg0, 0x04) != 1) {
        I32AT(arg0, 0x60) = 0;
        return 0;
    }
    lbl_80295B18 = arg0;
    I32AT(arg0, 0x64) = 1;
    fn_801D7CC4(handle, &lbl_80295B18);
    I32AT(arg0, 0x64) = 0;
    if (I32AT(arg0, 0x08) == 0) {
        I32AT(arg0, 0x68) = 0;
    } else {
        I32AT(arg0, 0x68) = 1;
        fn_801E4444(arg0);
    }
    I32AT(arg0, 0x60) = 0;
    return fn_801D7DE4(handle) != 1;
}

// 0x801E4018
int mwPlyExecSvrHndl(void* arg0) {
    if (lbl_80294894 != 1) {
        return 0;
    }
    if (arg0 == 0) {
        fn_801DF184(lbl_801EDB3C);
        return 0;
    }
    if (I32AT(arg0, 0x04) != 1) {
        return 0;
    }
    if (I32AT(arg0, 0x60) == 1) {
        return 0;
    }
    if (I32AT(fn_801E2EA8(), 0x24) == 1) {
        return 0;
    }
    return fn_801E3F60(arg0);
}

// 0x801E40C0
int fn_801E40C0(void* arg0) {
    void (*callback)(int);
    int result;
    void* work;
    int i;
    void* elem;

    if (lbl_80294894 != 1) {
        return 0;
    }
    work = fn_801E2EA8();
    if (fn_801DF240((char*)work + 0x54) == 0) {
        return 0;
    }
    work = fn_801E2EA8();
    callback = (void (*)(int))PTRAT(work, 0x40);
    if (callback != 0) {
        callback(I32AT(work, 0x44));
    }
    elem = work;
    for (i = 0; i < 8; i++) {
        if ((char*)elem + 0x68 != 0) {
            mwPlyExecSvrHndl((char*)elem + 0x68);
        }
        elem = (char*)elem + 0x228;
    }
    PTRAT(fn_801E2EA8(), 0x54) = 0;
    result = fn_801D7D20() != 1;
    work = fn_801E2EA8();
    callback = (void (*)(int))PTRAT(work, 0x48);
    if (callback != 0) {
        callback(I32AT(work, 0x4C));
    }
    return result;
}

// 0x801E41A0
void fn_801E41A0() {
    void* work;

    lbl_80295B10 += 1;
    lbl_80295B14 += 1;
    if (lbl_80294894 == 1) {
        work = fn_801E2EA8();
        if (fn_801DF240((char*)work + 0x58) != 0) {
            if (lbl_80294894 == 1) {
                fn_801D7E0C();
            }
            PTRAT(work, 0x58) = 0;
        }
    }
}

// 0x801E4230
int fn_801E4230(void* arg0) {
    int result = 0;

    if (fn_801A5658() == 1 && I32AT(fn_801E2EA8(), 0x10) != 1) {
        result = fn_801E40C0(arg0);
    }
    return result;
}

// 0x801E4290
int fn_801E4290(void* arg0) {
    int result = 0;

    if (fn_801A5658() == 1) {
        if (I32AT(fn_801E2EA8(), 0x10) == 1) {
            result = fn_801E40C0(arg0);
        }
    } else {
        int token = fn_801DF2C4();
        void* work;

        lbl_80295B10 += 1;
        lbl_80295B14 += 1;
        if (lbl_80294894 == 1) {
            work = fn_801E2EA8();
            if (fn_801DF240((char*)work + 0x58) != 0) {
                if (lbl_80294894 == 1) {
                    fn_801D7E0C();
                }
                PTRAT(work, 0x58) = 0;
            }
        }
        fn_801DF2A4(token);
        result = fn_801E40C0(arg0);
    }
    return result;
}

// 0x801E4384
int fn_801E4384() {
    if (fn_801A5658() == 1) {
        int token = fn_801DF2C4();
        void* work;

        lbl_80295B10 += 1;
        lbl_80295B14 += 1;
        if (lbl_80294894 == 1) {
            work = fn_801E2EA8();
            if (fn_801DF240((char*)work + 0x58) != 0) {
                if (lbl_80294894 == 1) {
                    fn_801D7E0C();
                }
                PTRAT(work, 0x58) = 0;
            }
        }
        fn_801DF2A4(token);
    }
    return 0;
}


// 0x801E4444: per-frame state machine of one movie player.
int fn_801E4444(void* arg0) {
    int status;

    switch (I32AT(arg0, 0x08)) {
    case 1: {
        int handle = I32AT(arg0, 0x40);

        if (I32AT(arg0, 0x118) == 1) {
            int saved = fn_801DF280();

            if (fn_801DF48C(I32AT(arg0, 0x44)) == 2) {
                status = -1;
            } else {
                void* obj = PTRAT(arg0, 0x128);
                if (obj != 0) {
                    void** vt = *(void***)obj;
                    ((void (*)(void*, void**))vt[5])(obj, vt);
                }
                fn_801DF500(I32AT(arg0, 0x44), I32AT(arg0, 0x110),
                            I32AT(arg0, 0x11C), I32AT(arg0, 0x120),
                            I32AT(arg0, 0x124));
                if (fn_801DF4E0(I32AT(arg0, 0x44)) == -1) {
                    I32AT(arg0, 0x08) = 4;
                    fn_801E2AF8(-0x66);
                    fn_801DF184(lbl_801EDB08 + 0x5C, I32AT(arg0, 0x110));
                    status = -1;
                    I32AT(arg0, 0x118) = 0;
                } else {
                    MWSFCRE_SetSupplySj(arg0);
                    status = 1;
                }
            }
            if (status == 1) {
                I32AT(arg0, 0x118) = 0;
            }
            fn_801DF260(saved);
        }
        if (I32AT(arg0, 0x1EC) == 1) {
            void* sub = (char*)arg0 + 0x1EC;

            int stream = fn_801D895C(I32AT(arg0, 0x40));
            int state = fn_801E4A60(sub);
            if (stream == 3 && state == 2) {
                mwPlySfdStart(arg0);
                if ((signed char)U8AT(arg0, 0x72) == 0) {
                    fn_801E2F10(arg0, 0);
                }
                if (U8AT(arg0, 0x70) == 1 && fn_801CE3F4(I32AT(arg0, 0x40)) != 0) {
                    fn_801DF184(lbl_801EDB08 + 0x88);
                }
                if ((signed char)U8AT(arg0, 0x72) == 0) {
                    fn_801E49D4(sub, 0);
                }
            }
        } else if (fn_801D895C(I32AT(arg0, 0x40)) == 3) {
            mwPlySfdStart(arg0);
            if ((signed char)U8AT(arg0, 0x72) == 0) {
                fn_801E2F10(arg0, 0);
            }
            if (U8AT(arg0, 0x70) == 1 && fn_801CE3F4(I32AT(arg0, 0x40)) != 0) {
                fn_801DF184(lbl_801EDB08 + 0x88);
            }
        }
        status = fn_801D895C(handle);
        if (status == 4 || status == 6) {
            I32AT(arg0, 0x08) = 2;
        }
        break;
    }
    case 2: {
        int handle = I32AT(arg0, 0x40);

        if ((signed char)U8AT(arg0, 0x71) == 1 && fn_801A954C(I32AT(arg0, 0x4C)) == 0) {
            if (fn_801D6384(handle) != 0) {
                fn_801DF184(lbl_801EDB08 + 0xB4);
            }
            U8AT(arg0, 0x71) = 0;
        }
        if (fn_801D895C(handle) == 6) {
            I32AT(arg0, 0x08) = 3;
        }
        break;
    }
    }
    if (I32AT(arg0, 0x44) != 0 && fn_801DF5CC(I32AT(arg0, 0x44)) != 0) {
        I32AT(arg0, 0x08) = 4;
    }
    if (I32AT(arg0, 0x4C) != 0 && fn_801DEF60(I32AT(arg0, 0x4C)) == 1) {
        I32AT(arg0, 0x08) = 4;
    }
    fn_801DF608(arg0);
    return 0;
}

// 0x801E471C: release one SFD handle and drop a reference on the CRI object.
void fn_801E471C(void* arg0) {
    CriGlobal* global = &lbl_8022E658;
    void* obj;

    if (global->vtable != 0 && I32AT(arg0, 0x00) == 1 && PTRAT(arg0, 0x14) != 0) {
        obj = PTRAT(arg0, 0x14);
        void** owner = (void**)PTRAT(obj, 0x0C);
        if (obj != 0) {
            if (global->vtable != 0 && I32AT(obj, 0x00) == 1 && PTRAT(obj, 0x14) != 0) {
                if (global->vtable != 0) {
                    void (*release)(void*) = (void (*)(void*))global->vtable[6];
                    if (release != 0) {
                        release(PTRAT(obj, 0x14));
                    }
                }
            }
            I32AT(arg0, 0x00) = 0;
            if (obj != 0 && global->vtable != 0) {
                void (*destroy)(void*) = (void (*)(void*))global->vtable[4];
                if (destroy != 0) {
                    destroy(obj);
                }
            }
            void** vt = (void**)*owner;
            ((void (*)(void**, void**))vt[3])(owner, vt);
            PTRAT(arg0, 0x14) = 0;
            if (global->vtable != 0 && global->refcount != 0) {
                if (--global->refcount == 0) {
                    void (*shutdown)() = (void (*)())global->vtable[1];
                    if (shutdown != 0) {
                        shutdown();
                    }
                }
            }
        }
    }
}

// 0x801E48AC
void fn_801E48AC(void* arg0) {
    CriGlobal* global = &lbl_8022E658;
    int handle = I32AT(arg0, 0x40);
    void* obj = PTRAT(arg0, 0x200);
    void** owner = (void**)PTRAT(arg0, 0x1F8);
    int sub = I32AT(arg0, 0x1FC);

    if (global->vtable != 0 && I32AT(arg0, 0x1EC) == 1 && obj != 0) {
        if (obj != 0) {
            if (global->vtable != 0 && I32AT(obj, 0x00) == 1 && PTRAT(obj, 0x14) != 0) {
                if (global->vtable != 0) {
                    void (*release)(void*) = (void (*)(void*))global->vtable[6];
                    if (release != 0) {
                        release(PTRAT(obj, 0x14));
                    }
                }
            }
        }
        void** vt = (void**)*owner;
        ((void (*)(void**, void**))vt[5])(owner, vt);
        fn_801D18A8(handle, sub + 0xC0, owner, 0, 0);
    }
}

// 0x801E49D4
void fn_801E49D4(void* arg0, int unused) {
    CriGlobal* global = &lbl_8022E658;

    if (global->vtable != 0 && I32AT(arg0, 0x00) == 1 && PTRAT(arg0, 0x14) != 0) {
        if (global->vtable != 0) {
            void (*fn)(void*) = (void (*)(void*))global->vtable[9];
            if (fn != 0) {
                fn(PTRAT(arg0, 0x14));
            }
        }
    }
}

// 0x801E4A60
int fn_801E4A60(void* arg0) {
    CriGlobal* global = &lbl_8022E658;
    int result = 0;

    if (!(global->vtable != 0 && I32AT(arg0, 0x00) == 1 && PTRAT(arg0, 0x14) != 0)) {
        return 0;
    }
    if (global->vtable != 0) {
        int (*fn)(void*) = (int (*)(void*))global->vtable[7];
        if (fn != 0) {
            result = fn(PTRAT(arg0, 0x14));
        }
    }
    return result;
}

// 0x801E4B00
void fn_801E4B00(void* arg0) {
    CriGlobal* global = &lbl_8022E658;

    if (global->vtable != 0 && I32AT(arg0, 0x00) == 1 && PTRAT(arg0, 0x14) != 0) {
        if (global->vtable != 0) {
            void (*fn)(void*) = (void (*)(void*))global->vtable[6];
            if (fn != 0) {
                fn(PTRAT(arg0, 0x14));
            }
        }
    }
}

// 0x801E4B8C
void fn_801E4B8C(void* arg0) {
    CriGlobal* global = &lbl_8022E658;

    if (global->vtable != 0 && I32AT(arg0, 0x00) == 1 && PTRAT(arg0, 0x14) != 0) {
        if (global->vtable != 0) {
            void (*fn)(void*, void*) = (void (*)(void*, void*))global->vtable[5];
            if (fn != 0) {
                fn(PTRAT(arg0, 0x14), PTRAT(arg0, 0x0C));
            }
        }
    }
}

// 0x801E52E8: build the five 256-entry YUV/colour planes.
void fn_801E52E8() {
    float* p0 = (float*)lbl_80295B20;
    float* p400 = p0 + 0x100;
    float* p800 = p400 + 0x100;
    float* pC00 = p800 + 0x100;
    float* p1000 = pC00 + 0x100;
    int i;

    PTRAT(lbl_80295B20, 0x1400) = *(void**)&lbl_8022E660;  // its first word, a string pointer
    for (i = 0; i < 0x100; i++) {
        int t = i - 0x10;
        int u = i - 0x80;

        *pC00 = lbl_801EDBF0[0x3C / 4] * (float)u;
        pC00++;
        *p800 = lbl_801EDBF0[0x38 / 4] * (float)u;
        p800++;
        *p1000 = lbl_801EDBF0[0x4C / 4] * (float)t;
        p1000++;
        *p0 = lbl_801EDBF0[0x48 / 4] * (float)u;
        p0++;
        *p400 = lbl_801EDBF0[0x44 / 4] * (float)u;
        p400++;
    }
}



// 0x801E4C1C: YUV 4:2:0 to RGB conversion, two output rows per pass.
// The retail dcbt prefetch hints are omitted (they do not affect behaviour).
void fn_801E4C1C(unsigned char* arg0, unsigned char* arg1, unsigned char* arg2) {
    s32 temp_r19;
    s32 temp_r20;
    s32 temp_r21;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r22_3;
    s32 temp_r22_4;
    s32 temp_r22_5;
    s32 temp_r22_6;
    s32 temp_r22_7;
    s32 temp_r22_8;
    s32 temp_r4;
    unsigned char* temp_r6;
    unsigned char* temp_r7;
    unsigned char* temp_r8;
    u32 temp_r12;
    unsigned char* temp_r12_2;
    u32 temp_r15;
    u32 temp_r18;
    u32 temp_r24;
    u32 temp_r24_2;
    u32 temp_r25;
    u32 temp_r25_2;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r26_3;
    u32 temp_r26_4;
    unsigned char* temp_r31;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 var_r12;
    u32 var_r16;
    u32 var_r9;
    u32 var_r9_2;
    unsigned char* temp_r29;
    unsigned char* var_r10;
    unsigned char* var_r11;
    unsigned char* var_r27;
    unsigned char* var_r28;
    unsigned char* var_r29;
    unsigned char* var_r30;

    temp_r6 = arg2 + 0x400;
    temp_r7 = temp_r6 + 0x400;
    var_r12 = W(arg1, 0xC);
    var_r30 = (unsigned char*)(W(arg0, 0x0) - 4);
    var_r29 = var_r30 + (W(arg0, 0xC) & 0xFFFFFFFC);
    temp_r8 = temp_r7 + 0x400;
    var_r28 = (unsigned char*)(W(arg0, 0x4) - 4);
    var_r27 = (unsigned char*)(W(arg0, 0x8) - 4);
    var_r10 = (unsigned char*)(W(arg1, 0x0) - 4);
    if (var_r12 == 0) {
        var_r12 = 0x280;
    }
    W(arg1, 0xC) = var_r12;
    var_r9 = W(arg1, 0x18);
    if (var_r9 == 0) {
        var_r9 = 0x1E0;
    }
    W(arg1, 0x18) = var_r9;
    var_r9_2 = W(arg0, 0xC);
    temp_r12 = W(arg1, 0xC);
    if (var_r9_2 > temp_r12) {
        var_r9_2 = temp_r12;
    } else {
        var_r10 += (temp_r12 - W(arg1, 0x4)) & 0x7FFFFFFC;
    }
    var_r16 = W(arg1, 0x8);
    temp_r15 = W(arg1, 0x18);
    if (var_r16 > temp_r15) {
        var_r16 = temp_r15;
    } else {
        var_r10 += (W(arg1, 0xC) * (temp_r15 - (var_r16 * W(arg1, 0x10)))) & 0xFFFFFFFC;
    }
    temp_r18 = W(arg1, 0xC);
    temp_r4 = W(arg1, 0x10);
    temp_r20 = ((((s32) W(arg0, 0xC) / 4) * 2) - ((s32) var_r9_2 / 4)) * 4;
    temp_r21 = ((s32) (W(arg0, 0x10) - ((s32) ((var_r9_2 >> 0x1FU) + var_r9_2) >> 1)) / 4) * 4;
    var_r11 = var_r10 + ((temp_r18 * temp_r4 * 2) & 0xFFFFFFFC);
    temp_r31 = var_r10 + (temp_r4 * ((temp_r18 >> 1U) * var_r16) * 4);
    temp_r19 = (((temp_r4 * (temp_r18 * 2)) - var_r9_2) * 2) & 0xFFFFFFFC;
loop_15:
    if (temp_r31 > var_r10) {
        temp_r12_2 = var_r10 + ((var_r9_2 * 2) & 0x7FFFFFFC);
loop_13:
        if (temp_r12_2 > var_r10) {
            temp_r3 = W(var_r30, 0x4);
            temp_r25 = W(var_r28, 0x4);
            temp_r24 = W(var_r27, 0x4);
            temp_r26 = W(var_r29, 0x4);
            temp_r22 = LW(temp_r7 + ((temp_r25 >> 0x16U) & 0x3FC)) | LW(temp_r8 + ((temp_r24 >> 0x16U) & 0x3FC));
            W(var_r10, 0x4) = (s32) (LW(arg2 + ((temp_r3 >> 0x16U) & 0x3FC)) | temp_r22 | LW(temp_r6 + ((temp_r3 >> 0xEU) & 0x3FC)));
            W(var_r11, 0x4) = (s32) (LW(arg2 + ((temp_r26 >> 0x16U) & 0x3FC)) | temp_r22 | LW(temp_r6 + ((temp_r26 >> 0xEU) & 0x3FC)));
            temp_r22_2 = LW(temp_r7 + ((temp_r25 >> 0xEU) & 0x3FC)) | LW(temp_r8 + ((temp_r24 >> 0xEU) & 0x3FC));
            W(var_r10, 0x8) = (s32) (LW(arg2 + ((temp_r3 >> 6U) & 0x3FC)) | temp_r22_2 | LW(temp_r6 + ((temp_r3 * 4) & 0x3FC)));
            W(var_r11, 0x8) = (s32) (LW(arg2 + ((temp_r26 >> 6U) & 0x3FC)) | temp_r22_2 | LW(temp_r6 + ((temp_r26 * 4) & 0x3FC)));
            temp_r3_2 = W(var_r30, 0x8);
            temp_r26_2 = W(var_r29, 0x8);
            temp_r29 = var_r29 + 8;
            temp_r22_3 = LW(temp_r7 + ((temp_r25 >> 6U) & 0x3FC)) | LW(temp_r8 + ((temp_r24 >> 6U) & 0x3FC));
            W(var_r10, 0xC) = (s32) (LW(arg2 + ((temp_r3_2 >> 0x16U) & 0x3FC)) | temp_r22_3 | LW(temp_r6 + ((temp_r3_2 >> 0xEU) & 0x3FC)));
            W(var_r11, 0xC) = (s32) (LW(arg2 + ((temp_r26_2 >> 0x16U) & 0x3FC)) | temp_r22_3 | LW(temp_r6 + ((temp_r26_2 >> 0xEU) & 0x3FC)));
            temp_r22_4 = LW(temp_r7 + ((u8) temp_r25 * 4)) | LW(temp_r8 + ((temp_r24 * 4) & 0x3FC));
            W(var_r10, 0x10) = (s32) (LW(arg2 + ((temp_r3_2 >> 6U) & 0x3FC)) | temp_r22_4 | LW(temp_r6 + ((temp_r3_2 * 4) & 0x3FC)));
            W(var_r11, 0x10) = (s32) (LW(arg2 + ((temp_r26_2 >> 6U) & 0x3FC)) | temp_r22_4 | LW(temp_r6 + ((temp_r26_2 * 4) & 0x3FC)));
            temp_r3_3 = W(var_r30, 0xC);
            temp_r25_2 = W(var_r28, 0x8);
            var_r28 += 8;
            temp_r24_2 = W(var_r27, 0x8);
            var_r27 += 8;
            temp_r26_3 = W(temp_r29, 0x4);
            temp_r22_5 = LW(temp_r7 + ((temp_r25_2 >> 0x16U) & 0x3FC)) | LW(temp_r8 + ((temp_r24_2 >> 0x16U) & 0x3FC));
            W(var_r10, 0x14) = (s32) (LW(arg2 + ((temp_r3_3 >> 0x16U) & 0x3FC)) | temp_r22_5 | LW(temp_r6 + ((temp_r3_3 >> 0xEU) & 0x3FC)));
            W(var_r11, 0x14) = (s32) (LW(arg2 + ((temp_r26_3 >> 0x16U) & 0x3FC)) | temp_r22_5 | LW(temp_r6 + ((temp_r26_3 >> 0xEU) & 0x3FC)));
            temp_r22_6 = LW(temp_r7 + ((temp_r25_2 >> 0xEU) & 0x3FC)) | LW(temp_r8 + ((temp_r24_2 >> 0xEU) & 0x3FC));
            W(var_r10, 0x18) = (s32) (LW(arg2 + ((temp_r3_3 >> 6U) & 0x3FC)) | temp_r22_6 | LW(temp_r6 + ((temp_r3_3 * 4) & 0x3FC)));
            W(var_r11, 0x18) = (s32) (LW(arg2 + ((temp_r26_3 >> 6U) & 0x3FC)) | temp_r22_6 | LW(temp_r6 + ((temp_r26_3 * 4) & 0x3FC)));
            temp_r3_4 = W(var_r30, 0x10);
            var_r30 += 0x10;
            temp_r26_4 = W(temp_r29, 0x8);
            var_r29 = temp_r29 + 8;
            temp_r22_7 = LW(temp_r7 + ((temp_r25_2 >> 6U) & 0x3FC)) | LW(temp_r8 + ((temp_r24_2 >> 6U) & 0x3FC));
            W(var_r10, 0x1C) = (s32) (LW(arg2 + ((temp_r3_4 >> 0x16U) & 0x3FC)) | temp_r22_7 | LW(temp_r6 + ((u8) (temp_r3_4 >> 0x10U) * 4)));
            W(var_r11, 0x1C) = (s32) (LW(arg2 + ((temp_r26_4 >> 0x16U) & 0x3FC)) | temp_r22_7 | LW(temp_r6 + ((temp_r26_4 >> 0xEU) & 0x3FC)));
            temp_r22_8 = LW(temp_r7 + ((temp_r25_2 * 4) & 0x3FC)) | LW(temp_r8 + ((temp_r24_2 * 4) & 0x3FC));
            W(var_r10, 0x20) = (s32) (LW(arg2 + ((temp_r3_4 >> 6U) & 0x3FC)) | temp_r22_8 | LW(temp_r6 + ((temp_r3_4 * 4) & 0x3FC)));
            W(var_r11, 0x20) = (s32) (LW(arg2 + ((temp_r26_4 >> 6U) & 0x3FC)) | temp_r22_8 | LW(temp_r6 + ((temp_r26_4 * 4) & 0x3FC)));
            var_r10 += 0x20;
            var_r11 += 0x20;
            goto loop_13;
        }
        var_r10 += temp_r19;
        var_r11 += temp_r19;
        var_r30 += temp_r20;
        var_r29 += temp_r20;
        var_r28 += temp_r21;
        var_r27 += temp_r21;
        goto loop_15;
    }
}

// 0x801E5040: YUV to RGB555-style conversion.
// The retail dcbt prefetch hints are omitted (they do not affect behaviour).
void fn_801E5040(unsigned char* arg0, unsigned char* arg1) {
    s32 temp_r10;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r25_3;
    s32 temp_r25_4;
    s32 temp_r25_5;
    s32 temp_r25_6;
    s32 temp_r25_7;
    s32 temp_r25_8;
    s32 temp_r28_2;
    s32 temp_r3;
    s32 temp_r4;
    u32 temp_r12;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r27;
    u32 temp_r27_2;
    u32 temp_r28;
    unsigned char* temp_r28_3;
    u32 temp_r29;
    u32 temp_r29_2;
    unsigned char* temp_r29_3;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r30_3;
    u32 temp_r30_4;
    u32 temp_r31;
    u32 temp_r31_2;
    u32 temp_r31_3;
    u32 temp_r31_4;
    u32 var_r10;
    u32 var_r24;
    unsigned char* temp_r7;
    unsigned char* var_r12;
    unsigned char* var_r5;
    unsigned char* var_r6;
    unsigned char* var_r7;
    unsigned char* var_r8;
    unsigned char* var_r9;

    var_r10 = W(arg0, 0xC);
    temp_r12 = W(arg1, 0xC);
    var_r6 = ((unsigned char*)W(arg0, 0x0)) - 4;
    var_r7 = var_r6 + (var_r10 & 0xFFFFFFFC);
    var_r8 = ((unsigned char*)W(arg0, 0x4)) - 4;
    var_r9 = ((unsigned char*)W(arg0, 0x8)) - 4;
    var_r5 = ((unsigned char*)W(arg1, 0x0)) - 4;
    if (var_r10 > temp_r12) {
        var_r10 = temp_r12;
    } else {
        var_r5 += (temp_r12 - W(arg1, 0x4)) & 0x7FFFFFFC;
    }
    temp_r29 = W(arg1, 0x8);
    temp_r28 = W(arg1, 0x18);
    if (temp_r29 > temp_r28) {
        var_r24 = temp_r28;
    } else {
        var_r24 = temp_r29;
        var_r5 += (W(arg1, 0xC) * (temp_r28 - (temp_r29 * W(arg1, 0x10)))) & 0xFFFFFFFC;
    }
    temp_r29_2 = W(arg1, 0xC);
    temp_r28_2 = W(arg1, 0x10);
    var_r12 = var_r5 + ((temp_r29_2 * temp_r28_2 * 2) & 0xFFFFFFFC);
    temp_r29_3 = var_r5 + (temp_r28_2 * ((temp_r29_2 >> 1U) * var_r24) * 4);
    temp_r3 = ((s32) (W(arg0, 0x10) - ((s32) ((var_r10 >> 0x1FU) + var_r10) >> 1)) / 4) * 4;
    temp_r10 = (((temp_r28_2 * (temp_r29_2 * 2)) - var_r10) * 2) & 0xFFFFFFFC;
    temp_r4 = ((((s32) W(arg0, 0xC) / 4) * 2) - ((s32) var_r10 / 4)) * 4;
loop_11:
    if (temp_r29_3 > var_r5) {
        temp_r28_3 = var_r5 + ((var_r10 * 2) & 0x7FFFFFFC);
loop_9:
        if (temp_r28_3 > var_r5) {
            temp_r27 = W(var_r8, 0x4);
            temp_r26 = W(var_r9, 0x4);
            temp_r30 = W(var_r6, 0x4);
            temp_r25 = ((temp_r27 >> 8U) & 0xFF0000 & ~0xFF) | (temp_r26 >> 0x18U);
            temp_r31 = W(var_r7, 0x4);
            W(var_r5, 0x4) = (s32) ((((temp_r25 & ~0xFF000000) | (temp_r30 & 0xFF000000)) & ~0xFF00) | ((temp_r30 >> 8U) & 0xFF00));
            W(var_r12, 0x4) = (s32) ((((temp_r25 & ~0xFF000000) | (temp_r31 & 0xFF000000)) & ~0xFF00) | ((temp_r31 >> 8U) & 0xFF00));
            temp_r25_2 = (temp_r27 & 0xFF0000 & ~0xFF) | ((temp_r26 >> 0x10U) & 0xFF);
            temp_r30_2 = W(var_r6, 0x8);
            temp_r31_2 = W(var_r7, 0x8);
            temp_r7 = var_r7 + 8;
            W(var_r5, 0x8) = (s32) ((((temp_r25_2 & ~0xFF000000) | ((temp_r30 << 0x10) & 0xFF000000)) & ~0xFF00) | ((temp_r30 << 8) & 0xFF00));
            temp_r25_3 = ((temp_r27 << 8) & 0xFF0000 & ~0xFF) | ((temp_r26 >> 8U) & 0xFF);
            W(var_r12, 0x8) = (s32) ((((temp_r25_2 & ~0xFF000000) | ((temp_r31 << 0x10) & 0xFF000000)) & ~0xFF00) | ((temp_r31 << 8) & 0xFF00));
            W(var_r5, 0xC) = (s32) ((((temp_r25_3 & ~0xFF000000) | (temp_r30_2 & 0xFF000000)) & ~0xFF00) | ((temp_r30_2 >> 8U) & 0xFF00));
            W(var_r12, 0xC) = (s32) ((((temp_r25_3 & ~0xFF000000) | (temp_r31_2 & 0xFF000000)) & ~0xFF00) | ((temp_r31_2 >> 8U) & 0xFF00));
            temp_r25_4 = ((temp_r27 << 0x10) & 0xFF0000 & ~0xFF) | (temp_r26 & 0xFF);
            W(var_r5, 0x10) = (s32) ((((temp_r25_4 & ~0xFF000000) | ((temp_r30_2 << 0x10) & 0xFF000000)) & ~0xFF00) | ((temp_r30_2 << 8) & 0xFF00));
            W(var_r12, 0x10) = (s32) ((((temp_r25_4 & ~0xFF000000) | ((temp_r31_2 << 0x10) & 0xFF000000)) & ~0xFF00) | ((temp_r31_2 << 8) & 0xFF00));
            temp_r27_2 = W(var_r8, 0x8);
            var_r8 += 8;
            temp_r26_2 = W(var_r9, 0x8);
            var_r9 += 8;
            temp_r30_3 = W(var_r6, 0xC);
            temp_r25_5 = ((temp_r27_2 >> 8U) & 0xFF0000 & ~0xFF) | (temp_r26_2 >> 0x18U);
            temp_r31_3 = W(temp_r7, 0x4);
            W(var_r5, 0x14) = (s32) ((((temp_r25_5 & ~0xFF000000) | (temp_r30_3 & 0xFF000000)) & ~0xFF00) | ((temp_r30_3 >> 8U) & 0xFF00));
            W(var_r12, 0x14) = (s32) ((((temp_r25_5 & ~0xFF000000) | (temp_r31_3 & 0xFF000000)) & ~0xFF00) | ((temp_r31_3 >> 8U) & 0xFF00));
            temp_r25_6 = (temp_r27_2 & 0xFF0000 & ~0xFF) | ((temp_r26_2 >> 0x10U) & 0xFF);
            temp_r30_4 = W(var_r6, 0x10);
            var_r6 += 0x10;
            temp_r31_4 = W(temp_r7, 0x8);
            var_r7 = temp_r7 + 8;
            W(var_r5, 0x18) = (s32) ((((temp_r25_6 & ~0xFF000000) | ((temp_r30_3 << 0x10) & 0xFF000000)) & ~0xFF00) | ((temp_r30_3 << 8) & 0xFF00));
            temp_r25_7 = ((temp_r27_2 << 8) & 0xFF0000 & ~0xFF) | ((temp_r26_2 >> 8U) & 0xFF);
            W(var_r12, 0x18) = (s32) ((((temp_r25_6 & ~0xFF000000) | ((temp_r31_3 << 0x10) & 0xFF000000)) & ~0xFF00) | ((temp_r31_3 << 8) & 0xFF00));
            W(var_r5, 0x1C) = (s32) ((((temp_r25_7 & ~0xFF000000) | (temp_r30_4 & 0xFF000000)) & ~0xFF00) | ((temp_r30_4 >> 8U) & 0xFF00));
            W(var_r12, 0x1C) = (s32) ((((temp_r25_7 & ~0xFF000000) | (temp_r31_4 & 0xFF000000)) & ~0xFF00) | ((temp_r31_4 >> 8U) & 0xFF00));
            temp_r25_8 = ((temp_r27_2 << 0x10) & 0xFF0000 & ~0xFF) | (temp_r26_2 & 0xFF);
            W(var_r5, 0x20) = (s32) ((((temp_r25_8 & ~0xFF000000) | ((temp_r30_4 << 0x10) & 0xFF000000)) & ~0xFF00) | ((temp_r30_4 << 8) & 0xFF00));
            W(var_r12, 0x20) = (s32) ((((temp_r25_8 & ~0xFF000000) | ((temp_r31_4 << 0x10) & 0xFF000000)) & ~0xFF00) | ((temp_r31_4 << 8) & 0xFF00));
            var_r5 += 0x20;
            var_r12 += 0x20;
            goto loop_9;
        }
        var_r5 += temp_r10;
        var_r12 += temp_r10;
        var_r6 += temp_r4;
        var_r7 += temp_r4;
        var_r8 += temp_r3;
        var_r9 += temp_r3;
        goto loop_11;
    }
}


// 0x801E53F4: convert one 256-pixel block from the YUV planes into three
// float output planes (Y, U, V scaled by the coefficients computed in
// lbl_80296F28+0x24).
void fn_801E53F4(int arg0) {
    unsigned char* base = lbl_80296F28;
    unsigned char* srcY = base + 0x254;
    unsigned char* srcU = base + 0x154;
    unsigned char* srcV = base + 0x54;
    float* coef = (float*)(base + 0x24);
    int i;

    I32AT(base, 0x50) = arg0;
    I32AT(base, 0x4C) = arg0 + 0x1000;
    I32AT(base, 0x48) = arg0 + 0x2000;
    fn_801E5B84(base + 0x254, base + 0x154, base + 0x54, (void*)(arg0 + 0x1000));
    fn_801E59FC(lbl_8022E668, base + 0x24);
    for (i = 0; i < 0x100; i++) {
        float* outY = (float*)I32AT(base, 0x50);
        float* outU = (float*)I32AT(base, 0x4C);
        float* outV = (float*)I32AT(base, 0x48);
        int off = i * 4;

        outY[off + 1] = coef[0] * (float)srcY[i];
        outY[off + 2] = coef[3] * (float)srcY[i];
        outY[off + 3] = coef[6] * (float)srcY[i];
        outY[off + 0] = 255.0f;
        outU[off + 1] = coef[1] * ((float)srcU[i] - 128.0f);
        outU[off + 2] = coef[4] * ((float)srcU[i] - 128.0f);
        outU[off + 3] = coef[7] * ((float)srcU[i] - 128.0f);
        outV[off + 1] = coef[2] * ((float)srcV[i] - 128.0f);
        outV[off + 2] = coef[5] * ((float)srcV[i] - 128.0f);
        outV[off + 3] = coef[8] * ((float)srcV[i] - 128.0f);
    }
}

// 0x801E561C: convert one 256-pixel block into four packed byte planes.
void fn_801E561C(unsigned char* arg0) {
    unsigned char* base = lbl_80296F28;
    unsigned char* srcY = base + 0x254;
    unsigned char* srcU = base + 0x154;
    unsigned char* srcV = base + 0x54;
    unsigned int* out0 = (unsigned int*)arg0;
    unsigned int* out1 = (unsigned int*)(arg0 + 0x400);
    unsigned int* out2 = (unsigned int*)(arg0 + 0x800);
    unsigned int* out3 = (unsigned int*)(arg0 + 0xC00);
    int i;

    fn_801E5B84(base + 0x254, base + 0x154, base + 0x54);
    fn_801E59FC(lbl_8022E668, base + 0x24);
    fn_801E5890(lbl_8022E68C, base + 0x24, base);
    for (i = 0; i < 0x100; i++) {
        float y = F32AT(base, 0x00) * (float)srcY[i] + lbl_801EDC58[4];
        float u;
        float v;

        if (y < lbl_801EDC58[5]) {
            y = lbl_801EDC58[5];
        }
        if (y > 255.0f) {
            y = 255.0f;
        }
        out0[i] = (unsigned int)y << 24;
        out1[i] = (unsigned int)y << 8;
        u = lbl_801EDC58[6] + (F32AT(base, 0x10) * (float)srcU[i] - lbl_801EDC58[1] * F32AT(base, 0x10));
        if (u < lbl_801EDC58[5]) {
            u = lbl_801EDC58[5];
        }
        if (u > 255.0f) {
            u = 255.0f;
        }
        out2[i] = (unsigned int)u << 16;
        v = lbl_801EDC58[6] + (F32AT(base, 0x20) * (float)srcV[i] - lbl_801EDC58[1] * F32AT(base, 0x20));
        if (v < lbl_801EDC58[5]) {
            v = lbl_801EDC58[5];
        }
        if (v > 255.0f) {
            v = 255.0f;
        }
        out3[i] = (unsigned int)v;
    }
}

} // extern "C"
