// ig unit .text 0x8010B12C-0x8010C310: builds the sphere map image of a
// texture from its six cube map faces.

#include "ig/ig_object.h"
#include "fake_tgmath.h"

struct Image : igObject {
    igS32 width;  /* 0x08 */
    igS32 height; /* 0x0C */
    igS32 bytes;  /* 0x10: bytes per pixel */
    igU8 _14[0x1C - 0x14];
    igS32 _1C;
    igS32 _20; /* _1C.._28, _40, _48, _54: bits per component */
    igS32 _24;
    igS32 _28;
    igS32 _2C; /* format */
    igU8 _30[4];
    igU8* data; /* 0x34 */
    igU8 _38[0x40 - 0x38];
    igS32 _40;
    igS32 _44;
    igS32 _48;
    igU8 _4C[0x54 - 0x4C];
    igS32 _54;
};

struct Texture {
    igU8 _00[0x2C];
    igS32 _2C;
    igU8 _30[0x48 - 0x30];
    Image* faces[6]; /* 0x48 */
};

extern "C" {
extern void* lbl_802333A8;
extern char lbl_80217D50[];
extern char lbl_80217D6C[];
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
void* fn_8004B0E8(igU32 size);
void fn_8004B2E0(void* p);
void* fn_8005A8B4(void* object);
void fn_80097578(void* self, void* value, igS32 index);
igU8 fn_800C93D8(void* self, igS32 format, void* src);
void fn_800C85F0(void* object, char** name);
void fn_800CC1CC(void* image, void* src, igS32 format, unsigned short width, unsigned short height);
Image* fn_800CC6E4(void* pool);
void* memset(void* dst, int value, unsigned long size);
void fn_8010B804(igS32 width, igS32 height, igS32 bytes, Image* face1, Image* face0, Image* face3, Image* face2,
                 Image* face5, Image* face4, igU8* dst);
igS32 fn_8010BCF4(float* dir);
void fn_8010BE08(float* dir, Image* image, igS32* face, igU8* out);
}

/* Reference returned by the image factory: owned without another addRef. */
struct ImageTemp {
    Image* _p;
    ImageTemp(Image* p) : _p(p) {}
    ~ImageTemp() {
        if (_p)
            _p->release();
    }
};

struct Faces {
    Image* p[6];
    Faces() {
        for (igS32 i = 0; i < 6; i++)
            p[i] = 0;
    }
    ~Faces() {
        for (igS32 i = 5; i >= 0; i--) {
            if (p[i])
                p[i]->release();
        }
    }
    void set(igS32 i, Image* image) {
        if (image)
            image->addRef();
        if (p[i])
            p[i]->release();
        p[i] = image;
    }
};

