// REL unit .text 0x178DCC..0x17927C (carved from auto/tu_178dcc).
//
// The text-table line reader used by the boot path:
//   fn_1_178DCC  scans lines and returns the longest token count per line
//                (-1 on a token that does not fit the 0x200-byte buffer)
//   fn_1_178E9C  counts the newlines between a position and the buffer end
//   fn_1_178ED0  reads one comma-separated token, honouring quotes; `##` or a
//                leading `#` copies the line raw; returns the bytes consumed
//   fn_1_178FD4  classifies a numeric token: 0 empty, 1 s8, 2 s16, 3 s32,
//                4 float (has a dot), 5 invalid
//   fn_1_1790F4  converts a token of a given class and copies it into the
//                destination; returns the bytes written
//
// Every call's arguments were traced in the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_178dcc.s). Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef double f64;
typedef float f32;

struct Parser {
    u32 field00;       // 0x00
    u8 token[0x200];   // 0x04: token buffer
    u32 field204;      // 0x204
    u8* end;           // 0x208: end of the input buffer
};

extern "C" {
int abs(int);
void* memcpy(void*, const void*, unsigned long);
s32 fn_8007DEFC(const char*);
f64 fn_8007CCE8(const char*);
s32 fn_1_178ED0(Parser*, u8*, u8*, u32*, u32);
}

extern "C" s32 fn_1_178DCC(Parser* self, u8* p) {
    s32 count = 0;
    s32 max = 0;
    u32 len;

    for (;;) {
        while (p != self->end && *p != '\r' && *p != '\n') {
            s32 n = fn_1_178ED0(self, p, self->token, &len, 0x200);
            if (n == -1)
                return -1;
            p += n;
            count++;
        }
        if (count > max)
            max = count;
        count = 0;
        while (p != self->end && (*p == '\r' || *p == '\n'))
            p++;
        if (p == self->end)
            return max;
    }
}

extern "C" s32 fn_1_178E9C(Parser* self, u8* p) {
    s32 count = 0;
    u32 n = self->end - p;

    if (p == self->end)
        return 0;
    do {
        if (*p == '\n')
            count++;
        p++;
    } while (--n);
    return count;
}

extern "C" s32 fn_1_178ED0(Parser* self, u8* p, u8* out, u32* outLen, u32 cap) {
    u8* q = out;
    u8* s = p;
    u8 inQuotes = 0;
    u8 skip;
    u8 c;

    while ((c = *s) == '\n' || c == '\r')
        s++;
    if (c == '#') {
        skip = 1;
    } else {
        skip = 0;
        if (c == '"' && s[1] == '#')
            skip = 1;
    }
    for (;;) {
        if (s == self->end)
            break;
        c = *s;
        if (c == '\n' || c == '\r')
            break;
        if (c == '"') {
            if (s[1] == '"') {
                s++;
            } else {
                inQuotes = !inQuotes;
                s++;
                continue;
            }
        } else if (c == ',' && !inQuotes) {
            s++;
            break;
        }
        if (!skip) {
            *q++ = *s;
        }
        if ((u32)(q - out) >= cap)
            return -1;
        s++;
    }
    *outLen = q - out;
    return s - p;
}

extern "C" s32 fn_1_178FD4(void* self, u8* s, u32 len) {
    s32 dots = 0;
    u32 i;
    char buf[0x20];
    s32 v;

    if (len == 0)
        return 0;
    if (len > 0x14)
        return 5;
    for (i = 0; i < len; i++) {
        s8 c = s[i];
        if (c >= '0' && c <= '9')
            continue;
        if (c == '-' && i == 0)
            continue;
        if (c == '.') {
            dots++;
            continue;
        }
        return 5;
    }
    if (dots > 1)
        return 5;
    if (dots == 1)
        return 4;
    memcpy(buf, s, len);
    buf[len] = 0;
    v = abs(fn_8007DEFC(buf));
    if (v <= 0x7F)
        return 1;
    if (v <= 0x7FFF)
        return 2;
    if (v <= 0x7FFFFFFF)
        return 3;
    return 5;
}

extern "C" s32 fn_1_1790F4(void* ctx, u8* out, const u8* in, u32 len, s32 kind) {
    char buf[0x40];

    switch (kind) {
    case 5:
        memcpy(out, in, len);
        out[len] = 0;
        return len + 1;
    case 4: {
        f32 f;
        memcpy(buf, in, len);
        buf[len] = 0;
        f = (f32)fn_8007CCE8(buf);
        memcpy(out, &f, 4);
        return 4;
    }
    case 1: {
        s8 v;
        memcpy(buf, in, len);
        buf[len] = 0;
        v = (s8)fn_8007DEFC(buf);
        memcpy(out, &v, 1);
        return 1;
    }
    case 2: {
        s16 v;
        memcpy(buf, in, len);
        buf[len] = 0;
        v = (s16)fn_8007DEFC(buf);
        memcpy(out, &v, 2);
        return 2;
    }
    case 3: {
        s32 v;
        memcpy(buf, in, len);
        buf[len] = 0;
        v = fn_8007DEFC(buf);
        memcpy(out, &v, 4);
        return 4;
    }
    case 0:
        return 0;
    }
    return 0;
}
