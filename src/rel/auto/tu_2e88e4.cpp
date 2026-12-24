// main_rel unit .text 0x2E88E4-0x2EA6EC
//
// qhull qset.c (the rest of the set functions after tu_2e7aec.cpp) and the
// statistics printers of stat.c: qh_printstats, qh_printstatlevel,
// qh_printstatistics. lbl_1_bss_67F10 = qhmem (0x10 LASTsize, 0x18 freelists,
// 0x1C sizetable, 0x20 indextable, 0x34 ferr), lbl_1_bss_67F78 = qhstat,
// lbl_1_bss_673E0 = qh. realT is float.

typedef signed int s32;
typedef unsigned int u32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define QM(T, off) (*(T*)(lbl_1_bss_67F10 + (off)))
#define QS(T, off) (*(T*)(lbl_1_bss_67F78 + (off)))
#define QH(T, off) (*(T*)(lbl_1_bss_673E0 + (off)))
struct SetT {
    s32 maxsize;
    union Elem {
        void* p;
        s32 i;
    } e[1];
};
#define ELEM(set, n) (((SetT*)(set))->e[n].p)
#define SIZEP(set) (&((SetT*)(set))->e[((SetT*)(set))->maxsize].i)

extern "C" {
extern char lbl_1_bss_67F10[];
extern char lbl_1_bss_67F78[];
extern char lbl_1_bss_673E0[];
extern char lbl_1_data_38BA8[];
extern char lbl_1_rodata_24308[];
extern char lbl_1_rodata_2431C[];
extern char lbl_1_rodata_24320[];
extern char lbl_1_rodata_24344[];
extern char lbl_1_rodata_24348[];
extern char lbl_1_rodata_2434C[];
extern char lbl_1_rodata_24594[];
extern char lbl_1_rodata_245DC[];
extern char lbl_1_rodata_24634[];
extern char lbl_1_rodata_2468C[];
extern char lbl_1_rodata_246C0[];
extern char lbl_1_rodata_246C4[];
extern char lbl_1_rodata_246C8[];
extern char lbl_1_rodata_246D4[];
extern char lbl_1_rodata_246DC[];
extern char lbl_1_rodata_246E0[];
extern char lbl_1_rodata_246E8[];
extern char lbl_1_rodata_246F0[];
extern char lbl_1_rodata_24724[];
extern char lbl_1_rodata_248B0[];
extern char lbl_1_rodata_248E4[];
extern char lbl_1_rodata_2490C[];
extern char lbl_1_rodata_24930[];
extern char lbl_1_rodata_2495C[];
extern char lbl_1_rodata_24984[];
extern char lbl_1_rodata_24A34[];
extern char lbl_1_rodata_24A3C[];
extern float __float_max;
extern float __float_epsilon;
extern float __float_nan;

int memcmp(const void* a, const void* b, unsigned long n);
void* memcpy(void*, const void*, unsigned long);
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2D4A70(void* p, s32 n);
void* fn_1_2D4B38(s32 size);
void fn_1_2E8610(void** setp);
void fn_1_2ED2D0(s32 code, void* a, void* b);
}

static inline s32 setsize(void* set) {
    s32 size;
    if ((size = *SIZEP(set)) != 0) size--;
    else size = FLD(s32, set, 0);
    return size;
}

// qh_setprint: header, elements, footer.
static void set_dump(void* ferr, void* set, const char* tail) {
    if (set == 0) {
        fn_1_2BB1B4(ferr, lbl_1_rodata_24308, tail);
        return;
    }
    s32 size = setsize(set);
    fn_1_2BB1B4(ferr, lbl_1_rodata_24320, tail, set, FLD(s32, set, 0), size);
    if (size > FLD(s32, set, 0)) size = FLD(s32, set, 0) + 1;
    for (s32 i = 0; i < size; i++)
        fn_1_2BB1B4(ferr, lbl_1_rodata_24344, ELEM(set, i));
    fn_1_2BB1B4(ferr, lbl_1_rodata_24348);
}

