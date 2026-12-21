// REL unit .text 0x1E7D9C..0x1E8588 (the whole former auto/tu_1e7d9c carve,
// five functions, 0x7EC bytes). Work on a sub-object `self` with a child
// table at +0x10 and a vtable-driven sub-object pool. Names are local
// placeholders: only offsets, vtable slots and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

// Virtual slot of obj at byte offset `off` in its vtable (4-byte entries).
static inline void* vt_slot(void* obj, unsigned int off) {
    return ((void**)FLD(void*, obj, 0))[off >> 2];
}

extern "C" {
extern unsigned int lbl_1_data_2A3B0[];
extern unsigned int lbl_1_bss_56BA0;
extern float lbl_1_rodata_17398;
extern float lbl_1_rodata_1739C;
extern float lbl_1_rodata_173A0;
extern float lbl_1_rodata_173A4;

int fn_1_1E7A18(void* self);
void* fn_1_1E79E8(void* self, int index);
void fn_1_1E77C4(void* self, void* obj);
void fn_1_1E732C(void);
void fn_1_1E8954(void* obj, unsigned int arg);
void fn_1_1E9438(void* obj);
void fn_8005A8B4(void* self);
void* fn_800CC6E4(void);
void* fn_80097A64(void);
void fn_80097578(void* a, void* b, unsigned int c);
void fn_800A66FC(void* m);
void fn_800590E4(void* p);
void fn_800F7BCC(void* manager, void* entry, int index);
void fn_800282F4(void* array, unsigned int count, unsigned int size);
void fn_800286D8(void* self, int index, int count, void* value);
void fn_8012B7F0(void* a, unsigned int b, unsigned int c);
void fn_8012B8F8(void* a);
}

// Float picked from self's table at +0xC + 4*fn_1_1E7A18(self), or the
// rodata default when the flag byte at +0x68 is clear. Returns the index too.
static float pick_float(void* self, int idx) {
    if (FLD(unsigned char, self, 0x68) != 0) {
        return FLD(float, self, (idx << 2) + 0xC);
    }
    return lbl_1_rodata_17398;
}

extern "C" void fn_1_1E7D9C(void* self, void* b) {
    int idx = fn_1_1E7A18(self);
    float f = pick_float(self, idx);
    if (!(f >= lbl_1_rodata_1739C)) {
        lbl_1_bss_56BA0 = 1;
        unsigned int* d = lbl_1_data_2A3B0;
        d[0] = 1;
        d[1] = 1;
        d[2] = 3;
        void* sub = FLD(void*, self, 0x6C);
        ((void (*)(void*, void*))vt_slot(sub, 0x54))(sub, b);
    }
    FLD(unsigned int, self, 0x64) += 1;
}

extern "C" void fn_1_1E7E50(void* self, void* b) {
    unsigned int flags = 2;
    int r1 = ((int (*)(void*))vt_slot(b, 0xBC))(b);
    int r2 = ((int (*)(void*, int))vt_slot(b, 0xD8))(b, r1);
    if (r2 > 0) {
        flags |= 4;
    }
    ((void (*)(void*, unsigned int))vt_slot(b, 0x2B0))(b, flags);
    FLD(unsigned char, self, 0x0A) = 0;
    FLD(unsigned int, self, 0x60) += 1;
}

extern "C" void fn_1_1E7EEC(void* self, void* b) {
    if (FLD(unsigned char, self, 0x08) == 0) {
        return;
    }
    int idx = fn_1_1E7A18(self);
    float f = pick_float(self, idx);
    if (!(f >= lbl_1_rodata_1739C)) {
        lbl_1_data_2A3B0[0] = 1;
        lbl_1_bss_56BA0 = 0;
        lbl_1_data_2A3B0[1] = 2;
        lbl_1_data_2A3B0[2] = 3;
        void* sub = FLD(void*, self, 0x6C);
        ((void (*)(void*, void*))vt_slot(sub, 0x54))(sub, b);
    }
}

