// REL unit .text 0x1C9A88..0x1CA3D4 (from tu_1c9a88).
//
// fn_1_1C9A88(name):
//   static ext init: lbl_1_bss_4F7D4 (s8) == 0 -> set 1 and
//   lbl_1_bss_4F7D0 = &lbl_1_data_2651C (".igb").
//   if strstr(name, &lbl_1_data_26524 ".") == NULL:
//     if (u32)(strlen(name) + strlen(ext)) < 0x20:
//       copy name+ext into 0x20 stack buf, path = buf
//     else return 0
//   else path = name.
//   obj = fn_1_8E94(path); return obj ? *(s32*)(obj+0xC) : 0.
//
// fn_1_1C9B70(void):
//   base = lbl_1_data_26528; mgr = fn_1_6EE4(*(void**)lbl_1_bss_E78,
//   base+0x118); if mgr == NULL return.
//   if fn_1_1796E8(mgr) < 1U || fn_1_179734(mgr) != 2U:
//     fn_1_179630(mgr, -1); slotC2(*mgr, mgr)  (vtable+0x2C)
//   else rows: r28 = base+0xBC, r27 = base+0xF0, g4 = lbl_1_bss_4FD90,
//     def = &lbl_80239B10 (float[3] defaults).
//     for i in [0, fn_1_1796E8(mgr)):
//       fn_1_179B38(mgr, i, 0, nameBuf, 0x28);
//       fn_1_179B38(mgr, i, 1, valBuf, 0x28);
//       20-entry strcmp(nameBuf, base+nameOff) chain; each does
//       sscanf(valBuf, base+fmtOff, &tmp) == count ? tmp : 0 and
//       stores to r28/r27/base/g4 at the offsets in the code.
//       (fmt +0x104 = int/sscanf %d style -> s32 stores; +0x108 =
//       float -> stfs; +0x10C = vec3.) Entry +0x2A8 stores the
//       vec3 (or def defaults) to g4+4/+8/+C and 0.0f to g4+0x10.
//     fn_1_179630(mgr, -1); slotC2(*mgr, mgr).
//   *(u8*)(base+0xBC) = 1.
//
// fn_1_1CA240(arg0, arg1): init arg0 fields to 0 (arg0+0 = arg1),
//   *(s32*)(lbl_1_bss_4FDB4+4) = *(s32*)(lbl_1_bss_4FDB4+8) = 0xFFFF.
//   cnt1 = *(s32*)(lbl_1_data_265E4+4) -> arg0+0x1C;
//   *(void**)(arg0+0x18) = fn_1_1B8D58(cnt1*4);
//   loop cnt1: p = fn_1_1B8D58(0x20); if p p = fn_1_1CB888(p);
//     store at arg0+0x18 array (stride 4).
//   *(void**)(arg0+0x24) = fn_1_1B8D58(*(s32*)(265E4+8) * 0x10);
//   *(arg0+0x28) = 0; cnt2 = *(s32*)(265E4+0x30) -> arg0+0x30;
//   *(void**)(arg0+0x2C) = fn_1_1B8D58(cnt2*4);
//   loop cnt2: p = fn_1_1B8D58(0x10); if p *(s32*)p = 0; store at
//     arg0+0x2C array.
//   p = fn_1_1B8D58(0x18); if p { *(s32*)p = *(s32*)(p+4) =
//     *(s32*)(p+8) = 0; } -> arg0+0x38.
//   p = fn_1_1B8D58(0xC); if p p = fn_1_1CC468(p); -> arg0+0x3C.
//   return arg0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char* lbl_1_bss_4F7D0;
extern u8 lbl_1_bss_4F7D4;
extern void* lbl_1_bss_E78;
extern char lbl_1_bss_4FD90[];
extern char lbl_1_bss_4FDB4[];
extern char lbl_1_data_2651C[];
extern char lbl_1_data_26524[];
extern char lbl_1_data_26528[];
extern char lbl_1_data_265E4[];
extern f32 lbl_80239B10[];
void* fn_1_8E94(const char* a);
void* fn_1_1B8D58(s32 size);
void* fn_1_1CB888(void* a);
void* fn_1_1CC468(void* a);
void*** fn_1_6EE4(void* a, const char* b);
u32 fn_1_1796E8(void*** a);
u32 fn_1_179734(void*** a);
void fn_1_179630(void*** a, s32 b);
void fn_1_179B38(void*** a, s32 b, s32 c, char* d, s32 e);
s32 sscanf(const char* a, const char* b, ...);
s32 strcmp(const char* a, const char* b);
u32 strlen(const char* a);
char* strcpy(char* a, const char* b);
char* strcat(char* a, const char* b);
char* strstr(const char* a, const char* b);
}

