// REL unit .text 0x21F6EC..0x21F998: fn_1_220C20(arg0, arg1); when
// arg1 is zero, byte-reverse the two words of each entry in the
// +0x64 list, clear the +0x68 list, then for each +0x64 entry build
// an identity-matrix segment object (fn_1_21C1FC + fn_1_21E5C0) and
// append it to the +0x68 list.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_1_220C20(void* arg0, u8 arg1);
void* fn_1_21C1FC(void* arg0);
void fn_1_21E5C0(void* obj, f32* matrix);
void* fn_8005A8B4(void* arg);
void fn_8005B9F8(void* list, void* item);
void fn_800590E4(void* p);
}

static inline void reverse4(unsigned char* b) {
    u8 t0 = b[0];
    u8 t1 = b[1];
    b[0] = b[3];
    b[1] = b[2];
    b[2] = t1;
    b[3] = t0;
}

static inline void clearList(char* list) {
    s32 count = *(s32*)(list + 8);
    void** items = *(void***)(list + 0x10);
    for (s32 i = 0; i < count; i++) {
        RefObj* item = (RefObj*)items[i];
        if (item != 0) {
            item->refs--;
            if ((item->refs & 0x7FFFFF) == 0) fn_800590E4(item);
        }
    }
    s32 n = *(s32*)(list + 8);
    s32 off = 0;
    s32 ctr = n;
    if (n > 0) {
        do {
            items[off / 4] = 0;
            off += 4;
            ctr--;
        } while (ctr != 0);
    }
    *(s32*)(list + 8) = 0;
}

extern "C" void fn_1_21F6EC(void* arg0_, u8 arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_220C20(arg0_, arg1);
    if (arg1 != 0) {
        return;
    }
    char* list64 = *(char**)(arg0 + 0x64);
    s32 count = *(s32*)(list64 + 8);
    void** items = *(void***)(list64 + 0x10);
    for (s32 i = 0; i < count; i++) {
        char* entry = (char*)items[i];
        unsigned char b0[4];
        unsigned char b1[4];
        b0[0] = (unsigned char)entry[0];
        b0[1] = (unsigned char)entry[1];
        b0[2] = (unsigned char)entry[2];
        b0[3] = (unsigned char)entry[3];
        reverse4(b0);
        b1[0] = (unsigned char)entry[4];
        b1[1] = (unsigned char)entry[5];
        b1[2] = (unsigned char)entry[6];
        b1[3] = (unsigned char)entry[7];
        reverse4(b1);
        s32 curCount = *(s32*)(list64 + 8);
        if (curCount != 0 && i >= 0 && i < curCount) {
            entry[0] = (char)b0[0];
            entry[1] = (char)b0[1];
            entry[2] = (char)b0[2];
            entry[3] = (char)b0[3];
            entry[4] = (char)b1[0];
            entry[5] = (char)b1[1];
            entry[6] = (char)b1[2];
            entry[7] = (char)b1[3];
        }
    }
    clearList(*(char**)(arg0 + 0x68));
    s32 count64 = *(s32*)(*(char**)(arg0 + 0x64) + 8);
    for (s32 i = 0; i < count64; i++) {
        f32 matrix[8] = {0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f};
        fn_8005A8B4(arg0_);
        RefObj* obj = (RefObj*)fn_1_21C1FC(arg0_);
        fn_1_21E5C0(obj, matrix);
        *(f32*)((char*)obj + 8) = *(f32*)(arg0 + 0x34);
        fn_8005B9F8(*(void**)(arg0 + 0x68), obj);
        if (obj != 0) {
            obj->refs--;
            if ((obj->refs & 0x7FFFFF) == 0) fn_800590E4(obj);
        }
    }
}
