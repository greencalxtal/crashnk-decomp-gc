// REL unit .text 0x263778..0x2642B4: fn_1_263778
// median-of-3 partial sort (min to arg0, max to
// arg1 via precomputed mfcr compare flags);
// fn_1_263898 ascending Hoare partition and
// fn_1_263A58 descending partition (pivot via
// arg2+4, entry-flag degenerate tails, second
// partition after the pivot swap); fn_1_263C48
// selection sort; fn_1_263CE8 erase range for
// 0x60-byte elements with unrolled move and an
// empty destructor tail loop; fn_1_263EA8 insert_n
// for 12-byte elements with length throw and
// fn_1_263718 cleanup.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1A568[];
extern char lbl_1_rodata_1A584[];

extern "C" {
u32 strlen(const char* s);
void strcpy(char* dst, const char* src);
void* memcpy(void* dst, const void* src, u32 n);
}

extern "C" {
void fn_1_2588C4(void);
void fn_1_263778(void* arg0, void* arg1, void* arg2);
f32* fn_1_263898(void* arg0, void* arg1, void* arg2);
f32* fn_1_263A58(void* arg0, void* arg1, void* arg2);
void fn_1_263C48(void* arg0, void* arg1);
void* fn_1_263CE8(void* arg0, void* arg1, void* arg2);
void fn_1_263EA8(void* arg0, void* arg1, u32 arg2, void* arg3);
void* fn_1_236CD0(s32 size, int align);
void fn_1_236D24(void* ptr);
void fn_1_258AA8(void** out, void* buf);
void* fn_80006D70(u32 size);
void fn_800081C4(const char* str, void** exc, void* fn);
void fn_1_263718(void* vec, int minus1);
}

static inline void swap12(char* a, char* b) {
    f32 t0 = *(f32*)(a + 0);
    f32 t1 = *(f32*)(a + 4);
    s32 t2 = *(s32*)(a + 8);
    *(f32*)(a + 0) = *(f32*)(b + 0);
    *(f32*)(a + 4) = *(f32*)(b + 4);
    *(s32*)(a + 8) = *(s32*)(b + 8);
    *(f32*)(b + 0) = t0;
    *(f32*)(b + 4) = t1;
    *(s32*)(b + 8) = t2;
}

extern "C" void fn_1_263778(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    f32 a = *(f32*)(arg0 + 0);
    f32 b = *(f32*)(arg1 + 0);
    f32 c = *(f32*)(arg2 + 0);
    s32 ge_ca = !(c < a);
    s32 ge_bc = !(b < c);
    if (ge_ca && ge_bc) {
        return;
    }
    if (!ge_ca && !ge_bc) {
        swap12(arg0, arg1);
        return;
    }
    if (b < a) {
        swap12(arg0, arg1);
    }
    if (!ge_ca) {
        swap12(arg0, arg2);
    } else {
        swap12(arg1, arg2);
    }
}

