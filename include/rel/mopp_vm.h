#ifndef REL_MOPP_VM_H
#define REL_MOPP_VM_H

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

// Havok MOPP byte code and the hit list its virtual machines fill.
struct MoppCode {
    u8 pad00[0x10];
    f32 offset[3];
    f32 scale;
    u8 data[4];
};

struct MoppHit {
    u32 id;
    u32 prop;
};

extern "C" void fn_1_236A84(void* array, s32 count, s32 size); // hkArray reserve
extern "C" char* fn_1_23624C(void);                            // error handler singleton
extern "C" void fn_1_2380DC(void* stream, const char* fmt, ...);
extern "C" void fn_1_2381A0(void* stream);

struct MoppHits {
    MoppHit* data;
    s32 size;
    s32 capacity;

    void push(const MoppHit& hit) {
        if (size == (capacity & 0x7FFFFFFF)) {
            fn_1_236A84(this, size != 0 ? size << 1 : 1, sizeof(MoppHit));
        }
        data[size++] = hit;
    }
};

#endif
