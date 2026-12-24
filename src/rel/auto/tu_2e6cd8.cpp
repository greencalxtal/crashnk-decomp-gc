// main_rel unit .text 0x2E6CD8-0x2E7AEC
//
// qhull: the set and temp-stack helpers of qh_mem / qh_set (qh_setunique,
// qh_setzero, qh_settemppush, qh_settemppop, qh_memfreeshort, qh_settempfree).
// Equivalent C: the retail bodies are followed field by field; the tracing
// blocks (qh.IStracing >= 5) and the errexit dumps are kept. Globals:
// lbl_1_bss_67F10 (qhmem: 0x10 max_size, 0x18 freelists, 0x20 indextable,
// 0x30 tempstack, 0x34 ferr, 0x38 IStracing, 0x4C cntquick).
//
// Set: s32 maxsize, then elements e[i] at +4+4i; e[maxsize] holds size+1
// (0 means full, size = maxsize). Object size for qmem = maxsize*4 + 8.

typedef signed int s32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define QM(T, off) (*(T*)(lbl_1_bss_67F10 + (off)))

static inline void** elems(void* set) { return (void**)((char*)set + 4); }

// Size of a set: e[maxsize]-1, or maxsize when the count field is 0 (full).
static inline s32 setsize(void* set) {
    s32 m = FLD(s32, set, 0);
    s32 c = FLD(s32, set, 4 + 4 * m);
    return c ? c - 1 : m;
}

extern "C" {
extern char lbl_1_bss_67F10[];

extern char lbl_1_rodata_2434C[];
extern char lbl_1_rodata_24308[];
extern char lbl_1_rodata_2431C[];
extern char lbl_1_rodata_24320[];
extern char lbl_1_rodata_24344[];
extern char lbl_1_rodata_24348[];
extern char lbl_1_rodata_24394[];
extern char lbl_1_rodata_243EC[];
extern char lbl_1_rodata_243F4[];
extern char lbl_1_rodata_2442C[];
extern char lbl_1_rodata_24474[];
extern char lbl_1_rodata_244A8[];

void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2ED2D0(s32 code, void* a, void* b);
void fn_1_2D4A70(void* p, s32 n);
void fn_1_2E99B4(void* set, void* elem, ...);
void fn_1_2E6EA4(void* s);
void* fn_1_2E7190(void);
}

// Dump of a set for the fatal qhull errors: header, elements, footer.
static void set_dump(void* ferr, void* set, const char* tail) {
    if (set == 0) {
        fn_1_2BB1B4(ferr, lbl_1_rodata_24308, tail);
        return;
    }
    s32 maxsize = FLD(s32, set, 0);
    s32 size = setsize(set);
    fn_1_2BB1B4(ferr, lbl_1_rodata_24320, tail, set, maxsize, size);
    if (size > maxsize) size = maxsize + 1;
    void** e = elems(set);
    for (s32 i = 0; i < size; i++) fn_1_2BB1B4(ferr, lbl_1_rodata_24344, e[i]);
    fn_1_2BB1B4(ferr, lbl_1_rodata_24348);
}

// Size of a set that must not overflow its maxsize (errexit otherwise); 0 for NULL.
static s32 checked_size(void* set, const char* tail) {
    if (set == 0) return 0;
    s32 sz = setsize(set);
    if (sz > FLD(s32, set, 0)) {
        void* ferr = QM(void*, 0x34);
        fn_1_2BB1B4(ferr, lbl_1_rodata_24394, sz);
        set_dump(ferr, set, tail);
        fn_1_2ED2D0(5, 0, 0);
    }
    return sz;
}

// qmem free of a set object: long objects go to fn_1_2D4A70, the rest onto a freelist.
static void qmem_free_set(void* obj) {
    s32 objsize = FLD(s32, obj, 0) * 4 + 8;
    if (objsize > QM(s32, 0x10)) {
        fn_1_2D4A70(obj, objsize);
        return;
    }
    QM(s32, 0x4C) += 1;
    s32 idx = *(s32*)((char*)QM(void*, 0x20) + objsize * 4);
    void** fl = (void**)QM(void*, 0x18);
    *(void**)obj = fl[idx];
    fl[idx] = obj;
}

