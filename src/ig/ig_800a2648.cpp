// ig unit .text 0x800A2648-0x800A2EC8: ray {origin +8, direction +0x14,
// length +0x20} against a triangle, and parsing of a delimited number list.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"
#include "fake_tgmath.h"

extern "C" {
extern const igF32 lbl_801E6FD8; // 0.0f
extern const igF32 lbl_801E6FF0; // 1.0f
extern const igF32 lbl_801E6FF4; // -0.0000005f
extern const igF32 lbl_801E6FF8; // 0.0000005f
extern const igF32 lbl_801E6FFC; // -2.0f
extern const igF32 lbl_801E7000; // -3.0f
extern const igF32 lbl_801E7004; // -4.0f
extern unsigned char __ctype_map[256];
extern char lbl_80206628[]; // "%lg"
extern char lbl_8020662C[]; // "%d"

void fn_800AD72C(igF32* out, igF32* a, igF32* b);
void* memcpy(void*, const void*, unsigned long);
int sscanf(const char* str, const char* fmt, ...);
}

static inline igU32 signBit(igF32 x) {
    union {
        igF32 f;
        igU32 u;
    } v;
    v.f = x;
    return v.u >> 31;
}

static inline void sub3(igF32* out, const igF32* a, const igF32* b) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static inline igF32 dot3(const igF32* a, const igF32* b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// cull: 0 rejects a positive facing, 1 a negative one, 2 accepts anything.
extern "C" igF32 fn_800A2648(igF32* ray, igF32* p0, igF32* p1, igF32* p2,
                             igF32* point, igF32* normal, igU32 cull) {
    igF32 e1[3], e2[3];
    sub3(e1, p1, p0);
    sub3(e2, p2, p0);
    fn_800AD72C(normal, e1, e2);
    igF32 length = dot3(normal, normal);
    if (length > lbl_801E6FD8)
        length = sqrtf(length);
    igF32 scale = lbl_801E6FF0 / length;
    normal[0] *= scale;
    normal[1] *= scale;
    normal[2] *= scale;
    igF32 facing = dot3(normal, ray + 5);
    if (cull != 2) {
        if ((!signBit(facing) && cull == 0) || (signBit(facing) && cull == 1) ||
            (facing >= lbl_801E6FF4 && facing <= lbl_801E6FF8) ||
            facing != facing)
            return lbl_801E6FFC;
    }
    igF32 offset[3];
    sub3(offset, ray + 2, p0);
    igF32 t = -dot3(normal, offset) / facing;
    if (signBit(t) || t > ray[8])
        return lbl_801E7000;
    point[0] = t * ray[5] + ray[2];
    point[1] = t * ray[6] + ray[3];
    point[2] = t * ray[7] + ray[4];
    igF32 a[3], b[3], c[3];
    sub3(a, p0, point);
    sub3(b, p1, point);
    sub3(c, p2, point);
    igF32 n0[3], n1[3], n2[3];
    fn_800AD72C(n0, a, b);
    fn_800AD72C(n1, b, c);
    fn_800AD72C(n2, c, a);
    igF32 d1 = dot3(n1, normal);
    igF32 d0 = dot3(n0, normal);
    igF32 d2 = dot3(n2, normal);
    if (signBit(d1) && signBit(d0) && signBit(d2))
        return t;
    if (!signBit(d1) && !signBit(d0) && !signBit(d2))
        return t;
    return lbl_801E7004;
}

static inline int isSpace(char c) { return __ctype_map[(igU8)c] & 6; }
static inline int isDigit(char c) { return __ctype_map[(igU8)c] & 0x10; }

// Reads `count` values of `size` bytes, optionally bracketed and comma
// separated. Returns the number of characters consumed, 0 on failure.
extern "C" igS32 fn_800A2AA4(const char* str, void* out, igS32 count,
                             igS32 size, igU8 isFloat) {
    const char* p = str;
    char close = 0;
    char separator = 0;
    igS32 index = 0;
    if (!str || !out || count == 0 || size == 0)
        return 0;
    while (*p && isSpace(*p))
        p++;
    switch (*p) {
    case '(':
        close = ')';
        p++;
        break;
    case '<':
        close = '>';
        p++;
        break;
    case '[':
        close = ']';
        p++;
        break;
    case '{':
        close = '}';
        p++;
        break;
    }
    char* dst = (char*)out;
    while (count != 0) {
        char buffer[0x200];
        while (*p && isSpace(*p))
            p++;
        if (!isDigit(*p) && *p != '-' && !(isFloat && *p == '.'))
            return 0;
        const char* start = p;
        if (*p == '-')
            p++;
        if (!isDigit(*p) && !(isFloat && *p == '.'))
            return 0;
        while (*p && isDigit(*p))
            p++;
        if (isFloat) {
            if (*p == '.')
                p++;
            while (*p && isDigit(*p))
                p++;
            if (*p == 'e' || *p == 'E') {
                p++;
                if (*p == '+' || *p == '-')
                    p++;
                if (!isDigit(*p))
                    return 0;
                while (*p && isDigit(*p))
                    p++;
            }
        }
        igS32 length = p - start;
        if (length > 0x1FF)
            return 0;
        memcpy(buffer, start, length);
        buffer[length] = 0;
        if (isFloat) {
            double value;
            if (sscanf(buffer, lbl_80206628, &value) == 0)
                return 0;
            switch (size) {
            case 4:
                *(igF32*)dst = value;
                break;
            case 8:
                *(double*)dst = value;
                break;
            default:
                return 0;
            }
        } else {
            int value;
            if (sscanf(buffer, lbl_8020662C, &value) == 0)
                return 0;
            switch (size) {
            case 1:
                *(signed char*)dst = value;
                break;
            case 2:
                *(short*)dst = value;
                break;
            case 4:
                *(int*)dst = value;
                break;
            case 8:
                *(long long*)dst = value;
                break;
            default:
                return 0;
            }
        }
        dst += size;
        count--;
        while (*p && isSpace(*p))
            p++;
        if (count == 0) {
            if (close) {
                if (*p != close)
                    return 0;
                p++;
            }
        } else if (index == 0) {
            if (*p == ',') {
                separator = ',';
                p++;
            }
        } else if (separator) {
            if (*p != separator)
                return 0;
            p++;
        }
        index++;
    }
    return p - str;
}