extern "C" s32 fn_1_1C9A88(const char* arg0) {
    char buf[0x20];
    const char* path;
    void* obj;

    if ((s32)(signed char)lbl_1_bss_4F7D4 == 0) {
        lbl_1_bss_4F7D4 = 1;
        lbl_1_bss_4F7D0 = lbl_1_data_2651C;
    }
    if (strstr(arg0, lbl_1_data_26524) == 0) {
        u32 lenExt = strlen(lbl_1_bss_4F7D0);

        if ((u32)(strlen(arg0) + lenExt) < 0x20U) {
            strcpy(buf, arg0);
            strcat(buf, lbl_1_bss_4F7D0);
            path = buf;
        } else {
            return 0;
        }
    } else {
        path = arg0;
    }
    obj = fn_1_8E94(path);
    if (obj == 0) {
        return 0;
    }
    return *(s32*)((char*)obj + 0xC);
}

extern "C" void fn_1_1C9B70(void) {
    char* base = lbl_1_data_26528;
    char* r28 = base + 0xBC;
    char* r27 = base + 0xF0;
    char* g4 = lbl_1_bss_4FD90;
    f32* def = lbl_80239B10;
    void*** mgr = fn_1_6EE4(lbl_1_bss_E78, base + 0x118);
    char nameBuf[0x28];
    char valBuf[0x28];
    s32 i5C;
    s32 i58;
    s32 i54;
    s32 i50;
    f32 f4C;
    f32 f48;
    f32 f44;
    f32 f40;
    f32 f3C;
    f32 f38;
    f32 f34;
    s32 i30;
    s32 i2C;
    s32 i28;
    f32 f24;
    f32 f20;
    f32 f1C;
    s32 i18;
    f32 v8;
    f32 vC;
    f32 v10;
    f32 f14;
    s32 idx;

    if (mgr == 0) {
        return;
    }
    if (fn_1_1796E8(mgr) < 1U || fn_1_179734(mgr) != 2U) {
        void** tmp;

        fn_1_179630(mgr, -1);
        tmp = *mgr;
        ((void (*)(void*, void***))(*(void***)tmp)[0x2C / 4])(tmp, mgr);
    } else {
        for (idx = 0; idx < (s32)fn_1_1796E8(mgr); idx++) {
            fn_1_179B38(mgr, idx, 0, nameBuf, 0x28);
            fn_1_179B38(mgr, idx, 1, valBuf, 0x28);
            if (strcmp(nameBuf, base + 0x12C) == 0) {
                s32 v;

                if (sscanf(valBuf, base + 0x104, &i5C) == 1) {
                    v = i5C;
                } else {
                    v = 0;
                }
                *(s32*)(r28 + 0x4) = v;
            } else if (strcmp(nameBuf, base + 0x138) == 0) {
                s32 v;

                if (sscanf(valBuf, base + 0x104, &i58) == 1) {
                    v = i58;
                } else {
                    v = 0;
                }
                *(s32*)(r28 + 0x8) = v;
            } else if (strcmp(nameBuf, base + 0x150) == 0) {
                s32 v;

                if (sscanf(valBuf, base + 0x104, &i54) == 1) {
                    v = i54;
                } else {
                    v = 0;
                }
                *(s32*)(r28 + 0xC) = v;
            } else if (strcmp(nameBuf, base + 0x160) == 0) {
                s32 v;

                if (sscanf(valBuf, base + 0x104, &i50) == 1) {
                    v = i50;
                } else {
                    v = 0;
                }
                *(s32*)(r28 + 0x10) = v;
            } else if (strcmp(nameBuf, base + 0x174) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f4C) == 1) {
                    v = f4C;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r28 + 0x14) = v;
            } else if (strcmp(nameBuf, base + 0x18C) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f48) == 1) {
                    v = f48;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r28 + 0x18) = v;
            } else if (strcmp(nameBuf, base + 0x1A4) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f44) == 1) {
                    v = f44;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r28 + 0x1C) = v;
            } else if (strcmp(nameBuf, base + 0x1BC) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f40) == 1) {
                    v = f40;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r28 + 0x20) = v;
            } else if (strcmp(nameBuf, base + 0x1D4) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f3C) == 1) {
                    v = f3C;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r28 + 0x24) = v;
            } else if (strcmp(nameBuf, base + 0x1F0) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f38) == 1) {
                    v = f38;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r28 + 0x28) = v;
            } else if (strcmp(nameBuf, base + 0x208) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f34) == 1) {
                    v = f34;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r28 + 0x2C) = v;
            } else if (strcmp(nameBuf, base + 0x218) == 0) {
                s32 v;

                if (sscanf(valBuf, base + 0x104, &i30) == 1) {
                    v = i30;
                } else {
                    v = 0;
                }
                *(s32*)(r28 + 0x30) = v;
            } else if (strcmp(nameBuf, base + 0x22C) == 0) {
                s32 v;

                if (sscanf(valBuf, base + 0x104, &i2C) == 1) {
                    v = i2C;
                } else {
                    v = 0;
                }
                *(s32*)(base + 0xF0) = v;
            } else if (strcmp(nameBuf, base + 0x240) == 0) {
                s32 v;

                if (sscanf(valBuf, base + 0x104, &i28) == 1) {
                    v = i28;
                } else {
                    v = 0;
                }
                *(s32*)(r27 + 0x4) = v;
            } else if (strcmp(nameBuf, base + 0x250) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f24) == 1) {
                    v = f24;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r27 + 0x8) = v;
            } else if (strcmp(nameBuf, base + 0x26C) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f20) == 1) {
                    v = f20;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r27 + 0xC) = v;
            } else if (strcmp(nameBuf, base + 0x284) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f1C) == 1) {
                    v = f1C;
                } else {
                    v = 0.0f;
                }
                *(f32*)(r27 + 0x10) = v;
            } else if (strcmp(nameBuf, base + 0x29C) == 0) {
                s32 v;

                if (sscanf(valBuf, base + 0x104, &i18) == 1) {
                    v = i18;
                } else {
                    v = 0;
                }
                *(s32*)(g4 + 0x0) = v;
            } else if (strcmp(nameBuf, base + 0x2A8) == 0) {
                f32 x;
                f32 y;
                f32 z;

                if (sscanf(valBuf, base + 0x10C, &v8, &vC, &v10) == 3) {
                    x = v8;
                    y = vC;
                    z = v10;
                } else {
                    y = def[1];
                    z = def[2];
                    x = def[0];
                }
                *(f32*)(g4 + 0x4) = x;
                *(f32*)(g4 + 0x8) = y;
                *(f32*)(g4 + 0xC) = z;
                *(f32*)(g4 + 0x10) = 0.0f;
            } else if (strcmp(nameBuf, base + 0x2B4) == 0) {
                f32 v;

                if (sscanf(valBuf, base + 0x108, &f14) == 1) {
                    v = f14;
                } else {
                    v = 0.0f;
                }
                *(f32*)(g4 + 0x14) = v;
            }
        }
        {
            void** tmp;

            fn_1_179630(mgr, -1);
            tmp = *mgr;
            ((void (*)(void*, void***))(*(void***)tmp)[0x2C / 4])(tmp, mgr);
        }
    }
    *(u8*)(base + 0xBC) = 1;
}