// Adds elem to *setp unless already present; returns 1 when it was added.
extern "C" s32 fn_1_2E6CD8(void** setp, void* elem) {
    if (*setp != 0) {
        void** e = elems(*setp);
        for (; *e != 0; e++) {
            if (*e == elem) return 0;
        }
    }
    fn_1_2E99B4(setp, elem);
    return 1;
}

// Sets the size of set to n + 1 with e[n] = 0; errexit when n is out of range.
extern "C" void fn_1_2E6D44(void* set, s32 n) {
    s32 m = FLD(s32, set, 0);
    if (n < 0 || n > m) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_2434C, n);
        set_dump(QM(void*, 0x34), set, lbl_1_rodata_2431C);
        fn_1_2ED2D0(5, 0, 0);  // returns only under the harness; retail then stores below
    }
    FLD(void*, set, 4 + 4 * n) = 0;
    FLD(s32, set, 4 + 4 * m) = n + 1;
}

// Pushes s on the temp stack; with tracing on, prints both sets' sizes.
extern "C" void fn_1_2E6EA4(void* s) {
    fn_1_2E99B4((void*)(lbl_1_bss_67F10 + 0x30), s);
    if (QM(s32, 0x38) < 5) return;
    void* ferr = QM(void*, 0x34);
    s32 tsize = checked_size(QM(void*, 0x30), lbl_1_rodata_243EC);
    s32 ssize = checked_size(s, lbl_1_rodata_243EC);
    fn_1_2BB1B4(ferr, lbl_1_rodata_243F4, tsize, s, ssize);
}

// Pops the last set off the temp stack (errexit when it is empty).
extern "C" void* fn_1_2E7190(void) {
    void* t = QM(void*, 0x30);
    void* r = 0;
    if (t != 0 && FLD(void*, t, 4) != 0) {
        s32 m = FLD(s32, t, 0);
        s32 c = FLD(s32, t, 4 + 4 * m);
        if (c != 0) {
            r = FLD(void*, t, 4 * c - 4);
            FLD(void*, t, 4 * c - 4) = 0;
            FLD(s32, t, 4 + 4 * m) = c - 1;
        } else {
            r = FLD(void*, t, 4 * m);
            FLD(void*, t, 4 * m) = 0;
            FLD(s32, t, 4 + 4 * m) = m;
        }
    }
    if (r == 0) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_2442C);
        fn_1_2ED2D0(5, 0, 0);  // returns only under the harness; retail goes on
    }
    if (QM(s32, 0x38) >= 5) {
        void* ferr = QM(void*, 0x34);
        s32 tsize = checked_size(QM(void*, 0x30), lbl_1_rodata_243EC);
        s32 rsize = checked_size(r, lbl_1_rodata_243EC);
        fn_1_2BB1B4(ferr, lbl_1_rodata_24474, tsize + 1, r, rsize);
    }
    return r;
}

// Frees every set on the temp stack and the stack itself.
extern "C" void fn_1_2E7510(void) {
    void* t = QM(void*, 0x30);
    if (t != 0) {
        void** p = elems(t);
        void* obj;
        while ((obj = *p++) != 0) qmem_free_set(obj);
    }
    t = QM(void*, 0x30);
    if (t != 0) {
        qmem_free_set(t);
        QM(void*, 0x30) = 0;
    }
}

// Releases *setp, which must be the top of the temp stack (errexit otherwise).
extern "C" void fn_1_2E7638(void** setp) {
    if (*setp == 0) return;
    void* popped = fn_1_2E7190();
    if (popped != *setp) {
        fn_1_2E6EA4(popped);
        void* ferr = QM(void*, 0x34);
        void* cur = *setp;
        s32 rs = checked_size(cur, lbl_1_rodata_243EC);
        s32 tsz = checked_size(QM(void*, 0x30), lbl_1_rodata_243EC);
        s32 ps = checked_size(popped, lbl_1_rodata_243EC);
        fn_1_2BB1B4(ferr, lbl_1_rodata_244A8, cur, rs, tsz + 1, popped, ps);
        fn_1_2ED2D0(5, 0, 0);  // returns only under the harness; retail goes on
    }
    qmem_free_set(*setp);
    *setp = 0;
}