// Record lookup shared by both halves of fn_1_1E7FA8: the record's halfword
// at +8 indexes the word table at obj->0x44, and its halfword at +0xA is
// added, giving the slot in the table at obj->0x34->0x10->0x10.
static int rec_slot(void* rec, void* r29) {
    short h8 = FLD(short, rec, 0x8);
    unsigned int base0 = FLD(unsigned int, FLD(void*, r29, 0x44), h8 << 2);
    short ha = FLD(short, rec, 0xA);
    return ha + (int)base0;
}

static void* table_entry(void* r29, int k) {
    void* t = FLD(void*, FLD(void*, r29, 0x10), 0x10);
    return ((void**)t)[k];
}

extern "C" void fn_1_1E7FA8(void* self, void* obj) {
    if (FLD(unsigned char, self, 0x08) == 0) {
        return;
    }
    int idx = fn_1_1E7A18(self);
    unsigned int r30 = FLD(unsigned int, obj, 0x3C);
    ((void (*)(void*))vt_slot(obj, 0x70))(obj);
    fn_8012B7F0(FLD(void*, obj, 0x44), 0, 0);
    void* r29 = FLD(void*, obj, 0x34);
    void* rec = fn_1_1E79E8(self, idx);
    if (rec != 0) {
        int k = rec_slot(rec, r29);
        void* ent = table_entry(r29, k);
        int cnt = FLD(int, ent, 0x8);
        if (cnt < FLD(int, ent, 0xC)) {
            FLD(int, ent, 0x8) = cnt + 1;
        } else {
            fn_800282F4(ent, (unsigned int)(cnt + 1), 4);
        }
        ((void**)FLD(void*, ent, 0x10))[cnt] = rec;
        fn_800F7BCC(r29, ent, k);
    }
    fn_1_1E77C4(self, obj);
    if (rec != 0) {
        int k = rec_slot(rec, r29);
        void* ent = table_entry(r29, k);
        int cnt = FLD(int, ent, 0x8);
        void* item = ((void**)FLD(void*, ent, 0x10))[cnt - 1];
        void* cb = FLD(void*, ent, 0x1C);
        if (cb != 0) {
            ((void (*)(void*, void*))cb)(item, FLD(void*, r29, 0x30));
        }
        FLD(int, ent, 0x8) = FLD(int, ent, 0x8) - 1;
        fn_800F7BCC(r29, ent, k);
    }
    fn_8012B8F8(FLD(void*, obj, 0x44));
    void* ret = ((void* (*)(void*))vt_slot(obj, 0x6C))(obj);
    void* slot = FLD(void*, self, 0xA0);
    fn_800286D8(FLD(void*, ret, 0xC), 0, 1, &slot);
    void* res = ((void* (*)(void*, unsigned int))vt_slot(ret, 0x54))(ret, r30);
    fn_1_1E9438(res);
}

