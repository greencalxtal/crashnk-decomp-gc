// REL unit .text 0x23B73C..0x23C364 region (through
// fn_1_23B85C): fn_1_23B73C copies the name token, dispatches
// on its last byte ('l') to fn_1_23BB18 or fn_1_23B85C, then
// decrements the buffer refcount; fn_1_23B85C builds the
// vertex/index data through the token readers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef signed long s32;
typedef float f32;

extern char lbl_1_data_33DCC[];
extern char lbl_1_data_34298[];

extern "C" {
s32 fn_1_23B73C(void* arg0, s32 arg1, f32 f28);
void fn_1_23B85C(void* arg0, s32 arg1, f32 f28);
s32 fn_1_23BB18(void* arg0, s32 arg1);
void* fn_1_237DCC(void* arg0, s32 arg1);
u8 fn_1_2375F4(void* arg0);
void* fn_1_237F48(void* ctx, void* str);
void fn_1_237544(void* obj, int zero);
s32 fn_1_2395CC(char* s);
void* fn_1_23970C(s32 size);
void fn_1_2396A0(void* dst, void* src, s32 size);
void fn_1_2396E0(void* arg0);
void* fn_1_236D64(int size, int align);
void* fn_1_2EDBD8(void* arg0);
void* fn_1_23624C();
void fn_1_237C30(void* stream, s32* out);
void fn_1_237BCC(void* stream, s16* out);
void fn_1_237C94(void* stream, f32* out);
void fn_1_23BD40(void* obj, s32 n);
void fn_1_23C1B8(void* obj, s32 n);
void fn_1_23BDB0(void* obj, void* ptr, int one, void* shorts, s16 a, s16 b, s16 c);
void fn_1_2ED7D4(void* obj, void* buf);
void fn_1_2ED510(void* obj, void* buf, s32 n);
void fn_1_23C304(void* obj, int zero);
void fn_1_1DAA48(void* obj, int zero);
}

extern "C" s32 fn_1_23B73C(void* arg0_, s32 arg1, f32 f28) {
    char* arg0 = (char*)arg0_;
    void* streamObj[2];
    fn_1_237DCC(streamObj, (s32)arg0_);
    if (fn_1_2375F4(streamObj) == 0) {
        void* ctx = fn_1_237F48((char*)fn_1_23624C() + 0x18, arg0_);
        fn_1_237F48(ctx, lbl_1_data_34298);
        streamObj[0] = lbl_1_data_33DCC;
        fn_1_237544(streamObj, 0);
        return 0;
    }
    s32 len = fn_1_2395CC(arg0);
    char* bufAlloc = (char*)fn_1_23970C(len);
    char* buf = bufAlloc + 0xC;
    s32* sp8 = (s32*)buf;
    fn_1_2396A0(buf, arg0_, len + 1);
    s32 result;
    if (*(u8*)(buf + *(s32*)bufAlloc - 1) == 0x6C) {
        result = fn_1_23BB18(streamObj, arg1);
    } else {
        fn_1_23B85C(streamObj, arg1, f28);
        result = 0;
    }
    s32 count = sp8[-1] - 1;
    *(s32*)(bufAlloc + 8) = count;
    if (count < 0) {
        fn_1_2396E0(bufAlloc);
    }
    streamObj[0] = lbl_1_data_33DCC;
    fn_1_237544(streamObj, 0);
    return result;
}

struct TriShorts {
    s16 a;
    s16 b;
    s16 c;
};

extern "C" void fn_1_23B85C(void* arg0_, s32 arg1, f32 f28) {
    (void)arg1;
    char* stream = (char*)arg0_;
    char* created = (char*)fn_1_236D64(0x2C, 0x12);
    *(s32*)(created + 4) = 0x2C;
    void* obj31 = created;
    if (created != 0) {
        obj31 = fn_1_2EDBD8(created);
    }
    s32 local4C = 0;
    void* local50 = 0;
    s32 local54 = 0;
    s32 local40 = 0;
    s32 local44 = 0;
    void* local48 = 0;
    s32 count14 = 0;
    fn_1_237C30(stream, &count14);
    fn_1_23BD40(&local4C, count14);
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
    fn_1_2ED7D4(obj31, (void*)local54);
    s32 count10 = 0;
    fn_1_237C30(stream, &count10);
    fn_1_23C1B8(&local40, count10);
    s32 j = 0;
    while (j < count10) {
        s32 innerCount = 0;
        fn_1_237C30(stream, &innerCount);
        s16 shortA = 0;
        s16 shortB = 0;
        fn_1_237BCC(stream, &shortA);
        fn_1_237BCC(stream, &shortB);
        s32 k = 1;
        while (k < innerCount - 1) {
            s16 shortC = 0;
            fn_1_237BCC(stream, &shortC);
            TriShorts shorts;
            shorts.a = shortA;
            shorts.b = shortB;
            shorts.c = shortC;
            fn_1_23BDB0(&local40, (char*)local48 + local44 * 6, 1, &shorts, shortC,
                        shortB, shortB);
            k++;
            shortA = shortB;
            shortB = shortC;
        }
        j++;
    }
    fn_1_2ED510(obj31, local48, local44);
    fn_1_23C304(&local40, 0);
    fn_1_1DAA48(&local4C, 0);
}
