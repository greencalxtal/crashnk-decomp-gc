// REL unit .text 0x1B8B8..0x1BACC: camera blend between two floats / two
// vectors. When blendingIn is set the factor is inTime / inLength, otherwise
// 1 - outTime / outLength. The first argument (object) is unused.
// Names are local placeholders.

typedef unsigned char u8;

// Retail has no fmadds here.
#pragma fp_contract off

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

static inline Vec3 operator*(const Vec3& v, float s) {
    return Vec3(v.x * s, v.y * s, v.z * s);
}

static inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline float blendFactor(u8 blendingIn, float inTime, float outTime, float outLength, float inLength) {
    float t;
    if (blendingIn) {
        if (inLength > 0.0f) {
            t = inTime / inLength;
        } else {
            t = 1.0f;
        }
    } else {
        if (outLength > 0.0f) {
            t = 1.0f - outTime / outLength;
        } else {
            t = 0.0f;
        }
    }
    return t;
}

extern "C" void fn_1_1B8B8(void* self, const float* from, const float* to, u8 blendingIn, float* out, float inTime,
                           float outTime, float outLength, float inLength) {
    float t = blendFactor(blendingIn, inTime, outTime, outLength, inLength);
    if (t >= 1.0f) {
        *out = *to;
    } else if (t <= 0.0f) {
        *out = *from;
    } else {
        *out = *from * (1.0f - t) + *to * t;
    }
}

extern "C" void fn_1_1B96C(void* self, const Vec3* from, const Vec3* to, u8 blendingIn, Vec3* out, float inTime,
                           float outTime, float outLength, float inLength) {
    float t = blendFactor(blendingIn, inTime, outTime, outLength, inLength);
    if (t >= 1.0f) {
        out->x = to->x;
        out->y = to->y;
        out->z = to->z;
    } else if (t <= 0.0f) {
        out->x = from->x;
        out->y = from->y;
        out->z = from->z;
    } else {
        Vec3 r = *from * (1.0f - t) + *to * t;
        out->x = r.x;
        out->y = r.y;
        out->z = r.z;
    }
}