// Builds the sub-object graph of self: four pool entries get the float
// defaults, the flag bytes at +0x6C/+0x70 are set, and the sub-objects
// at +0x7C..+0x9C receive their vtable calls.
extern "C" void fn_1_1E8188(void* self) {
    fn_1_1E732C();
    fn_8005A8B4(self);
    void* p = fn_800CC6E4();
    ((void (*)(void*, unsigned int))vt_slot(p, 0x64))(p, 0x140);
    ((void (*)(void*, unsigned int))vt_slot(p, 0x68))(p, 0xF0);
    fn_8005A8B4(self);
    void* q = fn_80097A64();
    FLD(int, q, 0x2C) = 3;
    ((void (*)(void*, unsigned int))vt_slot(q, 0x78))(q, 1);
    ((void (*)(void*, unsigned int))vt_slot(q, 0x74))(q, 1);
    ((void (*)(void*, unsigned int))vt_slot(q, 0x7C))(q, 0);
    ((void (*)(void*, unsigned int))vt_slot(q, 0x80))(q, 0);
    fn_80097578(q, p, 0);

    void* A = FLD(void*, self, 0xA0);
    FLD(unsigned int, A, 0x1C) = 0;
    FLD(unsigned int, A, 0x20) = 0;
    FLD(unsigned int, A, 0x24) = 0;
    FLD(unsigned int, A, 0x28) = 0;
    if (q != 0) {
        FLD(unsigned int, q, 0x4) += 1;
    }
    void* old = FLD(void*, A, 0x18);
    if (old != 0) {
        FLD(unsigned int, old, 0x4) -= 1;
        if ((FLD(unsigned int, old, 0x4) & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    FLD(void*, A, 0x18) = q;
    FLD(unsigned int, A, 0x0C) = 1;
    FLD(unsigned int, A, 0x2C) = 0x280;
    FLD(unsigned int, A, 0x30) = 0x1E0;

    void* o7c = FLD(void*, self, 0x7C);
    ((void (*)(void*, void*))vt_slot(o7c, 0x78))(o7c, q);
    ((void (*)(void*, unsigned int))vt_slot(o7c, 0x58))(o7c, 0);
    fn_800A66FC((char*)FLD(void*, self, 0x74) + 0xC);
    fn_800A66FC((char*)FLD(void*, self, 0x78) + 0xC);

    void* o84 = FLD(void*, self, 0x84);
    ((void (*)(void*, unsigned int))vt_slot(o84, 0x74))(o84, 0);
    void* o80 = FLD(void*, self, 0x80);
    ((void (*)(void*, unsigned int))vt_slot(o80, 0x74))(o80, 1);
    ((void (*)(void*, unsigned int))vt_slot(o80, 0x58))(o80, 0);
    void* o90 = FLD(void*, self, 0x90);
    ((void (*)(void*, unsigned int))vt_slot(o90, 0x74))(o90, 1);
    ((void (*)(void*, unsigned int))vt_slot(o90, 0x78))(o90, 0);
    void* o8c = FLD(void*, self, 0x8C);
    ((void (*)(void*, unsigned int))vt_slot(o8c, 0x74))(o8c, 1);
    void* o94 = FLD(void*, self, 0x94);
    ((void (*)(void*, unsigned int))vt_slot(o94, 0x78))(o94, 0);
    void* o88 = FLD(void*, self, 0x88);
    ((void (*)(void*, unsigned int))vt_slot(o88, 0x74))(o88, 0);

    float vec[4];
    vec[0] = lbl_1_rodata_17398;
    vec[1] = lbl_1_rodata_17398;
    vec[2] = lbl_1_rodata_17398;
    vec[3] = lbl_1_rodata_17398;
    void* o98 = FLD(void*, self, 0x98);
    ((void (*)(void*, float*))vt_slot(o98, 0x74))(o98, vec);
    void* o9c = FLD(void*, self, 0x9C);
    ((void (*)(void*, unsigned int, unsigned int, unsigned int, unsigned int))
        vt_slot(o9c, 0x74))(o9c, 1, 1, 1, 1);

    float f29 = lbl_1_rodata_173A0;
    float f30 = lbl_1_rodata_17398;
    float f31 = lbl_1_rodata_173A4;
    for (int i = 0; i < 4; i++) {
        unsigned int off = 0xA4 + 4 * i;
        fn_1_1E8954(FLD(void*, self, off), 0);
        FLD(float, FLD(void*, self, off), 0x4C) = f29;
        FLD(float, FLD(void*, self, off), 0x50) = f30;
        FLD(float, FLD(void*, self, off), 0x3C) = f31;
        FLD(float, FLD(void*, self, off), 0x40) = f30;
        FLD(float, FLD(void*, self, off), 0x44) = f30;
        FLD(float, FLD(void*, self, off), 0x48) = f31;
    }

    lbl_1_data_2A3B0[0] = 1;
    lbl_1_bss_56BA0 = 0;
    lbl_1_data_2A3B0[1] = 2;
    lbl_1_data_2A3B0[2] = 3;
    FLD(unsigned char, FLD(void*, self, 0x6C), 0x1C) = 0;
    FLD(unsigned char, FLD(void*, self, 0x70), 0x1C) = 1;
    if (q != 0) {
        FLD(unsigned int, q, 0x4) -= 1;
        if ((FLD(unsigned int, q, 0x4) & 0x7FFFFF) == 0) {
            fn_800590E4(q);
        }
    }
    if (p != 0) {
        FLD(unsigned int, p, 0x4) -= 1;
        if ((FLD(unsigned int, p, 0x4) & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}
