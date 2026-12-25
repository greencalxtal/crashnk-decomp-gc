// REL unit .text 0x23BB18..0x23C364 region (through
// fn_1_23C1B8): fn_1_23BB18 builds vertex/index data like
// fn_1_23B85C but with a fixed three-short face read;
// fn_1_23BD40 resizes the vertex list (grow through
// fn_1_1DA4C4, shrink through fn_1_23C364); fn_1_23BDB0 is the
// vector<6-byte>::insert and fn_1_23C1B8 the reserve, both with
// length-error aborts and doubling growth.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed long s32;
typedef float f32;

extern char __files[];
extern char lbl_1_data_3429C[];
extern double lbl_1_data_342BC[];

struct Vec6 {
    u32 cap;        // +0x00
    u32 size;       // +0x04
    unsigned char* begin;   // +0x08
};

struct TriShort {
    u16 a;
    u16 b;
    u16 c;
};

extern "C" {
void fn_1_23BB18(void* arg0, s32 arg1, f32 f28);
void fn_1_23BD40(void* arg0, u32 arg1);
void fn_1_23BDB0(void* arg0, void* arg1, u32 arg2, void* arg3);
void fn_1_23C1B8(void* arg0, u32 arg1);
void fn_1_237C30(void* stream, s32* out);
void fn_1_237BCC(void* stream, u16* out);
void fn_1_237C94(void* stream, f32* out);
void* fn_1_236D64(int size, int align);
void* fn_1_2EDBD8(void* arg0);
void fn_1_2ED7D4(void* obj, void* buf);
void fn_1_2ED510(void* obj, void* buf, s32 n);
void fn_1_23C304(void* obj, int zero);
void fn_1_1DAA48(void* obj, int zero);
void fn_1_1DA4C4(void* vec, void* pos, u32 n, void* value);
void* fn_1_23C364(void* vec, void* first, void* last);
void* fn_1_236CD0(int size, int align);
int fprintf(void* fp, const char* fmt, ...);
void abort();
void fn_1_23C424(void* vec);
void fn_1_236D24(void* p);
}

extern "C" void fn_1_23BB18(void* arg0_, s32 arg1, f32 f28) {
    char* stream = (char*)arg0_;
    (void)arg1;
    char* created = (char*)fn_1_236D64(0x2C, 0x12);
    *(s32*)(created + 4) = 0x2C;
    void* obj = created;
    if (created != 0) {
        obj = fn_1_2EDBD8(created);
    }
    s32 local4C = 0;
    void* local50 = 0;
    s32 local54 = 0;
    s32 local40 = 0;
    s32 local44 = 0;
    void* local48 = 0;
    s32 count14 = 0;
    fn_1_237C30(stream, &count14);
    fn_1_23BD40(&local4C, (u32)count14);
    f32 scaleX = *(f32*)(stream + 0);
    f32 scaleY = *(f32*)(stream + 4);
    f32 scaleZ = *(f32*)(stream + 8);
    s32 i = 0;
    s32 off = 0;
    while (i < count14) {
        f32 v[3];
        fn_1_237C94(stream, &v[0]);
        fn_1_237C94(stream, &v[1]);
        fn_1_237C94(stream, &v[2]);
        char* entry = (char*)local54 + off;
        *(f32*)(entry + 0) = v[0] * scaleX;
        *(f32*)(entry + 4) = v[1] * scaleY;
        *(f32*)(entry + 8) = v[2] * scaleZ;
        *(f32*)(entry + 0xC) = f28;
        i++;
        off += 0x10;
    }
    fn_1_2ED7D4(obj, (void*)local54);
    s32 count10 = 0;
    fn_1_237C30(stream, &count10);
    fn_1_23C1B8(&local40, (u32)count10);
    s32 j = 0;
    while (j < count10) {
        u16 shortA = 0;
        u16 shortB = 0;
        u16 shortC = 0;
        fn_1_237BCC(stream, &shortA);
        fn_1_237BCC(stream, &shortB);
        fn_1_237BCC(stream, &shortC);
        TriShort shorts;
        shorts.a = shortA;
        shorts.b = shortB;
        shorts.c = shortC;
        fn_1_23BDB0(&local40, (char*)local48 + local44 * 6, 1, &shorts);
        j++;
    }
    fn_1_2ED510(obj, local48, local44);
    fn_1_23C304(&local40, 0);
    fn_1_1DAA48(&local4C, 0);
}

