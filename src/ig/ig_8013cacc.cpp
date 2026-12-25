// ig unit .text 0x8013CACC-0x8013CDDC
// Quantisation of float vector lists to u16: (value - bias) * 65535 / scale.
// The min/max pass takes the bias from the data; the list has its count at +8
// and its elements at +0x10.

typedef unsigned short u16;
typedef float f32;

struct FloatList {
    char _00[8];
    int count;
    int cap;
    char* data;
};

extern "C" void fn_8013CACC(void* src, void* dst, f32 bias, f32 scale) {
    FloatList* list = (FloatList*)src;
    u16* out = (u16*)dst;
    f32 k = 65535.0f / scale;
    int n = list->count;
    for (int i = 0; i < n; i++) {
        const f32* v = (const f32*)(list->data + i * 12);
        out[0] = (u16)(k * (v[0] - bias));
        out[1] = (u16)(k * (v[1] - bias));
        out[2] = (u16)(k * (v[2] - bias));
        out += 3;
    }
}

static inline void range(f32 v, f32* min, f32& max) {
    if (v < *min)
        *min = v;
    else if (v > max)
        max = v;
}

#pragma dont_inline on
extern "C" void fn_8013CB60(void* src, void* dst, f32* bias, f32* scale) {
    FloatList* list = (FloatList*)src;
    f32 max = *(const f32*)list->data;
    *bias = max;
    int n = list->count;
    for (int i = 0; i < n; i++) {
        const f32* v = (const f32*)(list->data + i * 12);
        f32 x = v[0], y = v[1], z = v[2];
        range(x, bias, max);
        range(y, bias, max);
        range(z, bias, max);
    }
    *scale = max - *bias;
    fn_8013CACC(src, dst, *bias, *scale);
}

extern "C" void fn_8013CC34(void* src, void* dst, f32 bias, f32 scale) {
    FloatList* list = (FloatList*)src;
    u16* out = (u16*)dst;
    f32 k = 65535.0f / scale;
    int n = list->count;
    for (int i = 0; i < n; i++) {
        const f32* v = (const f32*)(list->data + i * 16);
        out[0] = (u16)(k * (v[0] - bias));
        out[1] = (u16)(k * (v[1] - bias));
        out[2] = (u16)(k * (v[2] - bias));
        out[3] = (u16)(k * (v[3] - bias));
        out += 4;
    }
}

extern "C" void fn_8013CCE4(void* src, void* dst, f32* bias, f32* scale) {
    FloatList* list = (FloatList*)src;
    f32 max = *(const f32*)list->data;
    *bias = max;
    int n = list->count;
    for (int i = 0; i < n; i++) {
        const f32* v = (const f32*)(list->data + i * 16);
        f32 x = v[0], y = v[1], z = v[2], w = v[3];
        range(x, bias, max);
        range(y, bias, max);
        range(z, bias, max);
        range(w, bias, max);
    }
    *scale = max - *bias;
    fn_8013CC34(src, dst, *bias, *scale);
}
#pragma dont_inline reset