// qh_setnew: an empty set of at least n elements, from the freelists when small.
static inline void* set_new(s32 n) {
    if (n == 0) n++;
    u32 bytes = n * 4 + 8;
    void* set;
    if (bytes <= QM(u32, 0x10)) {
        s32 idx = QM(s32*, 0x20)[bytes];
        set = QM(void**, 0x18)[idx];
        if (set != 0) {
            QM(s32, 0x3C) += 1;
            QM(void**, 0x18)[idx] = *(void**)set;
        } else {
            set = fn_1_2D4B38(bytes);
        }
        s32 got = QM(s32*, 0x1C)[QM(s32*, 0x20)[bytes]];
        if (got > (s32)bytes) n += (u32)(got - bytes) >> 2;
    } else {
        set = fn_1_2D4B38(bytes);
    }
    FLD(s32, set, 0) = n;
    FLD(s32, set, 4 + 4 * n) = 1;
    FLD(s32, set, 4) = 0;
    return set;
}

// qh_setfree
static inline void set_free(void** setp) {
    if (*setp != 0) {
        s32 bytes = FLD(s32, *setp, 0) * 4 + 8;
        if (bytes <= QM(s32, 0x10)) {
            void* p = *setp;
            if (p != 0) {
                QM(s32, 0x4C) += 1;
                s32 idx = QM(s32*, 0x20)[bytes];
                *(void**)p = QM(void**, 0x18)[idx];
                QM(void**, 0x18)[idx] = *setp;
            }
        } else {
            fn_1_2D4A70(*setp, bytes);
        }
        *setp = 0;
    }
}

// qh_setcopy
static inline void* set_copy(void* set, s32 extra) {
    if (extra < 0) extra = 0;
    s32 size = setsize(set);
    void* newset = set_new(size + extra);
    *SIZEP(newset) = size + 1;
    memcpy((char*)newset + 4, (char*)set + 4, (size + 1) * 4);
    return newset;
}

// Error tail shared by the bounds checks.
static inline void set_fail(void* set, const char* tail) {
    set_dump(QM(void*, 0x34), set, tail);
    fn_1_2ED2D0(5, 0, 0);
}

extern "C" {
void fn_1_2E9E10(void* fp, s32 id, s32 start);

// qh_setindex
s32 fn_1_2E88E4(void* set, void* atelem) {
    s32 size = setsize(set);
    if (size > FLD(s32, set, 0)) return -1;
    void** elemp = (void**)((char*)set + 4);
    for (s32 i = 0; i < size; i++) {
        if (*elemp++ == atelem) return i;
    }
    return -1;
}

// qh_setin
s32 fn_1_2E894C(void* set, void* setelem) {
    if (set != 0) {
        void** elemp = (void**)((char*)set + 4);
        void* elem;
        while ((elem = *elemp++) != 0) {
            if (elem == setelem) return 1;
        }
    }
    return 0;
}

// qh_setfreelong
void fn_1_2E8984(void** setp) {
    if (*setp != 0) {
        s32 bytes = FLD(s32, *setp, 0) * 4 + 8;
        if (bytes > QM(s32, 0x10)) {
            fn_1_2D4A70(*setp, bytes);
            *setp = 0;
        }
    }
}

void fn_1_2E89E4(void** setp) {
    set_free(setp);
}

// qh_setequal_skip
s32 fn_1_2E8A80(void* setA, s32 skipA, void* setB, s32 skipB) {
    void** elemA = (void**)((char*)setA + 4);
    void** elemB = (void**)((char*)setB + 4);
    void** skipAp = (void**)((char*)setA + 4) + skipA;
    void** skipBp = (void**)((char*)setB + 4) + skipB;
    while (1) {
        if (elemA == skipAp) elemA++;
        if (elemB == skipBp) elemB++;
        if (*elemA == 0) break;
        if (*elemA++ != *elemB++) return 0;
    }
    return *elemB == 0;
}

// qh_setequal_except
s32 fn_1_2E8AF0(void* setA, void* skipelemA, void* setB, void* skipelemB) {
    void** elemA = (void**)((char*)setA + 4);
    void** elemB = (void**)((char*)setB + 4);
    s32 skip = 0;
    while (1) {
        if (*elemA == skipelemA) {
            skip++;
            elemA++;
        }
        if (skipelemB != 0) {
            if (*elemB == skipelemB) {
                skip++;
                elemB++;
            }
        } else if (*elemA != *elemB) {
            skip++;
            if ((skipelemB = *elemB++) == 0) return 0;
        }
        if (*elemA == 0) break;
        if (*elemA++ != *elemB++) return 0;
    }
    if (skip != 2 || *elemB != 0) return 0;
    return 1;
}

// qh_setequal
s32 fn_1_2E8BA8(void* setA, void* setB) {
    s32 sizeA = setsize(setA);
    s32 sizeB = setsize(setB);
    if (sizeA != sizeB) return 0;
    if (sizeA == 0) return 1;
    return memcmp((char*)setA + 4, (char*)setB + 4, sizeA * 4) == 0;
}

// qh_setdelsorted
void* fn_1_2E8C44(void* set, void* oldelem) {
    if (set == 0) return 0;
    void** newp = (void**)((char*)set + 4);
    while (*newp != oldelem && *newp != 0) newp++;
    if (*newp != 0) {
        void** oldp = newp + 1;
        while ((*newp++ = *oldp++) != 0) {
        }
        s32* sizep = SIZEP(set);
        if (!(*sizep)--) *sizep = FLD(s32, set, 0);
        return oldelem;
    }
    return 0;
}

// qh_setdelnthsorted
void* fn_1_2E8CD0(void* set, s32 nth) {
    s32* sizep = SIZEP(set);
    if (nth < 0 || (*sizep && nth >= *sizep - 1) || nth >= FLD(s32, set, 0)) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_24594, nth);
        set_fail(set, lbl_1_rodata_2431C);
    }
    void** newp = (void**)((char*)set + 4) + nth;
    void* elem = *newp;
    void** oldp = newp + 1;
    while ((*newp++ = *oldp++) != 0) {
    }
    if (!(*sizep)--) *sizep = FLD(s32, set, 0);
    return elem;
}

