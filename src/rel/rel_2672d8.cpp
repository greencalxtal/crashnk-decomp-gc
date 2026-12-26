// REL unit .text 0x2672D8..0x267A80: fn_1_2672D8
// vector erase range (12-byte elements: move tail
// left via fn_1_2680D8, free +0x8 buffers of the
// vacated tail via fn_1_236D24 with addic tests);
// fn_1_2673D8 vector insert_n (length_error throw
// over 0x15555555, fast-path construct/fill via
// fn_1_26812C/fn_1_2680D8 or grow via fn_1_236CD0
// into a temp vector swapped in, fn_1_266CF0 cleanup);
// fn_1_267808 vector clear (reverse fn_1_236D24 on
// +0x8 fields); fn_1_267888 tree insert node
// (fn_1_236CD0 0x38/0xE alloc, 11-word copy from
// arg4 at +0xC, parent slot store, fn_1_23B41C link).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1A808[];
extern char lbl_1_rodata_1A824[];
extern char lbl_1_rodata_1A85C[];

extern "C" {
u32 strlen(const char* s);
void strcpy(char* dst, const char* src);
void* memcpy(void* dst, const void* src, u32 n);
void* fn_1_2672D8(void* arg0, char* arg1, char* arg2);
void fn_1_2673D8(void* arg0, char* arg1, u32 arg2, void* arg3);
void fn_1_267808(void* arg0);
void* fn_1_267888(void* arg0, void* arg1, u8 arg2, u8 arg3, void* arg4);
void fn_1_2680D8(void* dst, void* src);
void fn_1_26812C(void* dst, void* src);
void* fn_1_236CD0(s32 size, int align);
void fn_1_236D24(void* ptr);
void fn_1_258AA8(void** out, void* buf);
void* fn_80006D70(u32 size);
void fn_800081C4(const char* str, void** exc, void* fn);
void fn_1_266CF0(void* vec, int minus1);
void fn_1_23B41C(void* node, void* arg);
void fn_1_2588C4(void);
}

struct Vec12 {
    u32 capacity;
    u32 count;
    u32 data;
};

extern "C" void* fn_1_2672D8(void* arg0_, char* first, char* last) {
    char* vec = (char*)arg0_;
    if (first == last) {
        return first;
    }
    char* end = *(char**)(vec + 8) + *(s32*)(vec + 4) * 12;
    s32 tail = (s32)(end - last) / 12;
    if (tail != 0) {
        char* d = first;
        char* s = last;
        while (s < end) {
            fn_1_2680D8(d, s);
            s += 12;
            d += 12;
        }
    }
    char* p = first + tail * 12;
    while (p < end) {
        if (p != 0) {
            if (p != 0) {
                if (p != 0) {
                    if (p != 0) {
                        if (*(void**)(p + 8) != 0) {
                            fn_1_236D24(*(void**)(p + 8));
                        }
                    }
                }
            }
        }
        p += 12;
    }
    *(s32*)(vec + 4) = *(s32*)(vec + 4) - (s32)((last - first) / 12);
    return first;
}