extern "C" f32* fn_1_263898(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    if (arg0 == arg1) {
        return (f32*)arg0_;
    }
    f32* pivotPtr = *(f32**)(arg2 + 4);
    char* hiEnd = arg1 - 12;
    s32 ltFirst = *(f32*)(arg0 + 0) < *pivotPtr;
    s32 geLast = !(*(f32*)(hiEnd + 0) < *pivotPtr);
    char* lo = arg0;
    if (ltFirst && geLast) {
        char* hi = hiEnd;
        lo = arg0 + 12;
        for (;;) {
            f32 loKey = *(f32*)lo;
            if (loKey < *pivotPtr) {
                lo += 12;
                continue;
            }
            f32 hiKey;
            do {
                hi -= 12;
                hiKey = *(f32*)hi;
            } while (!(hiKey < *pivotPtr));
            if (lo < hi) {
                swap12(lo, hi);
                lo += 12;
                continue;
            }
            return (f32*)lo;
        }
    }
    if (geLast) {
        while (lo != hiEnd) {
            hiEnd -= 12;
            if (lo == hiEnd) {
                return (f32*)lo;
            }
            if (!(*(f32*)hiEnd >= *pivotPtr)) {
                break;
            }
        }
        if (lo == hiEnd) {
            return (f32*)lo;
        }
        goto block22;
    }
    if (!ltFirst) {
        goto block22;
    }
    lo = arg0 + 12;
    while (lo != arg1 && *(f32*)lo < *pivotPtr) {
        lo += 12;
    }
    if (lo == arg1) {
        return (f32*)lo;
    }
block22:
    swap12(lo, hiEnd);
    {
        char* lo2 = lo + 12;
        char* hi2 = hiEnd;
        for (;;) {
            f32 k2;
            while ((k2 = *(f32*)lo2) < *pivotPtr) {
                lo2 += 12;
            }
            f32 f0v;
            do {
                hi2 -= 12;
                f0v = *(f32*)hi2;
            } while (!(f0v < *pivotPtr));
            if (lo2 < hi2) {
                swap12(lo2, hi2);
                lo2 += 12;
                continue;
            }
            return (f32*)lo2;
        }
    }
}

extern "C" f32* fn_1_263A58(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    if (arg0 == arg1) {
        return (f32*)arg0_;
    }
    f32* pivotPtr = *(f32**)(arg2 + 4);
    char* hiEnd = arg1 - 12;
    s32 geFirst = !(*pivotPtr < *(f32*)(arg0 + 0));
    s32 ltLast = *pivotPtr < *(f32*)(hiEnd + 0);
    char* lo = arg0;
    if (geFirst && ltLast) {
        char* hi = hiEnd;
        lo = arg0 + 12;
        for (;;) {
            if (!(*pivotPtr < *(f32*)lo)) {
                lo += 12;
                continue;
            }
            f32 hiKey;
            do {
                hi -= 12;
                hiKey = *(f32*)hi;
            } while (*pivotPtr < hiKey);
            if (lo < hi) {
                swap12(lo, hi);
                lo += 12;
                continue;
            }
            return (f32*)lo;
        }
    }
    if (ltLast) {
        while (lo != hiEnd) {
            hiEnd -= 12;
            if (lo == hiEnd) {
                return (f32*)lo;
            }
            if (!(*pivotPtr < *(f32*)hiEnd)) {
                break;
            }
        }
        if (lo == hiEnd) {
            return (f32*)lo;
        }
        goto block22;
    }
    if (!geFirst) {
        goto block22;
    }
    lo = arg0 + 12;
    while (lo != arg1 && !(*pivotPtr < *(f32*)lo)) {
        lo += 12;
    }
    if (lo == arg1) {
        return (f32*)lo;
    }
block22:
    swap12(lo, hiEnd);
    {
        char* lo2 = lo + 12;
        char* hi2 = hiEnd;
        for (;;) {
            while (!(*pivotPtr < *(f32*)lo2)) {
                lo2 += 12;
            }
            f32 f0v;
            do {
                hi2 -= 12;
                f0v = *(f32*)hi2;
            } while (*pivotPtr < f0v);
            if (lo2 < hi2) {
                swap12(lo2, hi2);
                lo2 += 12;
                continue;
            }
            return (f32*)lo2;
        }
    }
}

extern "C" void fn_1_263C48(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    if (arg0 == arg1) {
        return;
    }
    char* last = arg1 - 12;
    u32 ctr = (u32)((last + 11 - arg0) / 12);
    if (arg0 >= last) {
        return;
    }
    char* p = arg0;
    do {
        char* min = p;
        if (p != arg1) {
            char* q = p + 12;
            while (q != arg1) {
                if (*(f32*)q < *(f32*)min) {
                    min = q;
                }
                q += 12;
            }
        }
        if (min != p) {
            swap12(p, min);
        }
        p += 12;
        ctr -= 1;
    } while (ctr != 0);
}