// qh_setdelnth
void* fn_1_2E8E74(void* set, s32 nth) {
    s32* sizep = SIZEP(set);
    if (!(*sizep)--) *sizep = FLD(s32, set, 0);
    if (nth < 0 || nth >= *sizep) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_24594, nth);
        set_fail(set, lbl_1_rodata_2431C);
    }
    void** elemp = (void**)((char*)set + 4) + nth;
    void** lastp = (void**)((char*)set + 4) + (*sizep - 1);
    void* elem = *elemp;
    *elemp = *lastp;
    *lastp = 0;
    return elem;
}

// qh_setdellast
void* fn_1_2E9004(void* set) {
    if (set == 0 || ELEM(set, 0) == 0) return 0;
    s32* sizep = SIZEP(set);
    s32 size = *sizep;
    void* ret;
    if (size != 0) {
        ret = ELEM(set, size - 2);
        ELEM(set, size - 2) = 0;
        (*sizep)--;
    } else {
        s32 maxsize = FLD(s32, set, 0);
        ret = ELEM(set, maxsize - 1);
        ELEM(set, maxsize - 1) = 0;
        *sizep = maxsize;
    }
    return ret;
}

// qh_setdel
void* fn_1_2E9074(void* set, void* oldelem) {
    if (set == 0) return 0;
    void** elemp = (void**)((char*)set + 4);
    while (*elemp != oldelem && *elemp != 0) elemp++;
    if (*elemp != 0) {
        s32* sizep = SIZEP(set);
        if (!(*sizep)--) *sizep = FLD(s32, set, 0);
        void** lastp = (void**)((char*)set + 4) + (*sizep - 1);
        *elemp = *lastp;
        *lastp = 0;
        return oldelem;
    }
    return 0;
}

// qh_setcopy
void* fn_1_2E9104(void* set, s32 extra) {
    return set_copy(set, extra);
}

// qh_setcompact (qh_settruncate inlined)
void fn_1_2E924C(void* set) {
    if (set == 0) return;
    s32 size = setsize(set);
    void** destp = (void**)((char*)set + 4);
    void** elemp = destp;
    void** firstp = destp;
    void** endp = destp + size;
    while (1) {
        if ((*destp++ = *elemp++) == 0) {
            destp--;
            if (elemp > endp) break;
        }
    }
    size = destp - firstp;
    if (size < 0 || size > FLD(s32, set, 0)) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_2434C, size);
        set_fail(set, lbl_1_rodata_2431C);
    }
    *SIZEP(set) = size + 1;
    ELEM(set, size) = 0;
}

// qh_setcheck
void fn_1_2E9414(void* set, const char* tname, s32 id) {
    s32 waserr = 0;
    if (set == 0) return;
    s32 size = setsize(set);
    s32 maxsize = FLD(s32, set, 0);
    if (size > maxsize || maxsize == 0) {
        // retail passes tname, id and maxsize through in r6-r8
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_245DC, size, tname, id, maxsize);
        waserr = 1;
    } else if (ELEM(set, size) != 0) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_24634, tname, id, maxsize, size - 1);
        waserr = 1;
    }
    if (waserr) set_fail(set, lbl_1_rodata_2468C);
}