extern "C" void* fn_1_1CA240(void* arg0, s32 arg1) {
    char* o = (char*)arg0;
    s32 cnt1;
    s32 cnt2;
    s32 i;
    s32 off;
    void* p;

    *(s32*)(o + 0x0) = arg1;
    *(s32*)(o + 0x4) = 0;
    *(s32*)(o + 0xC) = 0;
    *(s32*)(o + 0x18) = 0;
    *(s32*)(o + 0x1C) = 0;
    *(s32*)(o + 0x20) = 0;
    *(s32*)(o + 0x2C) = 0;
    *(s32*)(o + 0x30) = 0;
    *(s32*)(o + 0x34) = 0;
    *(s32*)(lbl_1_bss_4FDB4 + 4) = 0xFFFF;
    *(s32*)(lbl_1_bss_4FDB4 + 8) = 0xFFFF;
    cnt1 = *(s32*)(lbl_1_data_265E4 + 4);
    *(s32*)(o + 0x1C) = cnt1;
    *(void**)(o + 0x18) = fn_1_1B8D58(cnt1 * 4);
    off = 0;
    for (i = 0; i < *(s32*)(o + 0x1C); i++) {
        p = fn_1_1B8D58(0x20);
        if (p != 0) {
            p = fn_1_1CB888(p);
        }
        *(void**)(*(char**)(o + 0x18) + off) = p;
        off += 4;
    }
    *(void**)(o + 0x24) = fn_1_1B8D58(*(s32*)(lbl_1_data_265E4 + 8) * 0x10);
    *(s32*)(o + 0x28) = 0;
    cnt2 = *(s32*)(lbl_1_data_265E4 + 0x30);
    *(s32*)(o + 0x30) = cnt2;
    *(void**)(o + 0x2C) = fn_1_1B8D58(cnt2 * 4);
    off = 0;
    for (i = 0; i < *(s32*)(o + 0x30); i++) {
        p = fn_1_1B8D58(0x10);
        if (p != 0) {
            *(s32*)p = 0;
        }
        *(void**)(*(char**)(o + 0x2C) + off) = p;
        off += 4;
    }
    p = fn_1_1B8D58(0x18);
    if (p != 0) {
        *(s32*)p = 0;
        *(s32*)((char*)p + 4) = 0;
        *(s32*)((char*)p + 8) = 0;
    }
    *(void**)(o + 0x38) = p;
    p = fn_1_1B8D58(0xC);
    if (p != 0) {
        p = fn_1_1CC468(p);
    }
    *(void**)(o + 0x3C) = p;
    return arg0;
}
