// main_rel unit .text 0x2E7AEC-0x2E88E4
//
// qhull qset.c: qh_settemp, qh_setsize, qh_setreplace, qh_setprint,
// qh_setnew_delnthsorted, qh_setnew, qh_setlast, qh_setlarger. Equivalent C,
// same layouts and globals as tu_2e6cd8.cpp (lbl_1_bss_67F10 = qhmem:
// 0x10 LASTsize, 0x18 freelists, 0x1C sizetable, 0x20 indextable,
// 0x30 tempstack, 0x34 ferr, 0x38 IStracing).

typedef signed int s32;
typedef unsigned int u32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define QM(T, off) (*(T*)(lbl_1_bss_67F10 + (off)))

extern "C" {
extern char lbl_1_bss_67F10[];
extern char lbl_1_rodata_24308[];
extern char lbl_1_rodata_2431C[];
extern char lbl_1_rodata_24320[];
extern char lbl_1_rodata_24344[];
extern char lbl_1_rodata_24348[];
extern char lbl_1_rodata_24394[];
extern char lbl_1_rodata_243EC[];
extern char lbl_1_rodata_24520[];
extern char lbl_1_rodata_24554[];
extern char lbl_1_rodata_24594[];

void* memcpy(void*, const void*, unsigned long);
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2D4A70(void* p, s32 n);
void* fn_1_2D4B38(s32 size);
void fn_1_2E99B4(void* set, void* elem, ...);
void fn_1_2ED2D0(s32 code, void* a, void* b);
}

static inline s32 setsize(void* set) {
    s32 m = FLD(s32, set, 0);
    s32 c = FLD(s32, set, 4 + 4 * m);
    return c ? c - 1 : m;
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
        fn_1_2BB1B4(ferr, lbl_1_rodata_24344, FLD(void*, set, 4 + 4 * i));
    fn_1_2BB1B4(ferr, lbl_1_rodata_24348);
}

// qh_setsize: errexit when the set overflows its maxsize; 0 for NULL.
static s32 checked_size(void* set) {
    if (set == 0) return 0;
    s32 sz = setsize(set);
    if (sz > FLD(s32, set, 0)) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_24394, sz);
        set_dump(QM(void*, 0x34), set, lbl_1_rodata_243EC);
        fn_1_2ED2D0(5, 0, 0);
    }
    return sz;
}

// qh_setnew: an empty set of at least n elements, from the freelists when small.
static void* set_new(s32 n) {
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

extern "C" {
void* fn_1_2E7AEC(s32 n) {
    void* set = set_new(n);
    fn_1_2E99B4(lbl_1_bss_67F10 + 0x30, set);
    if (QM(s32, 0x38) >= 5) {
        s32 depth = checked_size(QM(void*, 0x30));
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_24520, set, FLD(s32, set, 0), depth);
    }
    return set;
}

s32 fn_1_2E7D68(void* set) {
    return checked_size(set);
}

void fn_1_2E7ECC(void* set, void* oldelem, void* newelem) {
    void** e = (void**)((char*)set + 4);
    while (*e != oldelem && *e != 0) e++;
    if (*e != 0) {
        *e = newelem;
        return;
    }
    fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_24554, oldelem);
    set_dump(QM(void*, 0x34), set, lbl_1_rodata_2431C);
    fn_1_2ED2D0(5, 0, 0);
}

void fn_1_2E8024(void* fp, const char* string, void* set) {
    set_dump(fp, set, string);
}

// Copy of set without element nth, with prepend free slots in front.
void* fn_1_2E8110(void* set, s32 size, s32 nth, s32 prepend) {
    s32 tail = size - nth - 1;
    if (tail < 0) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_24594, nth);
        set_dump(QM(void*, 0x34), set, lbl_1_rodata_2431C);
        fn_1_2ED2D0(5, 0, 0);
    }
    s32 newsize = size + prepend - 1;
    void* newset = set_new(newsize);
    FLD(s32, newset, 4 + 4 * FLD(s32, newset, 0)) = newsize + 1;
    char* newp = (char*)newset + 4 + prepend * 4;
    char* oldp = (char*)set + 4;
    memcpy(newp, oldp, nth * 4);
    newp += nth * 4;
    oldp += nth * 4 + 4;
    memcpy(newp, oldp, tail * 4);
    newp += tail * 4;
    *(void**)newp = 0;
    return newset;
}

void* fn_1_2E84CC(s32 n) {
    return set_new(n);
}

void* fn_1_2E85C8(void* set) {
    if (set != 0) {
        s32 m = FLD(s32, set, 0);
        s32 c = FLD(s32, set, 4 + 4 * m);
        if (c == 0) return FLD(void*, set, 4 * m);
        if (c > 1) return FLD(void*, set, 4 * c - 4);
    }
    return 0;
}

// qh_setlarger: replaces *setp (also on the temp stack) by a copy twice as big.
void fn_1_2E8610(void** setp) {
    void* oldset = *setp;
    void* newset;
    if (oldset != 0) {
        s32 size = setsize(oldset);
        QM(s32, 0x60) += 1;
        QM(s32, 0x64) += size + 1;
        newset = set_new(size * 2);
        memcpy((char*)newset + 4, (char*)oldset + 4, (size + 1) * 4);
        FLD(s32, newset, 4 + 4 * FLD(s32, newset, 0)) = size + 1;
        void* stack = QM(void*, 0x30);
        if (stack != 0) {
            for (void** p = (void**)((char*)stack + 4); *p != 0; p++) {
                if (*p == oldset) *p = newset;
            }
        }
        void* old = *setp;
        if (old != 0) {
            s32 bytes = FLD(s32, old, 0) * 4 + 8;
            if (bytes <= QM(s32, 0x10)) {
                QM(s32, 0x4C) += 1;
                s32 idx = QM(s32*, 0x20)[bytes];
                *(void**)old = QM(void**, 0x18)[idx];
                QM(void**, 0x18)[idx] = *setp;
            } else {
                fn_1_2D4A70(old, bytes);
            }
            *setp = 0;
        }
    } else {
        newset = set_new(3);
    }
    *setp = newset;
}
}