extern "C" void fn_1_23BD40(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 cap = *(u32*)(arg0 + 4);
    if (arg1 > cap) {
        char* buf = *(char**)(arg0 + 8);
        s32 local[4] __attribute__((aligned(16)));
        fn_1_1DA4C4(arg0_, buf + cap * 0x10, arg1 - cap, local);
        return;
    }
    if (arg1 < cap) {
        char* buf = *(char**)(arg0 + 8);
        fn_1_23C364(arg0_, buf + arg1 * 0x10, buf + cap * 0x10);
    }
}

extern "C" void fn_1_23BDB0(void* arg0_, void* arg1_, u32 arg2, void* arg3_) {
    Vec6* v = (Vec6*)arg0_;
    unsigned char* pos = (unsigned char*)arg1_;
    TriShort* value = (TriShort*)arg3_;
    u32 n = arg2;
    if (n == 0) {
        return;
    }
    if (n > 0x2AAAAAAA || v->size > 0x2AAAAAAA - n) {
        fprintf((void*)((char*)__files + 0xA0), lbl_1_data_3429C, __files);
        abort();
    }
    if (v->size + n <= v->cap) {
        unsigned char* end = v->begin + v->size * 6;
        u32 tail = (u32)(end - pos) / 6;
        u32 left = n;
        TriShort* val = value;
        if (left > tail) {
            unsigned char* dst = end;
            while (left > tail) {
                *(TriShort*)dst = *value;
                dst += 6;
                left--;
                v->size++;
            }
            unsigned char* src = pos;
            while (src < end) {
                *(TriShort*)dst = *(TriShort*)src;
                dst += 6;
                src += 6;
                v->size++;
            }
            unsigned char* d = pos;
            while (left != 0) {
                *(TriShort*)d = *val;
                d += 6;
                left--;
            }
        } else {
            unsigned char* dst = end;
            unsigned char* src = end - n * 6;
            while (src < end) {
                *(TriShort*)dst = *(TriShort*)src;
                dst += 6;
                src += 6;
                v->size++;
            }
            unsigned char* shiftend = pos + (tail - n) * 6;
            unsigned char* dst2 = end;
            if ((unsigned char*)val >= shiftend && (unsigned char*)val < end) {
                val = (TriShort*)((unsigned char*)val + n * 6);
            }
            while (shiftend > pos) {
                shiftend -= 6;
                dst2 -= 6;
                *(TriShort*)dst2 = *(TriShort*)shiftend;
            }
            unsigned char* d = pos;
            while (left != 0) {
                *(TriShort*)d = *val;
                d += 6;
                left--;
            }
        }
        return;
    }
    unsigned char* oldBegin = v->begin;
    u32 newCap = v->cap != 0 ? v->cap : 1;
    while (v->size + n > newCap) {
        if (newCap < 0x15555555) {
            newCap *= 2;
        } else {
            newCap = 0x2AAAAAAA;
        }
    }
    unsigned char* newBegin = (unsigned char*)fn_1_236CD0((int)(newCap * 6), 0xE);
    unsigned char* dst = newBegin;
    unsigned char* src = oldBegin;
    while (src < pos) {
        *(TriShort*)dst = *(TriShort*)src;
        dst += 6;
        src += 6;
    }
    u32 left = n;
    while (left != 0) {
        *(TriShort*)dst = *value;
        dst += 6;
        left--;
    }
    unsigned char* tailEnd = oldBegin + v->size * 6;
    while (src < tailEnd) {
        *(TriShort*)dst = *(TriShort*)src;
        dst += 6;
        src += 6;
    }
    Vec6 tmp;
    tmp.cap = newCap;
    tmp.size = v->size + n;
    tmp.begin = newBegin;
    Vec6 old = *v;
    *v = tmp;
    fn_1_23C424(&old);
    if (old.begin != 0) {
        fn_1_236D24(old.begin);
    }
}

extern "C" void fn_1_23C1B8(void* arg0_, u32 arg1) {
    Vec6* v = (Vec6*)arg0_;
    if (arg1 <= v->cap) {
        return;
    }
    if (arg1 > 0x2AAAAAAA) {
        fprintf((void*)((char*)__files + 0xA0), (const char*)&lbl_1_data_342BC, __files);
        abort();
    }
    unsigned char* newBegin = (unsigned char*)fn_1_236CD0((int)(arg1 * 6), 0xE);
    unsigned char* dst = newBegin;
    unsigned char* src = v->begin;
    unsigned char* end = v->begin + v->size * 6;
    while (src < end) {
        *(TriShort*)dst = *(TriShort*)src;
        dst += 6;
        src += 6;
    }
    Vec6 tmp;
    tmp.cap = arg1;
    tmp.size = v->size;
    tmp.begin = newBegin;
    Vec6 old = *v;
    *v = tmp;
    fn_1_23C424(&old);
    if (old.begin != 0) {
        fn_1_236D24(old.begin);
    }
}
