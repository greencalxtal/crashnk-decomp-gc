// REL unit .text 0x19370..0x19658 (Camera): smoothed up vector.
//
// fn_1_19370 takes the up row of the camera matrix, flattens it towards +Z by
// cfg->0x70, lets fn_1_1B96C fade it and low-pass filters the result.
// Names are local placeholders: only offsets, constants and calls are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef float f32;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

// Component access through a cast keeps the temporaries in memory, as retail does.
struct Vec3 {
    f32 x, y, z;
    f32& operator[](int i) { return ((f32*)this)[i]; }
    const f32& operator[](int i) const { return ((const f32*)this)[i]; }
    Vec3() {}
    Vec3(f32 a, f32 b, f32 c) { (*this)[0] = a; (*this)[1] = b; (*this)[2] = c; }
    Vec3(const Vec3& o) { (*this)[0] = o[0]; (*this)[1] = o[1]; (*this)[2] = o[2]; }
    Vec3& operator=(const Vec3& o) {
        (*this)[0] = o[0];
        (*this)[1] = o[1];
        (*this)[2] = o[2];
        return *this;
    }
};

inline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return Vec3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vec3 operator*(const Vec3& a, f32 s) { return Vec3(a.x * s, a.y * s, a.z * s); }

extern "C" {
extern char* lbl_1_bss_84C0;
extern f32 lbl_1_bss_5574; // function-local static: rate scale
extern s8 lbl_1_bss_5578;  // its init guard

void fn_1_1B96C(void* self, const Vec3* from, const Vec3* to, u8 fading, Vec3* out,
                f32 fadeA, f32 fadeB, f32 fadeOut, f32 fadeIn);
}

// b30 is passed by the caller and never read.
extern "C" void fn_1_19370(void* self, const f32* mtx, u8 b30, Vec3* up) {
    Vec3 row(mtx[8], mtx[9], mtx[10]);
    Vec3 to = row;
    f32 flat = AT(f32, AT(char*, self, 0xC), 0x70);
    Vec3 from = row * (1.0f - flat) + Vec3(0.0f, 0.0f, 1.0f) * flat;
    fn_1_1B96C(self, &from, &to, AT(u8, self, 0x98), up, AT(f32, self, 0x90), AT(f32, self, 0x94),
               AT(f32, AT(char*, self, 0xC), 0xD8), AT(f32, AT(char*, self, 0xC), 0xD4));

    char* cfg = AT(char*, self, 0xC);
    f32 k = AT(f32, cfg, 0x54);
    if (AT(u8, cfg, 0x5C)) {
        f32 step = 0.001f * AT(u32, AT(char*, lbl_1_bss_84C0, 4), 8);
        if (!lbl_1_bss_5578) {
            lbl_1_bss_5578 = 1;
            lbl_1_bss_5574 = 150.0f;
        }
        k *= step * lbl_1_bss_5574;
        k = k < 1.0f ? k : 1.0f;
    }
    Vec3& last = AT(Vec3, self, 0x3C);
    *up = last + (*up - last) * k;
    last = *up;
}