extern "C" void* fn_1_263CE8(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    if (arg1 == arg2) {
        return arg1_;
    }
    char* vecEnd = *(char**)(arg0 + 8) + *(s32*)(arg0 + 4) * 12;
    u32 tail = (u32)(vecEnd - arg2) / 12;
    if (tail != 0) {
        char* dst = arg1;
        char* srcp = arg2;
        u32 total = (u32)((vecEnd + 11 - arg2) / 12);
        if (arg2 < vecEnd) {
            u32 groups = total / 8;
            u32 ctr = groups;
            if (groups != 0) {
                do {
                    for (s32 o = 0; o < 0x60; o += 4) {
                        *(f32*)(dst + o) = *(f32*)(srcp + o);
                    }
                    srcp += 0x60;
                    dst += 0x60;
                    ctr -= 1;
                } while (ctr != 0);
                total &= 7;
                if (total == 0) {
                    goto tailSkip;
                }
            }
            {
                u32 ctr2 = total;
                do {
                    *(f32*)(dst + 0) = *(f32*)(srcp + 0);
                    *(f32*)(dst + 4) = *(f32*)(srcp + 4);
                    *(s32*)(dst + 8) = *(s32*)(srcp + 8);
                    srcp += 12;
                    dst += 12;
                    ctr2 -= 1;
                } while (ctr2 != 0);
            }
        }
    }
tailSkip:
    {
        char* tailPtr = arg1 + tail * 12;
        u32 ctr3 = (u32)((vecEnd + 11 - tailPtr) / 12);
        if (tailPtr < vecEnd) {
            do {
                ctr3 -= 1;
            } while (ctr3 != 0);
        }
    }
    *(s32*)(arg0 + 4) = *(s32*)(arg0 + 4) - (s32)((arg2 - arg1) / 12);
    return arg1_;
}

