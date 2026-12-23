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
void fn_1_1E732C(void*);
void fn_1_1E8954(void* obj, unsigned int arg);
void fn_1_1E9438(void* obj);
void* fn_8005A8B4(void* self);
void* fn_800CC6E4(void*);
void* fn_80097A64(void*);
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
extern "C" void fn_1_1E8188(void* self);
