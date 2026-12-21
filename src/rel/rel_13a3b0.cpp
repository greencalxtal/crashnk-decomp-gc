// REL unit .text 0x13A3B0..0x13A638 (carved from auto/tu_13a3b0).
//
// fn_1_13A3B0 is a bounded "%s" formatter: it caps the size at maxLen + 1
// and formats the source string into dst through fn_1_13A2DC with the
// "%s" object at lbl_1_data_18F84.
// fn_1_13A40C appends src to dst, never writing past size - 1 bytes in
// total, and NUL-terminates.
// fn_1_13A4BC returns sin(x) by table lookup (1024 floats per turn, 162.97466
// entries per radian, index masked to 10 bits) at lbl_1_data_18F88.
// fn_1_13A534 returns cos(|x|) from the table at lbl_1_data_19F88.
// fn_1_13A57C writes sin(x) to *outSin and cos(x) to *outCos from the same
// two tables.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char lbl_1_data_18F84[];
extern const f32 lbl_1_data_18F88[];
extern const f32 lbl_1_data_19F88[];
extern const f32 lbl_1_rodata_16318;  // 162.97466
extern const f32 lbl_1_rodata_1631C;  // 0.0

int strlen(const char* s);
void fn_1_13A2DC(char* dst, int size, const char* fmt, ...);

char* fn_1_13A3B0(char* dst, const char* src, int size, int maxLen) {
    int n = size;
    if (n > maxLen + 1) {
        n = maxLen + 1;
    }
    fn_1_13A2DC(dst, n, lbl_1_data_18F84, src);
    return dst;
}

char* fn_1_13A40C(char* dst, const char* src, int size) {
    int len = strlen(dst);
    if (len >= size - 1) {
        return dst;
    }
    int srcLen = strlen(src);
    int room = size - 1 - len;
    int n = srcLen < room ? strlen(src) : room;
    char* out = dst + len;
    for (int i = 0; i != n; i++) {
        char c = *src++;
        len++;
        *out++ = c;
    }
    dst[len] = 0;
    return dst;
}

f32 fn_1_13A4BC(f32 x) {
    if (x > lbl_1_rodata_1631C) {
        return lbl_1_data_18F88[((s32)(lbl_1_rodata_16318 * x)) & 0x3FF];
    }
    return -lbl_1_data_18F88[((s32)(lbl_1_rodata_16318 * -x)) & 0x3FF];
}

f32 fn_1_13A534(f32 x) {
    f32 ax = (x > -x) ? x : -x;
    return lbl_1_data_19F88[((s32)(lbl_1_rodata_16318 * ax)) & 0x3FF];
}

void fn_1_13A57C(f32* outSin, f32* outCos, f32 x) {
    f32 s;
    if (x > lbl_1_rodata_1631C) {
        s = lbl_1_data_18F88[((s32)(lbl_1_rodata_16318 * x)) & 0x3FF];
    } else {
        s = -lbl_1_data_18F88[((s32)(lbl_1_rodata_16318 * -x)) & 0x3FF];
    }
    *outSin = s;
    f32 ax = (x > -x) ? x : -x;
    *outCos = lbl_1_data_19F88[((s32)(lbl_1_rodata_16318 * ax)) & 0x3FF];
}
} // extern "C"
