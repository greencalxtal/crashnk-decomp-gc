// REL unit .text 0x237618..0x237CDC: token readers over the
// byte stream at arg0 (fn_1_237618 int token, fn_1_237788 float
// token), a whitespace skipper (fn_1_237940), a bounded token
// reader into the +0x10 buffer copied to arg1 (fn_1_2379C0),
// and integer readers storing through an out pointer
// (fn_1_237BCC/fn_1_237C30).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern unsigned char lbl_1_data_340C8[];

extern "C" {
s32 fn_1_237618(void* stream, u8* arg1);
f32 fn_1_237788(void* stream, u8* arg1);
void* fn_1_237940(void* arg0, u8* arg1);
void* fn_1_2379C0(void* arg0, void* arg1);
void* fn_1_237BCC(void* arg0, s16* arg1);
void* fn_1_237C30(void* arg0, s32* arg1);
u32 fn_1_238788(void* stream, u8* out, int n);
f64 fn_8007CCE8(u8* s);
s16 fn_8007DEFC(u8* s);
void* strncpy(void* dst, void* src, u32 n);
}

static inline int isWs(u8 c) {
    return c == 0x20 || c == 9 || c == 0xD || c == 0xA;
}

extern "C" s32 fn_1_237618(void* stream, u8* arg1) {
    s32 idx = 0;
    u32 reads = 0;
    while (fn_1_238788(stream, arg1, 1) != 0) {
        s8 w = (s8)arg1[0];
        reads++;
        if (w != 0x20 && w != 9 && w != 0xD && w != 0xA) {
            break;
        }
    }
    if (reads != 0) {
        s8 c = (s8)arg1[0];
        if ((c < 0x30 || c > 0x39) && c != 0x2B && c != 0x2D) {
            arg1[0] = 0;
            return 0;
        }
        idx = 1;
    }
    for (;;) {
        if (idx >= 0x200) {
            break;
        }
        u8* slot = &arg1[idx];
        if (fn_1_238788(stream, slot, 1) == 0) {
            break;
        }
        s8 sc = (s8)*slot;
        if (sc == 0x20 || sc == 9) {
            break;
        }
        if (sc == 0xD || sc == 0xA) {
            if (sc == 0xD) {
                fn_1_238788(stream, slot, 1);
            }
            break;
        }
        if ((sc < 0x30 || sc > 0x39) && sc != 0x2B && sc != 0x2D) {
            break;
        }
        idx++;
    }
    arg1[idx] = 0;
    return idx;
}

extern "C" f32 fn_1_237788(void* stream, u8* arg1) {
    f32 result = -1.0f;
    s32 idx = 0;
    u32 reads = 0;
    for (;;) {
        if (fn_1_238788(stream, arg1, 1) == 0) {
            break;
        }
        reads++;
        if (!isWs(arg1[0])) {
            break;
        }
    }
    if (reads != 0) {
        s8 c = (s8)arg1[0];
        if ((c < 0x30 || c > 0x39) && c != 0x2B && (u8)(arg1[0] - 0x2D) > 1) {
            return 0.0f;
        }
        idx = 1;
    }
    for (;;) {
        if (idx >= 0x200) {
            break;
        }
        u8* slot = &arg1[idx];
        if (fn_1_238788(stream, slot, 1) == 0) {
            break;
        }
        s8 sc = (s8)*slot;
        if (sc == 0x20 || sc == 9) {
            break;
        }
        if (sc == 0xD || sc == 0xA) {
            if (sc == 0xD) {
                fn_1_238788(stream, slot, 1);
            }
            break;
        }
        if ((sc < 0x30 || sc > 0x39) && sc != 0x2B && sc != 0x2D &&
            sc != 0x45 && sc != 0x65 && sc != 0x2E) {
            break;
        }
        idx++;
    }
    arg1[idx] = 0;
    if (idx > 0) {
        result = (f32)fn_8007CCE8(arg1);
    }
    return result;
}

extern "C" void* fn_1_237940(void* arg0_, u8* arg1) {
    char* arg0 = (char*)arg0_;
    void* stream = *(void**)(arg0 + 8);
    for (;;) {
        if (fn_1_238788(stream, arg1, 1) == 0) {
            break;
        }
        if (!isWs(arg1[0])) {
            break;
        }
    }
    return arg0_;
}

extern "C" void* fn_1_2379C0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8* buf = (u8*)*(void**)(arg0 + 0x10);
    void* stream = *(void**)(arg0 + 8);
    s32 reads = 0;
    if (fn_1_238788(stream, buf, 1) != 0) {
        for (;;) {
            reads++;
            if (!isWs(buf[0])) {
                break;
            }
            if (fn_1_238788(stream, buf, 1) == 0) {
                break;
            }
        }
    }
    if (reads > 0) {
        void* stream2 = *(void**)(arg0 + 8);
        u8* out = (u8*)*(void**)(arg0 + 0x10) + 1;
        u8* dst = out;
        s32 count = 0;
        while (count < 0x1FE) {
            u8 byte;
            if (fn_1_238788(stream2, &byte, 1) == 0) {
                break;
            }
            s32 termIdx = 0;
            s32 stop = 0;
            while (termIdx < 5) {
                if ((s8)byte == (s8)lbl_1_data_340C8[termIdx]) {
                    if (byte == 0xD) {
                        fn_1_238788(stream2, &byte, 1);
                    }
                    stop = 1;
                    break;
                }
                termIdx++;
            }
            if (stop) {
                break;
            }
            count++;
            *dst = byte;
            dst++;
        }
        out[count] = 0;
    } else {
        u8* dst = buf;
        void* stream2 = *(void**)(arg0 + 8);
        s32 count = 0;
        while (count < 0x1FF) {
            u8 byte;
            if (fn_1_238788(stream2, &byte, 1) == 0) {
                break;
            }
            s32 termIdx = 0;
            s32 stop = 0;
            while (termIdx < 5) {
                if ((s8)byte == (s8)lbl_1_data_340C8[termIdx]) {
                    if (byte == 0xD) {
                        fn_1_238788(stream2, &byte, 1);
                    }
                    stop = 1;
                    break;
                }
                termIdx++;
            }
            if (stop) {
                break;
            }
            count++;
            *dst = byte;
            dst++;
        }
        buf[count] = 0;
    }
    strncpy(arg1, *(void**)(arg0 + 0x10), 0x64);
    return arg0_;
}

extern "C" void* fn_1_237BCC(void* arg0_, s16* arg1) {
    char* arg0 = (char*)arg0_;
    u8* buf = (u8*)*(void**)(arg0 + 0x10);
    s16 result = -1;
    if (fn_1_237618(*(void**)(arg0 + 8), buf) > 0) {
        result = fn_8007DEFC(buf);
    }
    *arg1 = result;
    return arg0_;
}

extern "C" void* fn_1_237C30(void* arg0_, s32* arg1) {
    char* arg0 = (char*)arg0_;
    u8* buf = (u8*)*(void**)(arg0 + 0x10);
    s16 result = -1;
    if (fn_1_237618(*(void**)(arg0 + 8), buf) > 0) {
        result = fn_8007DEFC(buf);
    }
    *arg1 = (s32)result;
    return arg0_;
}