static inline char* makeString(const char* text) {
    if (!text)
        return 0;
    if (!lbl_802333A8) {
        void* pool = (void*)fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    return (char*)fn_800468DC(lbl_802333A8, text);
}

extern "C" void fn_8010B12C(Texture* texture) {
    Faces faces;
    for (igS32 i = 0; i < 6; i++) {
        faces.set(i, texture->faces[i]);
        if (!faces.p[i])
            return;
    }
    if (faces.p[0]->_44) {
        for (igS32 i = 0; i < 6; i++) {
            ImageTemp converted(fn_800CC6E4(fn_8005A8B4(texture)));
            if (!fn_800C93D8(converted._p, 7, faces.p[i])) {
                if (i > 0)
                    return;
                break;
            }
            faces.set(i, converted._p);
        }
    }
    Image* first = faces.p[0];
    igS32 width = first->width;
    igS32 height = first->height;
    igS32 bytes = (first->_1C + (first->_20 + first->_24 + first->_28 + first->_48 + first->_40 + first->_54)) / 8;
    igS32 size = bytes * (width * height);
    igU8* buffer = (igU8*)fn_8004B0E8(size);
    memset(buffer, 0, size);
    fn_8010B804(width, height, bytes, faces.p[1], faces.p[0], faces.p[3], faces.p[2], faces.p[5], faces.p[4],
                buffer);
    ImageTemp image(fn_800CC6E4(fn_8005A8B4(texture)));
    {
        igStringRef name;
        name._p = makeString(lbl_80217D6C);
        fn_800C85F0(image._p, &name._p);
    }
    fn_800CC1CC(image._p, buffer, faces.p[0]->_2C, width, height);
    fn_8004B2E0(buffer);
    fn_80097578(texture, image._p, 0);
    texture->_2C = 0;
}

extern "C" void fn_8010B804(igS32 width, igS32 height, igS32 bytes, Image* face1, Image* face0, Image* face3,
                            Image* face2, Image* face5, Image* face4, igU8* dst) {
    igS32 pixels = width * height;
    igS32 total = bytes * pixels;
    igU8* mask = (igU8*)fn_8004B0E8(pixels);
    memset(mask, 0, pixels);
    for (igS32 y = 0; y < height; y++) {
        float t = 2.0f * ((float)y / (float)(height - 1) - 0.5f);
        float t2 = t * t;
        for (igS32 x = 0; x < width; x++) {
            float s = 2.0f * ((float)x / (float)(width - 1) - 0.5f);
            float s2 = s * s;
            if (!(s2 + t2 > 1.0f)) {
                float z = sqrtf(1.0f - s2 - t2);
                float v[3];
                float r[3];
                v[0] = s;
                v[1] = t;
                v[2] = z;
                for (igS32 i = 0; i < 3; i++)
                    r[i] = 2.0f * (z * v[i]);
                r[2] = r[2] - 1.0f;
                igS32 index = x + y * width;
                igU8* out = dst + bytes * index;
                igS32 face = fn_8010BCF4(r);
                Image* image = 0;
                if (face == 1)
                    image = face1;
                else if (face == 0)
                    image = face0;
                else if (face == 3)
                    image = face3;
                else if (face == 2)
                    image = face2;
                else if (face == 5)
                    image = face5;
                else if (face == 4)
                    image = face4;
                if (!image)
                    mask[index] = 1;
                else
                    fn_8010BE08(r, image, &face, out);
            }
        }
    }
    /* Fill the pixels with no face from their unmasked neighbours. */
    igS32 last = total - bytes;
    for (igS32 y = 0; y < height; y++) {
        igS32 row = y * width;
        for (igS32 x = 0; x < width; x++) {
            igS32 pixel = bytes * (x + row);
            if (mask[x + row] == 1) {
                float sum[4];
                igS32 offsets[4];
                offsets[0] = bytes * (x + (y - 1) * width);
                offsets[1] = bytes * (x + (y + 1) * width);
                offsets[2] = bytes * (x + row - 1);
                offsets[3] = bytes * (x + row + 1);
                memset(sum, 0, sizeof(sum));
                igS32 count = 0;
                for (igS32 k = 0; k < 4; k++) {
                    igS32 offset = offsets[k];
                    if (offset >= 0 && offset <= last && mask[offset / bytes] == 0) {
                        count++;
                        for (igS32 c = 0; c < bytes; c++)
                            sum[c] += (float)(igU32)dst[offset + c];
                    }
                }
                if (count != 0) {
                    for (igS32 k = 0; k < 4; k++)
                        sum[k] /= (float)count;
                    for (igS32 c = 0; c < bytes; c++)
                        dst[pixel + c] = (igU8)(int)sum[c];
                }
            }
        }
    }
    fn_8004B2E0(mask);
}

/* Cube face of a direction: 0/1 for
 * x < 0 / x > 0, 2/3 for y, 4/5 for z, -1 when no axis dominates. */
extern "C" igS32 fn_8010BCF4(float* dir) {
    float a[3];
    a[0] = dir[0];
    a[1] = dir[1];
    a[2] = dir[2];
    for (igS32 i = 0; i < 3; i++) {
        if (a[i] < 0.0f)
            a[i] *= -1.0f;
    }
    igS32 face = -1;
    if (a[0] > a[1] && a[0] > a[2]) {
        if (dir[0] < 0.0f)
            face = 0;
        else if (dir[0] > 0.0f)
            face = 1;
    } else if (a[1] > a[0] && a[1] > a[2]) {
        if (dir[1] < 0.0f)
            face = 2;
        else if (dir[1] > 0.0f)
            face = 3;
    } else if (a[2] > a[0] && a[2] > a[1]) {
        if (dir[2] < 0.0f)
            face = 4;
        else if (dir[2] > 0.0f)
            face = 5;
    }
    return face;
}

static inline void scale(float* dir, float k) {
    dir[0] *= k;
    dir[1] *= k;
    dir[2] *= k;
}

/* Copies the texel of `image` that direction `dir` hits on cube face `*face`. */
extern "C" void fn_8010BE08(float* dir, Image* image, igS32* face, igU8* out) {
    igS32 row = 0;
    igS32 column = 0;
    igS32 width = image->width;
    igS32 height = image->height;
    igS32 bytes = image->bytes;
    igU8* data = image->data;
    if (*face == 0 || *face == 1) {
        if (0.0f != dir[0])
            scale(dir, -1.0f / dir[0]);
        dir[1] *= -1.0f;
        dir[1] += 1.0f;
        dir[2] += 1.0f;
        scale(dir, *(float*)(lbl_80217D50 + 0x28));
        if (*face == 1)
            row = (igS32)((1.0f - dir[1]) * (float)height);
        else
            row = (igS32)(dir[1] * (float)height);
        column = (igS32)(dir[2] * (float)width);
    } else if (*face == 4 || *face == 5) {
        if (0.0f != dir[2])
            scale(dir, -1.0f / dir[2]);
        dir[1] *= -1.0f;
        dir[1] += 1.0f;
        if (*face == 5)
            dir[0] *= -1.0f;
        dir[0] += 1.0f;
        scale(dir, *(float*)(lbl_80217D50 + 0x2C));
        if (*face == 4)
            column = (igS32)((1.0f - dir[0]) * (float)width);
        else
            column = (igS32)(dir[0] * (float)width);
        if (*face == 5)
            row = (igS32)((1.0f - dir[1]) * (float)height);
        else
            row = (igS32)(dir[1] * (float)height);
    } else if (*face == 2 || *face == 3) {
        if (0.0f != dir[1])
            scale(dir, -1.0f / dir[1]);
        dir[2] *= -1.0f;
        dir[2] += 1.0f;
        dir[0] += 1.0f;
        scale(dir, *(float*)(lbl_80217D50 + 0x30));
        if (*face == 3)
            column = (igS32)((1.0f - dir[0]) * (float)width);
        else
            column = (igS32)(dir[0] * (float)width);
        row = (igS32)(dir[2] * (float)height);
    }
    const igU8* src = data + bytes * (row * width + column);
    for (igS32 i = 0; i < bytes; i++)
        *out++ = *src++;
}