// qh_setappend2ndlast
void fn_1_2E95DC(void** setp, void* newelem) {
    if (*setp == 0 || *SIZEP(*setp) == 0) fn_1_2E8610(setp);
    s32* sizep = SIZEP(*setp);
    void** endp = &ELEM(*setp, (*sizep)++ - 1);
    void** lastp = endp - 1;
    *endp++ = *lastp;
    *endp = 0;
    *lastp = newelem;
}

// qh_setappend_set
void fn_1_2E9688(void** setp, void* setA) {
    if (setA == 0) return;
    s32 sizeA = setsize(setA);
    if (*setp == 0) *setp = set_new(sizeA);
    s32* sizep = SIZEP(*setp);
    s32 size = *sizep ? *sizep - 1 : FLD(s32, *setp, 0);
    if (size + sizeA > FLD(s32, *setp, 0)) {
        void* oldset = *setp;
        *setp = set_copy(oldset, sizeA);
        set_free(&oldset);
        sizep = SIZEP(*setp);
    }
    *sizep = size + sizeA + 1;
    if (sizeA > 0) memcpy((char*)*setp + 4 + 4 * size, (char*)setA + 4, (sizeA + 1) * 4);
}

// qh_setappend
void fn_1_2E99B4(void** setp, void* newelem) {
    if (newelem == 0) return;
    if (*setp == 0 || *SIZEP(*setp) == 0) fn_1_2E8610(setp);
    s32* sizep = SIZEP(*setp);
    void** endp = &ELEM(*setp, (*sizep)++ - 1);
    *endp++ = newelem;
    *endp = 0;
}

// qh_setaddnth
void fn_1_2E9A5C(void** setp, s32 nth, void* newelem) {
    if (*setp == 0 || *SIZEP(*setp) == 0) fn_1_2E8610(setp);
    s32* sizep = SIZEP(*setp);
    s32 oldsize = *sizep - 1;
    if (nth < 0 || nth > oldsize) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_24594, nth);
        set_fail(*setp, lbl_1_rodata_2431C);
    }
    (*sizep)++;
    void** oldp = (void**)((char*)*setp + 4) + oldsize;
    void** newp = oldp + 1;
    for (s32 i = oldsize - nth + 1; i--;) *newp-- = *oldp--;
    *newp = newelem;
}
}

#define ST_ZEND 0xDB
#define ST_REAL 5
#define ST_ID(i) QS(unsigned char, 0x36C + (i))
#define ST_DOC(id) QS(char*, 0x454 + 4 * (id))
#define ST_COUNT(id) QS(short, 0x7C0 + 2 * (id))
#define ST_TYPE(id) QS(signed char, 0x976 + (id))
#define ST_PRINTED(id) QS(signed char, 0xA51 + (id))
#define ST_INT(id) QS(s32, 4 * (id))
#define ST_REALV(id) QS(float, 4 * (id))
#define ST_NEXT QS(s32, 0xB50)

// qh_nostatistic
static inline bool nostatistic(s32 i) {
    return (ST_TYPE(i) > ST_REAL && ST_REALV(i) == QS(float, 0xB2C + 4 * ST_TYPE(i))) ||
           (ST_TYPE(i) < ST_REAL && ST_INT(i) == QS(s32, 0xB2C + 4 * ST_TYPE(i)));
}

// qh_printstats (qh_newstats inlined)
static inline void printstats(void* fp, s32 index, s32* nextindex) {
    bool isnew = false;
    s32 i = ST_TYPE(ST_ID(index)) == 0 ? index + 1 : index;
    for (; i < ST_NEXT && ST_TYPE(ST_ID(i)) != 0; i++) {
        if (!nostatistic(ST_ID(i)) && !ST_PRINTED(ST_ID(i))) isnew = true;
    }
    if (isnew) {
        fn_1_2BB1B4(fp, lbl_1_rodata_246C0);
        for (s32 j = index; j < i; j++) fn_1_2E9E10(fp, ST_ID(j), 0);
    }
    if (nextindex) *nextindex = i;
}

// MSL __fpclassifyf: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal
static inline int fpclassifyf(float x) {
    switch (*(s32*)&x & 0x7f800000) {
    case 0x7f800000:
        return (*(s32*)&x & 0x007fffff) ? 1 : 2;
    case 0:
        return (*(s32*)&x & 0x007fffff) ? 5 : 3;
    }
    return 4;
}