extern "C" void fn_1_263EA8(void* arg0_, void* arg1_, u32 count_,
                            void* arg3_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg3 = (char*)arg3_;
    u32 count = count_;
    if (count != 0) {
        if (count > 0x15555555 ||
            *(u32*)(arg0 + 4) > 0x15555555 - count) {
            void* exc[2];
            exc[0] = lbl_1_data_35578;
            exc[0] = lbl_1_data_35568;
            fn_1_258AA8(&exc[1], fn_80006D70(strlen(lbl_1_rodata_1A568) + 1));
            strcpy((char*)exc[1], lbl_1_rodata_1A568);
            exc[0] = lbl_1_data_35558;
            fn_800081C4(lbl_1_rodata_1A584, exc, (void*)&fn_1_2588C4);
        }
        u32 oldCount = *(u32*)(arg0 + 4);
        u32 newSize = oldCount + count;
        if (newSize <= *(u32*)(arg0 + 0)) {
            char* valueObj = arg3;
            char* end = *(char**)(arg0 + 8) + oldCount * 12;
            u32 tail = (u32)(end - arg1) / 12;
            u32 remaining = count;
            char* srcAdj = valueObj;
            if (count > tail) {
                char* p = end;
                while (remaining > tail) {
                    if (p != 0) {
                        *(f32*)(p + 0) = *(f32*)(valueObj + 0);
                        *(f32*)(p + 4) = *(f32*)(valueObj + 4);
                        *(s32*)(p + 8) = *(s32*)(valueObj + 8);
                    }
                    p += 12;
                    remaining -= 1;
                    *(u32*)(arg0 + 4) = *(u32*)(arg0 + 4) + 1;
                }
                char* q = arg1;
                while (q < end) {
                    if (p != 0) {
                        *(f32*)(p + 0) = *(f32*)(q + 0);
                        *(f32*)(p + 4) = *(f32*)(q + 4);
                        *(s32*)(p + 8) = *(s32*)(q + 8);
                    }
                    q += 12;
                    p += 12;
                    *(u32*)(arg0 + 4) = *(u32*)(arg0 + 4) + 1;
                }
            } else {
                u32 bytes = remaining * 12;
                char* dstP = end;
                char* srcP = end - bytes;
                while (srcP < end) {
                    if (dstP != 0) {
                        *(f32*)(dstP + 0) = *(f32*)(srcP + 0);
                        *(f32*)(dstP + 4) = *(f32*)(srcP + 4);
                        *(s32*)(dstP + 8) = *(s32*)(srcP + 8);
                    }
                    srcP += 12;
                    dstP += 12;
                    *(u32*)(arg0 + 4) = *(u32*)(arg0 + 4) + 1;
                }
                u32 shiftBytes = (tail - remaining) * 12;
                char* bound = end - shiftBytes;
                if ((u32)valueObj <= (u32)bound && valueObj < end) {
                    srcAdj = valueObj + bytes;
                }
                char* mv = arg1 + shiftBytes;
                while (mv > arg1) {
                    end -= 12;
                    mv -= 12;
                    *(f32*)(end + 0) = *(f32*)(mv + 0);
                    *(f32*)(end + 4) = *(f32*)(mv + 4);
                    *(s32*)(end + 8) = *(s32*)(mv + 8);
                }
            }
            char* f = arg1;
            while (remaining != 0) {
                *(f32*)(f + 0) = *(f32*)(srcAdj + 0);
                *(f32*)(f + 4) = *(f32*)(srcAdj + 4);
                *(s32*)(f + 8) = *(s32*)(srcAdj + 8);
                f += 12;
                remaining -= 1;
            }
            return;
        }
        struct Vec12 {
            u32 capacity;
            u32 count;
            u32 data;
        };
        struct Vec12 tmp;
        tmp.capacity = 0;
        tmp.count = 0;
        tmp.data = 0;
        u32 newCap = *(u32*)(arg0 + 0);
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
        char* oldData = *(char**)(arg0 + 8);
        char* oldEnd = oldData + oldCount * 12;
        char* dst = newData;
        char* srcP = oldData;
        while (srcP < arg1) {
            if (dst != 0) {
                *(f32*)(dst + 0) = *(f32*)(srcP + 0);
                *(f32*)(dst + 4) = *(f32*)(srcP + 4);
                *(s32*)(dst + 8) = *(s32*)(srcP + 8);
            }
            srcP += 12;
            dst += 12;
            tmp.count = tmp.count + 1;
        }
        while (count != 0) {
            if (dst != 0) {
                *(f32*)(dst + 0) = *(f32*)(arg3 + 0);
                *(f32*)(dst + 4) = *(f32*)(arg3 + 4);
                *(s32*)(dst + 8) = *(s32*)(arg3 + 8);
            }
            dst += 12;
            count -= 1;
            tmp.count = tmp.count + 1;
        }
        char* tailSrc = arg1;
        while (tailSrc < oldEnd) {
            if (dst != 0) {
                *(f32*)(dst + 0) = *(f32*)(tailSrc + 0);
                *(f32*)(dst + 4) = *(f32*)(tailSrc + 4);
                *(s32*)(dst + 8) = *(s32*)(tailSrc + 8);
            }
            tailSrc += 12;
            dst += 12;
            tmp.count = tmp.count + 1;
        }
        if ((void*)&tmp != (void*)arg0) {
            u32 t = tmp.capacity;
            tmp.capacity = *(u32*)(arg0 + 0);
            *(u32*)(arg0 + 0) = t;
            t = tmp.data;
            tmp.data = *(u32*)(arg0 + 8);
            *(u32*)(arg0 + 8) = t;
            t = tmp.count;
            tmp.count = *(u32*)(arg0 + 4);
            *(u32*)(arg0 + 4) = t;
        }
        fn_1_263718(&tmp, -1);
    }
}
