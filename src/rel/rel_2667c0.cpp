// REL unit .text 0x2667C0..0x266C80: fn_1_2667C0
// lower_bound over the +4 tree by lexicographic key
// (node (+0x10,+0x14,+0xC) vs arg2 (+4,+8,+0)) with
// the MWCC cntlzw unsigned-compare idiom, candidate
// = last left turn (sentinel arg1+4); fn_1_2668D4
// vector<u16> insert of arg2 copies of *arg3 with
// length_error throw (fn_1_258AA8 buffer, fn_800081C4
// with fn_1_2588C4), fast-path memmove or grow via
// fn_1_236CD0 + two memcpys; fn_1_266C00 resize via
// fn_1_2673D8 grow / fn_1_2672D8 shrink (12-byte items).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1A808[];
extern char lbl_1_rodata_1A824[];

extern "C" {
u32 strlen(const char* s);
void strcpy(char* dst, const char* src);
void* memcpy(void* dst, const void* src, u32 n);
void* memmove(void* dst, const void* src, u32 n);
void fn_1_2667C0(void** out, void* arg1_, void* arg2_);
void fn_1_2668D4(void* arg0_, u16* arg1, u32 arg2, u16* arg3);
void fn_1_266C00(void* arg0, u32 arg1);
void* fn_1_236CD0(s32 size, int align);
void fn_1_236D24(void* ptr);
void fn_1_258AA8(void** out, void* buf);
void* fn_80006D70(u32 size);
void fn_800081C4(const char* str, void** exc, void* fn);
void fn_1_2672D8(void* arg0, void* begin, void* end);
void fn_1_2673D8(void* arg0, void* endPtr, u32 diff, void* list, int zero);
void fn_1_2588C4(void);
}

extern "C" void fn_1_2667C0(void** out, void* arg1_, void* arg2_) {
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* node = *(char**)(arg1 + 4);
    void** candidate = (void**)(arg1 + 4);
    while (node != 0) {
        u32 less;
        if (*(u32*)(node + 0x10) != *(u32*)(arg2 + 4)) {
            less = *(u32*)(arg2 + 4) < *(u32*)(node + 0x10) ? 1 : 0;
        } else if (*(u32*)(node + 0x14) != *(u32*)(arg2 + 8)) {
            less = *(u32*)(arg2 + 8) < *(u32*)(node + 0x14) ? 1 : 0;
        } else {
            less = *(u32*)(arg2 + 0) < *(u32*)(node + 0xC) ? 1 : 0;
        }
        if (less != 0) {
            candidate = (void**)node;
            node = *(char**)(node + 0);
        } else {
            node = *(char**)(node + 4);
        }
    }
    if (candidate == (void**)(arg1 + 4)) {
        *out = arg1 + 4;
        return;
    }
    char* cand = (char*)candidate;
    u32 nodeLess;
    if (*(u32*)(arg2 + 4) != *(u32*)(cand + 0x10)) {
        nodeLess = *(u32*)(cand + 0x10) < *(u32*)(arg2 + 4) ? 1 : 0;
    } else if (*(u32*)(arg2 + 8) != *(u32*)(cand + 0x14)) {
        nodeLess = *(u32*)(cand + 0x14) < *(u32*)(arg2 + 8) ? 1 : 0;
    } else {
        nodeLess = *(u32*)(cand + 0xC) < *(u32*)(arg2 + 0) ? 1 : 0;
    }
    if (nodeLess != 0) {
        *out = arg1 + 4;
    } else {
        *out = cand;
    }
}

extern "C" void fn_1_2668D4(void* arg0_, u16* pos, u32 count, u16* src) {
    if (count == 0) {
        return;
    }
    char* vec = (char*)arg0_;
    if (count > 0x7FFFFFFF || *(u32*)(vec + 4) > 0x7FFFFFFF - count) {
        void* exc[2];
        exc[0] = lbl_1_data_35578;
        exc[0] = lbl_1_data_35568;
        fn_1_258AA8(&exc[1], fn_80006D70(strlen(lbl_1_rodata_1A808) + 1));
        strcpy((char*)exc[1], lbl_1_rodata_1A808);
        exc[0] = lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1A824, exc, (void*)&fn_1_2588C4);
    }
    u32 oldCount = *(u32*)(vec + 4);
    u32 capacity = *(u32*)(vec + 0);
    u32 newSize = oldCount + count;
    u16* data = *(u16**)(vec + 8);
    u16* end = data + oldCount;
    s32 tail = (s32)(end - pos);
    if (newSize <= capacity) {
        u16* srcAdj = src;
        u16* bound = end - ((s32)count - tail);
        if ((u32)srcAdj <= (u32)bound && srcAdj < end) {
            srcAdj = src + count;
        }
        if (tail != 0) {
            memmove(end + count - tail, pos, tail * 2);
        }
        for (u32 i = 0; i < count; i++) {
            pos[i] = *srcAdj;
        }
        *(u32*)(vec + 4) = oldCount + count;
        return;
    }
    u16* oldData = data;
    u32 newCap = capacity;
    if (newCap == 0) {
        newCap = 1;
    }
    while (newSize > newCap) {
        if (newCap < 0x3FFFFFFF) {
            newCap *= 2;
        } else {
            newCap = 0x7FFFFFFF;
        }
    }
    u16* newData = (u16*)fn_1_236CD0((s32)newCap * 2, 0xE);
    *(u16**)(vec + 8) = newData;
    for (u32 i = 0; i < count; i++) {
        (newData + tail)[i] = *src;
    }
    if (oldData != 0) {
        memcpy(newData, oldData, tail * 2);
        memcpy(newData + tail + count, oldData + tail,
               (oldCount - tail) * 2);
        fn_1_236D24(oldData);
    }
    *(u32*)(vec + 4) = newSize;
    *(u32*)(vec + 0) = newCap;
}

extern "C" void fn_1_266C00(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    u32 count = *(u32*)(arg0 + 4);
    if (arg1 > count) {
        struct List {
            s32 f0;
            s32 count2;
            u32 data;
        };
        struct List list;
        list.f0 = 0;
        list.count2 = 0;
        list.data = 0;
        fn_1_2673D8(arg0_, *(char**)(arg0 + 8) + count * 12, arg1 - count,
                    &list, 0);
        if (list.data != 0) {
            fn_1_236D24((void*)list.data);
        }
    } else if (arg1 < count) {
        fn_1_2672D8(arg0_, *(char**)(arg0 + 8) + arg1 * 12,
                    *(char**)(arg0 + 8) + count * 12);
    }
}