// MSL sqrtf
static inline float msl_sqrtf(float x) {
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return (float)(x * guess);
    } else if (x < 0.0) {
        return __float_nan;
    } else if (fpclassifyf(x) == 1) {
        return __float_nan;
    }
    return x;
}

// qh_stddev
static inline float stddev(s32 num, float tot, float tot2) {
    float ave = tot / num;
    return msl_sqrtf(tot2 / num - ave * ave);
}

extern "C" {
// qh_printstats
void fn_1_2E9C94(void* fp, s32 index, s32* nextindex) {
    printstats(fp, index, nextindex);
}

// qh_printstatlevel
void fn_1_2E9E10(void* fp, s32 id, s32 start) {
    if (id >= ST_ZEND || ST_PRINTED(id)) return;
    if (ST_TYPE(id) == 0) {
        fn_1_2BB1B4(fp, lbl_1_rodata_246C4, ST_DOC(id));
        return;
    }
    if (nostatistic(id) || !ST_DOC(id)) return;
    ST_PRINTED(id) = 1;
    s32 cnt = ST_COUNT(id);
    if (cnt != -1 && ST_INT((unsigned char)cnt) == 0)
        fn_1_2BB1B4(fp, lbl_1_rodata_246C8);
    else if (ST_TYPE(id) >= ST_REAL && cnt == -1)
        fn_1_2BB1B4(fp, lbl_1_rodata_246D4, ST_REALV(id));
    else if (ST_TYPE(id) >= ST_REAL && cnt != -1)
        fn_1_2BB1B4(fp, lbl_1_rodata_246D4, ST_REALV(id) / ST_INT((unsigned char)cnt));
    else if (ST_TYPE(id) < ST_REAL && cnt == -1)
        fn_1_2BB1B4(fp, lbl_1_rodata_246DC, ST_INT(id));
    else if (ST_TYPE(id) < ST_REAL && cnt != -1)
        fn_1_2BB1B4(fp, lbl_1_rodata_246E0, (float)ST_INT(id) / ST_INT((unsigned char)cnt));
    fn_1_2BB1B4(fp, lbl_1_rodata_246E8, ST_DOC(id));
}

// qh_printstatistics
void fn_1_2EA0D0(void* fp, const char* string) {
    if (QH(s32, 0x200) != QH(s32, 0xA50)) {
        QS(float, 0x298) = 0.0f;
        QS(float, 0x29C) = 0.0f;
    } else {
        QS(float, 0x29C) = stddev(QS(s32, 0x294), QS(float, 0x298), QS(float, 0x29C));
    }
    QS(float, 0x220) = stddev(QS(s32, 0x2A8), QS(float, 0x21C), QS(float, 0x220));
    fn_1_2BB1B4(fp, lbl_1_rodata_246F0, string, lbl_1_bss_673E0 + 0x314, lbl_1_bss_673E0 + 0x214,
                lbl_1_data_38BA8, lbl_1_bss_673E0 + 0x414);
    fn_1_2BB1B4(fp, lbl_1_rodata_24724, QH(float, 0x644), QH(float, 0x640), QH(float, 0x634),
                QH(float, 0xC), QH(float, 0x8C), QH(float, 0x70), QH(float, 0x67C));
    if (QH(u32, 0x1F4)) fn_1_2BB1B4(fp, lbl_1_rodata_248B0, QH(float, 0x670));
    if (QH(float, 0x28) < __float_max * 0.5f) fn_1_2BB1B4(fp, lbl_1_rodata_248E4, QH(float, 0x28));
    if (QH(u32, 0xAC)) fn_1_2BB1B4(fp, lbl_1_rodata_2490C, QH(float, 0x80));
    if (QH(float, 0x2C) < __float_max * 0.5f) fn_1_2BB1B4(fp, lbl_1_rodata_24930, QH(float, 0x2C));
    if (QH(u32, 0xA8)) fn_1_2BB1B4(fp, lbl_1_rodata_2495C, QH(float, 0x84));
    fn_1_2BB1B4(fp, lbl_1_rodata_24984, QH(float, 0x674), __float_epsilon, QH(float, 0x658));
    for (s32 k = 0; k < QH(s32, 0x1F8); k++)
        fn_1_2BB1B4(fp, lbl_1_rodata_24A34, QH(float*, 0x66C)[k]);
    fn_1_2BB1B4(fp, lbl_1_rodata_24A3C);
    for (s32 i = 0; i < ST_NEXT;) printstats(fp, i, &i);
}
}
