// main_rel unit .text 0x4A48C-0x4AA58
// fn_1_4A48C: scan the "key" string at the table row (lbl_1_data_9D90+0xD8..0xE4) and
// copy the matching "\n"-separated line into the row at +0x100.
// Byte offsets, string constants and callee argument lists come from the retail asm.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define NULL 0

extern "C" u8 lbl_1_data_9D90[];

extern "C" void* fn_1_4B4AC(void* table, u8* out);
extern "C" void* fn_1_4C084(void* msg);
extern "C" void fn_1_4B730(void* msg, void* str);
extern "C" void* fn_1_9F9C(void* a, void* b);
extern "C" void fn_1_13A3B0(char* dst, const char* src, s32 max, s32 n);
extern "C" s32 fn_8003D900(const void* a, const void* b, s32 n);
extern "C" void* strstr(const void* a, const void* b);
extern "C" s32 strcmp(const char* a, const char* b);
extern "C" u32 strlen(const void* s);

// 0x4A48C: returns 1 when the row matched and was copied, 0 otherwise.
extern "C" s32 fn_1_4A48C(void) {
    u8* base = lbl_1_data_9D90;
    u8 sp8;
    char buf0[0x80];
    char buf1[0x80];
    void* r30;
    void* r28;
    void* r27;
    void* r26;
    void* t;
    void* p;
    s32 r29 = 0;
    s32 len;

    r30 = fn_1_4B4AC(base + 0xD8, &sp8);
    if (sp8 == 0) {
        return 0;
    }
    r28 = fn_1_4B4AC(r30, &sp8);
    if (sp8 == 0) {
        return 0;
    }
    t = fn_1_4B4AC(base + 0xE4, &sp8);
    if (sp8 == 0) {
        return 0;
    }
    r27 = fn_1_4B4AC(t, &sp8);
    if (sp8 == 0) {
        return 0;
    }
    if (fn_8003D900(r27, base + 0xF0, 4) == 0) {
        r29 = 1;
        r27 = strstr(r27, base + 0xD4);
        if (r27 == NULL) {
            return 0;
        }
        r27 = (u8*)r27 + 2;
    } else if (fn_8003D900(r27, base + 0xF8, 6) == 0) {
        r27 = strstr(r27, base + 0xD4);
        if (r27 == NULL) {
            return 0;
        }
        r27 = (u8*)r27 + 2;
        r29 = 0;
    } else {
        r29 = 0;
    }

    r26 = NULL;
    for (;;) {
        if (r26 == NULL) {
            r26 = r27;
        } else {
            p = strstr(r26, base + 0xD4);
            r26 = (p != NULL) ? (void*)((u8*)p + 2) : NULL;
        }
        if (r26 == NULL) {
            return 0;
        }

        p = strstr(r26, base + 0xD4);
        if (p != NULL) {
            p = (u8*)p + 2;
            len = (s32)((u8*)p - 2 - (u8*)r26);
        } else {
            len = (s32)strlen(r26);
        }
        fn_1_13A3B0(buf1, (const char*)r26, 0x80, len);
        t = fn_1_4C084(buf1);
        if (strcmp((const char*)t, (const char*)r28) != 0) {
            continue;
        }

        p = strstr(r26, base + 0xD4);
        if (p != NULL) {
            r28 = (u8*)p + 2;
        } else if (r29 != 0) {
            r28 = r27;
        } else {
            r28 = NULL;
        }
        if (r28 == NULL) {
            return 0;
        }

        p = strstr(r28, base + 0xD4);
        if (p != NULL) {
            p = (u8*)p + 2;
            len = (s32)((u8*)p - 2 - (u8*)r28);
        } else {
            len = (s32)strlen(r28);
        }
        fn_1_13A3B0(buf0, (const char*)r28, 0x80, len);
        fn_1_4B730(r30, fn_1_9F9C(base + 0x100, buf0));
        return 1;
    }
}

// 0x4A740: the same row scan as fn_1_4A48C, but the match is copied back to the start of
// the segment that ends before the matched line ("||" marks a line break) when the flag is set.
extern "C" s32 fn_1_4A740(void) {
    u8* base = lbl_1_data_9D90;
    u8 sp8;
    char buf0[0x80];
    char buf1[0x80];
    void* r30;
    void* r27;
    void* r29;
    void* r26;
    void* t;
    void* p;
    s32 flag = 0;
    s32 n;
    s32 len;

    r30 = fn_1_4B4AC(base + 0xD8, &sp8);
    if (sp8 == 0) {
        return 0;
    }
    r27 = fn_1_4B4AC(r30, &sp8);
    if (sp8 == 0) {
        return 0;
    }
    t = fn_1_4B4AC(base + 0xE4, &sp8);
    if (sp8 == 0) {
        return 0;
    }
    r29 = fn_1_4B4AC(t, &sp8);
    if (sp8 == 0) {
        return 0;
    }
    if (fn_8003D900(r29, base + 0xF0, 4) == 0) {
        flag = 1;
        r29 = strstr(r29, base + 0xD4);
        if (r29 == NULL) {
            return 0;
        }
        r29 = (u8*)r29 + 2;
    } else if (fn_8003D900(r29, base + 0xF8, 6) == 0) {
        r29 = strstr(r29, base + 0xD4);
        if (r29 == NULL) {
            return 0;
        }
        r29 = (u8*)r29 + 2;
        flag = 0;
    } else {
        flag = 0;
    }

    r26 = NULL;
    for (;;) {
        if (r26 == NULL) {
            r26 = r29;
        } else {
            p = strstr(r26, base + 0xD4);
            r26 = (p != NULL) ? (void*)((u8*)p + 2) : NULL;
        }
        if (r26 == NULL) {
            return 0;
        }

        p = strstr(r26, base + 0xD4);
        if (p != NULL) {
            p = (u8*)p + 2;
            len = (s32)((u8*)p - 2 - (u8*)r26);
        } else {
            len = (s32)strlen(r26);
        }
        fn_1_13A3B0(buf1, (const char*)r26, 0x80, len);
        t = fn_1_4C084(buf1);
        if (strcmp((const char*)t, (const char*)r27) != 0) {
            continue;
        }

        r27 = (u8*)r26 - 3;
        if ((u8*)r27 >= (u8*)r29) {
            n = (s32)((u8*)r27 - (u8*)r29);
            if (n > 0) {
                do {
                    if (((u8*)r27)[0] == '|' && ((u8*)r27)[1] == '|') {
                        r27 = (u8*)r27 + 2;
                        break;
                    }
                    r27 = (u8*)r27 - 1;
                } while (--n != 0);
            }
        } else if (flag == 0) {
            r27 = NULL;
        } else {
            r27 = r29;
            for (;;) {
                p = strstr(r27, base + 0xD4);
                if (p == NULL) {
                    break;
                }
                r27 = (u8*)p + 2;
            }
        }
        if (r27 == NULL) {
            return 0;
        }

        p = strstr(r27, base + 0xD4);
        if (p != NULL) {
            p = (u8*)p + 2;
            len = (s32)((u8*)p - 2 - (u8*)r27);
        } else {
            len = (s32)strlen(r27);
        }
        fn_1_13A3B0(buf0, (const char*)r27, 0x80, len);
        fn_1_4B730(r30, fn_1_9F9C(base + 0x100, buf0));
        return 1;
    }
}