extern "C" void fn_1_2673D8(void* arg0_, char* pos, u32 count,
                            void* valueObj_) {
    char* vec = (char*)arg0_;
    char* valueObj = (char*)valueObj_;
    if (count != 0) {
        if (count > 0x15555555 ||
            *(u32*)(vec + 4) > 0x15555555 - count) {
            void* exc[2];
            exc[0] = lbl_1_data_35578;
            exc[0] = lbl_1_data_35568;
            fn_1_258AA8(&exc[1], fn_80006D70(strlen(lbl_1_rodata_1A808) + 1));
            strcpy((char*)exc[1], lbl_1_rodata_1A808);
            exc[0] = lbl_1_data_35558;
            fn_800081C4(lbl_1_rodata_1A824, exc, (void*)&fn_1_2588C4);
        }
        u32 oldCount = *(u32*)(vec + 4);
        u32 newSize = oldCount + count;
        u32 remaining = count;
        if (newSize <= *(u32*)(vec + 0)) {
            char* end = *(char**)(vec + 8) + oldCount * 12;
            u32 tail = (u32)(end - pos) / 12;
            char* srcAdj = valueObj;
            if (count > tail) {
                char* p = end;
                while (remaining > tail) {
                    if (p != 0) {
                        fn_1_26812C(p, valueObj);
                    }
                    p += 12;
                    remaining -= 1;
                    *(u32*)(vec + 4) = *(u32*)(vec + 4) + 1;
                }
                char* q = pos;
                while (q < end) {
                    if (p != 0) {
                        fn_1_26812C(p, q);
                    }
                    q += 12;
                    p += 12;
                    *(u32*)(vec + 4) = *(u32*)(vec + 4) + 1;
                }
            } else {
                u32 bytes = remaining * 12;
                char* dstP = end;
                char* srcP = end - bytes;
                while (srcP < end) {
                    if (dstP != 0) {
                        fn_1_26812C(dstP, srcP);
                    }
                    srcP += 12;
                    dstP += 12;
                    *(u32*)(vec + 4) = *(u32*)(vec + 4) + 1;
                }
                u32 shiftBytes = (tail - remaining) * 12;
                char* bound = end - shiftBytes;
                if ((u32)valueObj <= (u32)bound && valueObj < end) {
                    srcAdj = valueObj + bytes;
                }
                char* mv = pos + shiftBytes;
                while (mv > pos) {
                    end -= 12;
                    mv -= 12;
                    fn_1_2680D8(end, mv);
                }
            }
            char* f = pos;
            while (remaining != 0) {
                fn_1_2680D8(f, srcAdj);
                f += 12;
                remaining -= 1;
            }
            return;
        }
        struct Vec12 tmp;
        tmp.capacity = 0;
        tmp.count = 0;
        tmp.data = 0;
        u32 newCap = *(u32*)(vec + 0);
        if (newCap == 0) {
            newCap = 1;
        }
        while (newSize > newCap) {
            if (newCap < 0x0AAAAAAA) {
                newCap *= 2;
            } else {
                newCap = 0x15555555;
            }
        }
        char* newData = (char*)fn_1_236CD0((s32)newCap * 12, 0xE);
        tmp.capacity = newCap;
        tmp.data = (u32)newData;
        char* oldData = *(char**)(vec + 8);
        char* oldEnd = oldData + oldCount * 12;
        char* dst = newData;
        char* srcP = oldData;
        while (srcP < pos) {
            if (dst != 0) {
                fn_1_26812C(dst, srcP);
            }
            srcP += 12;
            dst += 12;
            tmp.count = tmp.count + 1;
        }
        while (remaining != 0) {
            if (dst != 0) {
                fn_1_26812C(dst, valueObj);
            }
            dst += 12;
            remaining -= 1;
            tmp.count = tmp.count + 1;
        }
        char* tailSrc = pos;
        while (tailSrc < oldEnd) {
            if (dst != 0) {
                fn_1_26812C(dst, tailSrc);
            }
            tailSrc += 12;
            dst += 12;
            tmp.count = tmp.count + 1;
        }
        if ((void*)&tmp != (void*)vec) {
            u32 t = tmp.capacity;
            tmp.capacity = *(u32*)(vec + 0);
            *(u32*)(vec + 0) = t;
            t = tmp.data;
            tmp.data = *(u32*)(vec + 8);
            *(u32*)(vec + 8) = t;
            t = tmp.count;
            tmp.count = *(u32*)(vec + 4);
            *(u32*)(vec + 4) = t;
        }
        fn_1_266CF0(&tmp, -1);
    }
}

extern "C" void fn_1_267808(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* begin = *(char**)(arg0 + 8);
    char* p = begin + *(s32*)(arg0 + 4) * 12;
    while (p > begin) {
        p -= 12;
        if (p != 0) {
            if (p != 0) {
                if (p != 0) {
                    if (p != 0) {
                        if (*(void**)(p + 8) != 0) {
                            fn_1_236D24(*(void**)(p + 8));
                        }
                    }
                }
            }
        }
    }
    *(s32*)(arg0 + 4) = 0;
}

extern "C" void* fn_1_267888(void* tree_, void* parent_, u8 arg2, u8 arg3,
                             void* src_) {
    char* tree = (char*)tree_;
    char* parent = (char*)parent_;
    char* src = (char*)src_;
    if (*(u32*)(tree + 0) > 0xFFFFFFFEu) {
        void* exc[2];
        exc[0] = lbl_1_data_35578;
        exc[0] = lbl_1_data_35568;
        fn_1_258AA8(&exc[1], fn_80006D70(strlen(lbl_1_rodata_1A85C) + 1));
        strcpy((char*)exc[1], lbl_1_rodata_1A85C);
        exc[0] = lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1A824, exc, (void*)&fn_1_2588C4);
    }
    void* node_ = fn_1_236CD0(0x38, 0xE);
    char* node = (char*)node_;
    char* payload = node + 0xC;
    if (payload != 0) {
        memcpy(payload, src, 0x2C);
    }
    *(void**)(node + 4) = 0;
    *(void**)(node + 0) = 0;
    *(u32*)(node + 8) = (u32)parent_ | (*(u32*)(node + 8) & 1);
    if (arg2 != 0) {
        *(void**)(parent + 0) = node_;
    } else {
        *(void**)(parent + 4) = node_;
    }
    *(u32*)(tree + 0) = *(u32*)(tree + 0) + 1;
    fn_1_23B41C(node_, *(void**)(tree + 4));
    if (arg3 != 0) {
        *(void**)(tree + 0xC) = node_;
    }
    return node_;
}
