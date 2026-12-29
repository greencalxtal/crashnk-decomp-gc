// REL unit .text 0x1A823C..0x1AB294 (GUI screen teardown/build):
//   fn_1_1A823C(entry, unused): when entry+4 is 3 or 4, destroys the
//     list at entry+8 (vt chain 24838/24828/2481C, kind release,
//     fn_1_1B8E20 both, clears +8). Always returns 0.
//   fn_1_1A8340(screen, node): validates node+4 ref via
//     fn_8005A5AC(ref, *4AA3C), copies f34 values from
//     fn_1_1C022C entries, finds screen index in node+0x78, releases
//     node+4, screen swap (fn_8014B264/fn_1_1BFC38/fn_1_1ADF28/
//     fn_1_1BFBC8), drains screen+0x54 list, fn_1_1C4D7C(glob f24),
//     fn_1_1A85DC(*502AC), screen byte +0x10 = 0.
//   fn_1_1A85DC(root): 45 field groups (stride 0x14 from +0x08):
//     each raises the max field to the count and calls the group's
//     fn_1_1CDxxx/fn_1_1CExxx per element; then 45 trim loops
//     shrinking each count while trailing elements have
//     (refs & 0x7FFFFF) == 1.
//   fn_1_1A9D40(screen, node): builds the runtime screen under
//     lbl_1_bss_502AC meta fields (fn_1_1ADxxx getters, fn_1_1A5C84
//     register chains, per-entry sub-objects via fn_1_1ACxxx/
//     fn_1_1ABxxx builders, fn_1_1E3A9C/fn_1_1C0594/fn_80144ABC
//     texture setup, fn_1_1C11E0/fn_1_1C1FC0 attachments), then
//     stamps indices via fn_8013672C.
//   fn_1_1AB21C(dst, src): addref *src, release *dst, *dst = *src.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// scheduling/register allocation differs (W8 rel-gui).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct ListObj {
    void* f0;
    void* f4;
    void* f8;
    s32 fC;
    s32 f10;
};

struct Cont54 {
    u8 pad00[8];
    s32 count;   // 0x08
    u8 pad0C[4];
    void** array; // 0x10
};

extern "C" {
extern void* lbl_1_bss_4AA3C;
extern void* lbl_1_bss_4C070;
extern void* lbl_1_bss_502AC;
extern char lbl_1_data_2481C[];
extern char lbl_1_data_24828[];
extern char lbl_1_data_24838[];
extern f32 lbl_1_rodata_170F0;
extern f32 lbl_1_rodata_170F4;
extern f32 lbl_1_rodata_170F8;
extern f32 lbl_1_rodata_17100;
extern f32 lbl_1_rodata_170A4;
void fn_800590E4(void* p);
void* memcpy(void* dst, const void* src, int n);
u8 fn_8005A5AC(void* a, void* b);
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
void* fn_1_1C022C(void* holder, s32 idx);
void fn_8014B264(void* a, s32 b);
void fn_1_1BFC38(void* a, void** b);
void fn_1_1ADF28(void* a);
void fn_1_1BFBC8(void* a, void** b);
void fn_1_1C4D7C(void* a);
void fn_1_1A85DC(void* arg0);
void fn_1_1CD34C(void* a);
void fn_1_1CD3D4(void* a);
void fn_1_1CD3F4(void* a);
void fn_1_1CD418(void* a);
void fn_1_1CD450(void* a);
void fn_1_1CD5AC(void* a);
void fn_1_1CD6F8(void* a);
void fn_1_1CD71C(void* a);
void fn_1_1CD754(void* a);
void fn_1_1CD790(void* a);
void fn_1_1CD95C(void* a);
void fn_1_1CD960(void* a);
void fn_1_1CD96C(void* a);
void fn_1_1CD990(void* a);
void fn_1_1CDA54(void* a);
void fn_1_1CDA84(void* a);
void fn_1_1CDA90(void* a);
void fn_1_1CDAB4(void* a);
void fn_1_1CDAB8(void* a);
void fn_1_1CDAEC(void* a);
void fn_1_1CDB20(void* a);
void fn_1_1CDB54(void* a);
void fn_1_1CDB88(void* a);
void fn_1_1CDBE0(void* a);
void fn_1_1CDC18(void* a);
void fn_1_1CDCC8(void* a);
void fn_1_1CDCE8(void* a);
void fn_1_1CDD9C(void* a);
void fn_1_1CDDA0(void* a);
void fn_1_1CDDC0(void* a);
void fn_1_1CDE1C(void* a);
void fn_1_1CDEC8(void* a);
void fn_1_1CDFC4(void* a);
void fn_1_1CDFC8(void* a);
void fn_1_1CDFCC(void* a);
void fn_1_1CDFD0(void* a);
void fn_1_1CDFD4(void* a);
void fn_1_1CDFD8(void* a);
void fn_1_1CDFDC(void* a);
void fn_1_1CE094(void* a);
void fn_1_1CE098(void* a);
void fn_1_1CE09C(void* a);
void fn_1_1CE0B0(void* a);
void fn_1_1CE108(void* a);
void fn_1_1CE1B4(void* a);
void fn_1_1AD77C(void* a, void** b);
void fn_1_1AD5D0(void* a, s32* b);
void fn_1_1AD498(void* a, s32* b);
void fn_1_1AD2EC(void* a, s32* b);
void fn_1_1AD2C8(void** a, void** b);
void fn_1_1AD2A4(void** a, s32* b);
void fn_1_1AD280(void** a, s32* b);
void fn_1_1AD25C(void** a, s32* b);
void fn_1_1A5C84(void** a, void** b, void** c, void** d);
void fn_1_19A218(void** a, s32 b);
void fn_1_E4318(void** a, s32 b);
void fn_1_E438C(void** a, s32 b);
void fn_1_3B9B0(void** a, s32 b);
void fn_1_1AD0B0(void* a, s32* b);
void fn_1_1AD038(void** a, s32* b);
void fn_1_1AD1E8(s32* a, s32 b);
void fn_1_1ACF00(void* a, void** b);
char* fn_1_1A1D54(char* dst, char* src, u32 max);
void fn_1_1ACD54(void* a, void** b);
void fn_1_1ACBA8(void* a, void** b);
void fn_1_1AC9FC(void* a, s32* b);
void fn_1_1AC9D8(void** a, void** b, void* c);
void fn_1_1AC9B4(void** a, void** b);
void fn_1_1AC990(void** a, void** b);
void fn_1_1AC96C(void** a, s32* b);
void fn_1_1BB508(void* a, u8 b);
void fn_80142F88(void* a, s32 b);
void fn_1_1AC834(void* a, void** b);
void fn_1_1AC688(void* a, s32* b);
void fn_1_1C11E0(void* a, void* b, s32 c);
void fn_1_1A0D5C(void* a, s32* b);
void fn_1_1AC550(void* a, s32* b);
void fn_1_1E3A9C(void* a, u8 b, u8 c, u8 d, s32* e);
void fn_1_1C0594(void* a, void* b, void* c, void* d, void* e);
void fn_1_10ACE8(void** a, s32 b);
void fn_1_1AC418(void* a, s32* b);
void fn_1_1AC2E0(void* a, s32* b);
void fn_1_1AC2BC(void** a, void** b);
void fn_1_1AC298(void** a, s32* b);
void fn_1_1AC274(void** a, s32* b);
void fn_1_1AC250(void** a, s32* b);
void fn_1_1AC1BC(void* a, s32 b, void* c);
void fn_1_1AC7C0(void** a, s32 b);
void fn_1_19AC40(void** a, s32 b);
void fn_1_19A1A4(void** a, s32 b);
void fn_800281F0(void* a, s32 b, s32 c);
void fn_1_1AC010(void* a, void** b);
void fn_1_1ABE64(void* a, s32* b);
void fn_1_1ABCB8(void* a, s32* b);
void fn_1_1ABB0C(void* a, s32* b);
void* fn_1_1353FC(void* out, u8 a, u8 b, void* c, u8 d, f32 e, f32 f, f32 g, f32 h);
void fn_1_1ABAE8(void* a, void* b);
void fn_80144ABC(void* a, s32 b, s32 c, s32 d, void* e);
void fn_1_1ABC44(void** a, s32 b);
void fn_1_1C1FC0(void* a, void* b);
void fn_1_1ABAC4(void** a, void** b);
void fn_1_1ABAA0(void** a, s32* b);
void fn_1_1ABA7C(void** a, s32* b);
void fn_80150FCC(void* a, void* b);
void fn_8005B9F8(void* a, void* b);
void fn_1_1ABDF0(void** a, s32 b);
void fn_1_1ABF9C(void** a, s32 b);
void fn_1_1AC148(void** a, s32 b);
void fn_1_1C28D4(void** a, s32 b);
s32 fn_1_1ABA68(void* o, s32 i);
void fn_1_1ABA44(void** a, void** b);
void fn_1_1ACB34(void** a, s32 b);
void fn_1_1ACCE0(void** a, s32 b);
void fn_1_1ACE8C(void** a, s32 b);
void* fn_1_1B0520(void* reader);
void fn_1_1A13F0(void* holder, void* reader);
void fn_1_1AE204(s32* arg0, s32 n);
void fn_1_1AE358(s32* arg0, s32 n);
void fn_1_1AE8B0(s32* arg0, s32 n);
void fn_1_1AE7B0(s32* arg0, s32 n);
void fn_1_1AE69C(s32* arg0, s32 n);
void fn_1_1AE53C(s32* arg0, s32 n);
void fn_1_1AE3F0(s32* arg0, s32 n);
void* fn_1_1B8D58(s32 size);
void fn_1_1BA378(void* obj, void* reader);
void fn_1_1B0C40(void* obj, void* reader);
void fn_1_1B1594(void* obj, void* reader);
void fn_1_1B1714(void* obj, void* reader);
void fn_1_1C76D4(void* obj, void* reader);
void fn_1_1C7978(void* obj, void* reader);
void fn_1_1C7ACC(void* obj);
void fn_1_1BAB9C(void* obj, void* reader);
void* fn_1_1A5F60();
void fn_1_1AB294(void** a, void** b);
void fn_1_1AB3F0(void** a, s32 b);
void fn_1_1AB464(void** a, void** b);
void fn_1_1AB488(void* a, void** b);
void fn_1_1AB5C0(void** a, s32 b);
void fn_1_1AB634(void** a, void** b);
void fn_1_1AB658(void* a, void** b);
void fn_1_1AB790(void** a, s32 b);
void fn_1_1AB804(void** a, void** b);
void fn_1_1AB828(void* a, void** b);
void fn_1_1AB960(void** a, s32 b);
void fn_1_1AB9D4(void* a, void* b);
void fn_1_1AB2B8(void* a, void** b);
void fn_801486B4(void* a, s32 b);
void fn_80143354(void* a, void* b);
void fn_1_1AD424(void** a, s32 b);
void fn_1_100670(void** a, s32 b);
void fn_1_1AD708(void** a, s32 b);
void fn_1_1A1BF0(void** a, s32 b);
void* fn_8013672C(void* a, s32 b);
}

static inline void refAdd(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs + 1;
    }
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline s32 W32(void* p, s32 off) { return *(s32*)((char*)p + off); }
static inline void* WPtr(void* p, s32 off) { return *(void**)((char*)p + off); }
static inline void setW(void* p, s32 off, s32 v) { *(s32*)((char*)p + off) = v; }
static inline f32 WF(void* p, s32 off) { return *(f32*)((char*)p + off); }

static inline void releaseByKind(void* o) {
    if (WPtr(o, 4) != 0) {
        switch (W32(o, 0xC)) {
        case 0:
            fn_1_1B8DCC(WPtr(o, 4));
            break;
        case 1:
            fn_1_1B8E20(WPtr(o, 4));
            break;
        case 2:
            fn_1_1B8EB8(WPtr(o, 4));
            break;
        }
        *(void**)((char*)o + 4) = 0;
    }
    *(void**)o = 0;
}

extern "C" s32 fn_1_1A823C(void* arg0, s32 unused) {
    (void)unused;
    s32 kind = W32(arg0, 4);
    if ((kind == 3) || (kind == 4)) {
        void* holder = WPtr(arg0, 8);
        if (holder != 0) {
            void* inner = *(void**)holder;
            if (inner != 0) {
                *(void**)((char*)inner + 8) = lbl_1_data_24838;
                *(void**)((char*)inner + 8) = lbl_1_data_24828;
                *(void**)((char*)inner + 8) = lbl_1_data_2481C;
                releaseByKind(inner);
                fn_1_1B8E20(inner);
            }
            fn_1_1B8E20(holder);
            *(void**)((char*)arg0 + 8) = 0;
        }
    }
    return 0;
}

extern "C" void fn_1_1A8340(void* arg0, void* arg1) {
    void* var = WPtr(arg1, 4);
    if ((var == 0) || (fn_8005A5AC(var, lbl_1_bss_4AA3C) == 0)) {
        var = 0;
    }
    for (s32 i = 0; i < W32(arg1, 0x40); i++) {
        void* o = fn_1_1C022C(var, i);
        *(s32*)((char*)*(void**)((char*)arg1 + 0x44 + i * 4) + 0xCC) = W32(WPtr(o, 0x10), 0x34);
    }
    setW(arg1, 0x78, -1);
    for (s32 i = 0; i < W32(arg1, 0x40); i++) {
        if (fn_1_1C022C(var, i) == WPtr(var, 0x3C)) {
            setW(arg1, 0x78, i);
            break;
        }
    }
    refRelease((RefObj*)WPtr(arg1, 4));
    *(void**)((char*)arg1 + 4) = 0;
    fn_8014B264(WPtr(WPtr(arg0, 4), 0xC), 0);
    {
        RefObj* spC = (RefObj*)WPtr(arg0, 0);
        refAdd(spC);
        fn_1_1BFC38(WPtr(arg0, 4), (void**)&spC);
        refRelease(spC);
    }
    fn_1_1ADF28(WPtr(arg0, 0));
    {
        RefObj* sp8 = (RefObj*)WPtr(arg0, 0);
        refAdd(sp8);
        fn_1_1BFBC8(WPtr(arg0, 4), (void**)&sp8);
        refRelease(sp8);
    }
    {
        Cont54* cont = (Cont54*)WPtr(arg0, 0x54);
        for (s32 i = 0; i < cont->count; i++) {
            refRelease((RefObj*)cont->array[i]);
        }
        for (s32 i = 0; i < cont->count; i++) {
            cont->array[i] = 0;
        }
        cont->count = 0;
    }
    {
        void* v = 0;
        void* g = lbl_1_bss_4C070;
        if (g != 0) {
            void* t = WPtr(g, 4);
            if (t != 0) {
                v = WPtr(t, 0x24);
            }
        }
        fn_1_1C4D7C(v);
    }
    fn_1_1A85DC(lbl_1_bss_502AC);
    *(u8*)((char*)arg0 + 0x10) = 0;
}

#define WALK85(cntOff, fn) \
    do { \
        if (*(s32*)((char*)arg0 + (cntOff) + 4) < *(s32*)((char*)arg0 + (cntOff))) { \
            *(s32*)((char*)arg0 + (cntOff) + 4) = *(s32*)((char*)arg0 + (cntOff)); \
        } \
        for (s32 i_ = 0; i_ < *(s32*)((char*)arg0 + (cntOff)); i_++) { \
            fn((*(void***)((char*)arg0 + (cntOff) + 8))[i_]); \
        } \
    } while (0)

#define TRIM85(arrOff) \
    do { \
        s32 idx_ = *(s32*)((char*)arg0 + (arrOff) - 12) - 1; \
        if (idx_ >= 0) { \
            for (;;) { \
                if (((u32)W32((*(void***)((char*)arg0 + (arrOff)))[idx_], 4) & 0x7FFFFF) != 1) { \
                    break; \
                } \
                idx_--; \
                if (idx_ < 0) { \
                    break; \
                } \
            } \
        } \
        *(s32*)((char*)arg0 + (arrOff) - 8) = idx_ + 1; \
    } while (0)

extern "C" void fn_1_1A85DC(void* arg0) {
    WALK85(0x08, fn_1_1CD34C);
    WALK85(0x1C, fn_1_1CD3D4);
    WALK85(0x30, fn_1_1CD3F4);
    WALK85(0x44, fn_1_1CD418);
    WALK85(0x58, fn_1_1CD450);
    WALK85(0x6C, fn_1_1CD5AC);
    WALK85(0x80, fn_1_1CD6F8);
    WALK85(0x94, fn_1_1CD71C);
    WALK85(0xA8, fn_1_1CD754);
    WALK85(0xBC, fn_1_1CD790);
    WALK85(0xD0, fn_1_1CD95C);
    WALK85(0xE4, fn_1_1CD960);
    WALK85(0xF8, fn_1_1CD96C);
    WALK85(0x10C, fn_1_1CD990);
    WALK85(0x120, fn_1_1CDA54);
    WALK85(0x134, fn_1_1CDA84);
    WALK85(0x148, fn_1_1CDA90);
    WALK85(0x15C, fn_1_1CDAB4);
    WALK85(0x170, fn_1_1CDAB8);
    WALK85(0x184, fn_1_1CDAEC);
    WALK85(0x198, fn_1_1CDB20);
    WALK85(0x1AC, fn_1_1CDB54);
    WALK85(0x1C0, fn_1_1CDB88);
    WALK85(0x1D4, fn_1_1CDBE0);
    WALK85(0x1E8, fn_1_1CDC18);
    WALK85(0x1FC, fn_1_1CDCC8);
    WALK85(0x210, fn_1_1CDCE8);
    WALK85(0x224, fn_1_1CDD9C);
    WALK85(0x238, fn_1_1CDDA0);
    WALK85(0x24C, fn_1_1CDDC0);
    WALK85(0x260, fn_1_1CDE1C);
    WALK85(0x274, fn_1_1CDEC8);
    WALK85(0x288, fn_1_1CDFC4);
    WALK85(0x29C, fn_1_1CDFC8);
    WALK85(0x2B0, fn_1_1CDFCC);
    WALK85(0x2C4, fn_1_1CDFD0);
    WALK85(0x2D8, fn_1_1CDFD4);
    WALK85(0x2EC, fn_1_1CDFD8);
    WALK85(0x300, fn_1_1CDFDC);
    WALK85(0x314, fn_1_1CE094);
    WALK85(0x328, fn_1_1CE098);
    WALK85(0x33C, fn_1_1CE09C);
    WALK85(0x350, fn_1_1CE0B0);
    WALK85(0x364, fn_1_1CE108);
    WALK85(0x378, fn_1_1CE1B4);
    TRIM85(0x10);
    TRIM85(0x24);
    TRIM85(0x38);
    TRIM85(0x4C);
    TRIM85(0x60);
    TRIM85(0x74);
    TRIM85(0x88);
    TRIM85(0x9C);
    TRIM85(0xB0);
    TRIM85(0xC4);
    TRIM85(0xD8);
    TRIM85(0xEC);
    TRIM85(0x100);
    TRIM85(0x114);
    TRIM85(0x128);
    TRIM85(0x13C);
    TRIM85(0x150);
    TRIM85(0x164);
    TRIM85(0x178);
    TRIM85(0x18C);
    TRIM85(0x1A0);
    TRIM85(0x1B4);
    TRIM85(0x1C8);
    TRIM85(0x1DC);
    TRIM85(0x1F0);
    TRIM85(0x204);
    TRIM85(0x218);
    TRIM85(0x22C);
    TRIM85(0x240);
    TRIM85(0x254);
    TRIM85(0x268);
    TRIM85(0x27C);
    TRIM85(0x290);
    TRIM85(0x2A4);
    TRIM85(0x2B8);
    TRIM85(0x2CC);
    TRIM85(0x2E0);
    TRIM85(0x2F4);
    TRIM85(0x308);
    TRIM85(0x31C);
    TRIM85(0x330);
    TRIM85(0x344);
    TRIM85(0x358);
    TRIM85(0x36C);
    TRIM85(0x380);
}

static inline void* metaAt(s32 off) {
    void* b = lbl_1_bss_502AC;
    return (b != 0) ? (char*)b + off : 0;
}

extern "C" void **fn_1_1AB21C(void **arg0, void **arg1) {
    RefObj* t = (RefObj*)*arg1;
    refAdd(t);
    refRelease((RefObj*)*arg0);
    *arg0 = t;
    return arg0;
}

#ifdef PORT
extern "C" void fn_1_1A9D40(void* arg0, void* arg1) {
    void* sp124 = 0;
    fn_1_1AD77C(metaAt(4), (void**)&sp124);
    s32 sp120 = 0;
    fn_1_1AD5D0(metaAt(0x18), &sp120);
    s32 sp11C = 0;
    fn_1_1AD498(metaAt(0x2C), &sp11C);
    s32 sp118 = 0;
    fn_1_1AD2EC(metaAt(0x40), &sp118);
    void* sp88 = 0;
    void* sp84 = 0;
    void* sp80 = 0;
    void* sp7C = 0;
    fn_1_1AD2C8((void**)&sp88, (void**)&sp124);
    fn_1_1AD2A4((void**)&sp84, (s32*)&sp120);
    fn_1_1AD280((void**)&sp80, (s32*)&sp11C);
    fn_1_1AD25C((void**)&sp7C, (s32*)&sp118);
    fn_1_1A5C84((void**)&sp88, (void**)&sp84, (void**)&sp80, (void**)&sp7C);
    fn_1_19A218((void**)&sp7C, -1);
    fn_1_E4318((void**)&sp80, -1);
    fn_1_E438C((void**)&sp84, -1);
    fn_1_3B9B0((void**)&sp88, -1);

    setW(sp124, 0x2C, W32(arg1, 0x68));
    setW(sp124, 0x30, W32(arg1, 0x6C));
    setW(sp124, 0x34, W32(arg1, 0x70));
    setW(sp124, 0x38, W32(arg1, 0x74));
    *(void**)((char*)sp124 + 0x24) = (char*)arg1 + 0x28;
    *(void**)((char*)sp124 + 0x28) = (char*)arg1 + 0x34;

    for (s32 i = 0; i < W32(arg1, 0x40); i++) {
        void* sub = *(void**)((char*)WPtr(arg1, 0x44) + i * 4);
        void* sp114 = 0;
        if ((W32(arg1, 0x68) == 3) || (W32(arg1, 0x68) == 1)) {
            s32 sp110 = 0;
            fn_1_1AD0B0(metaAt(0x374), &sp110);
            fn_1_1AD038((void**)&sp114, &sp110);
            fn_1_1AD1E8(&sp110, -1);
        } else {
            fn_1_1ACF00(metaAt(0x54), (void**)&sp114);
        }
        *(void**)((char*)sp114 + 0x5C) = (char*)sub + 0x44;
        *(void**)((char*)sp114 + 0x58) = WPtr(sub, 0xB8);
        u8 var26 = (W32(sub, 0x28) == 0) ? 1 : 0;
        fn_1_1A1D54((char*)sp114 + 0x38, (char*)sub, 0x20);
        *(u8*)((char*)sp114 + 0x64) = (W32(sub, 0x20) != 0);
        *(u8*)((char*)sp114 + 0x8C) = (W32(sub, 0x24) != 0);
        *(u8*)((char*)sp114 + 0x66) = (W32(sub, 0x2C) != 0);
        void* sp10C = 0;
        fn_1_1ACD54(metaAt(0x68), (void**)&sp10C);
        void* t30f = WPtr(sub, 0x30);
        *(void**)((char*)sp10C + 0x38) = t30f;
        *(void**)((char*)sp10C + 0x48) = t30f;
        *(u8*)((char*)sp114 + 0x65) = (W32(sub, 0x34) != 0);
        setW(sp114, 0x60, W32(sub, 0x38));
        setW(sp10C, 0x40, W32(sub, 0x3C));
        setW(sp10C, 0x44, W32(sub, 0x40));
        void* sp108 = 0;
        fn_1_1ACBA8(metaAt(0x7C), (void**)&sp108);
        s32 sp104 = 0;
        fn_1_1AC9FC(metaAt(0x90), &sp104);
        s32 v7 = (var26 != 0) ? 1 : 3;
        s32 v6 = (var26 != 0) ? 0 : 2;
        setW(sp108, 0x10, v7);
        setW(sp108, 0xC, v6);
        void* sp78 = 0;
        void* sp74 = 0;
        void* sp70 = 0;
        void* sp6C = 0;
        fn_1_1AC9D8((void**)&sp78, (void**)&sp114, sp108);
        fn_1_1AC9B4((void**)&sp74, (void**)&sp10C);
        fn_1_1AC990((void**)&sp70, (void**)&sp108);
        fn_1_1AC96C((void**)&sp6C, (s32*)&sp104);
        fn_1_1A5C84((void**)&sp78, (void**)&sp74, (void**)&sp70, (void**)&sp6C);
        fn_1_19A218((void**)&sp6C, -1);
        fn_1_E4318((void**)&sp70, -1);
        fn_1_E438C((void**)&sp74, -1);
        fn_1_3B9B0((void**)&sp78, -1);
        fn_1_1BB508(sp114, 1);
        fn_1_1BB508(sp114, 0);
        fn_80142F88((void*)(s32)sp104, var26 == 0);

        setW(sp114, 0x90, W32(sub, 0xBC));
        for (s32 k = 0; WPtr(sub, 0xC0) != 0 && k < W32(sub, 0xBC); k++) {
            void* elem = *(void**)((char*)WPtr(sub, 0xC0) + k * 4);
            void* sp100 = 0;
            fn_1_1AC834(metaAt(0xA4), (void**)&sp100);
            setW(sp100, 0x28, W32(elem, 0));
            setW(sp100, 0x2C, W32(elem, 4));
            setW(sp100, 0x30, W32(elem, 8));
            s32 spFC = 0;
            fn_1_1AC688(metaAt(0xB8), &spFC);
            if (W32(sp100, 0x2C) != 0) {
                fn_1_1C11E0((void*)(s32)spFC, (void*)(s32)W32(sp100, 0x2C), 0);
            }
            if (W32(sp100, 0x28) != 0) {
                s32 sp128 = 0;
                s32 sp12C = 0;
                fn_1_1A0D5C((char*)(s32)W32(sp100, 0x28) + 0x48, &sp128);
                fn_1_1A0D5C((char*)(s32)W32(sp100, 0x28) + 0x50, &sp12C);
                s32 spF8 = 0;
                fn_1_1AC550(metaAt(0xCC), &spF8);
                fn_1_1E3A9C((void*)(s32)spF8, 0, 0, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spF8, 0, 1, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spF8, 1, 0, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spF8, 1, 1, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spF8, 0, 0, 1, &sp128);
                fn_1_1C0594((void*)(s32)spFC, (void*)(s32)W32(sp100, 0x28), (void*)(s32)spF8,
                            (char*)(s32)W32(sp100, 0x28) + 0x1C, 0);
                fn_1_10ACE8((void**)&spF8, -1);
            }
            s32 spF4 = 0;
            fn_1_1AC418(metaAt(0xE0), &spF4);
            s32 spF0 = 0;
            fn_1_1AC2E0(metaAt(0xF4), &spF0);
            void* sp68 = 0;
            void* sp64 = 0;
            void* sp60 = 0;
            void* sp5C = 0;
            fn_1_1AC2BC((void**)&sp68, (void**)&sp100);
            fn_1_1AC298((void**)&sp64, (s32*)&spF4);
            fn_1_1AC274((void**)&sp60, (s32*)&spF0);
            fn_1_1AC250((void**)&sp5C, &spFC);
            fn_1_1A5C84((void**)&sp68, (void**)&sp64, (void**)&sp60, (void**)&sp5C);
            fn_1_19A218((void**)&sp5C, -1);
            fn_1_E4318((void**)&sp60, -1);
            fn_1_E438C((void**)&sp64, -1);
            fn_1_3B9B0((void**)&sp68, -1);
            fn_1_1AC1BC(sp114, k, sp100);
            fn_1_E4318((void**)&spF0, -1);
            fn_1_E438C((void**)&spF4, -1);
            fn_1_1AC7C0((void**)&spFC, -1);
            fn_1_19AC40((void**)&sp100, -1);
        }

        if (WPtr(sp10C, 0x3C) != 0 && W32(sub, 0xC4) >= W32(WPtr(sp10C, 0x3C), 8)) {
            fn_800281F0(WPtr(sp10C, 0x3C), W32(sub, 0xC4), 4);
        }
        for (s32 k = 0; WPtr(sub, 0xC8) != 0 && k < W32(sub, 0xC4); k++) {
            void* e2 = *(void**)((char*)WPtr(sub, 0xC8) + k * 4);
            void* spEC = 0;
            fn_1_1AC010(metaAt(0x108), (void**)&spEC);
            setW(spEC, 0x34, W32(e2, 0x6C));
            *(f32*)((char*)spEC + 0x38) = WF(e2, 0x70);
            *(void**)((char*)spEC + 0x3C) = e2;
            *(void**)((char*)spEC + 0x40) = (char*)e2 + 0xC;
            *(void**)((char*)spEC + 0x44) = (char*)e2 + 0x18;
            *(void**)((char*)spEC + 0x48) = (char*)e2 + 0x24;
            *(void**)((char*)spEC + 0x4C) = (char*)e2 + 0x30;
            *(void**)((char*)spEC + 0x50) = (char*)e2 + 0x3C;
            *(void**)((char*)spEC + 0x54) = (char*)e2 + 0x48;
            *(void**)((char*)spEC + 0x58) = (char*)e2 + 0x54;
            *(void**)((char*)spEC + 0x5C) = (char*)e2 + 0x60;
            setW(spEC, 0x68, W32(e2, 0x7C));
            setW(spEC, 0x60, W32(e2, 0x74));
            setW(spEC, 0x64, W32(e2, 0x78));
            *(void**)((char*)spEC + 0x28) = WPtr(e2, 0x80);
            *(void**)((char*)spEC + 0x2C) = WPtr(e2, 0x84);
            *(void**)((char*)spEC + 0x30) = WPtr(e2, 0x88);
            setW(spEC, 0x24, W32(e2, 0x8C));
            s32 spE8 = 0;
            fn_1_1ABE64(metaAt(0x130), &spE8);
            s32 spE4 = 0;
            fn_1_1ABCB8(metaAt(0x144), &spE4);
            s32 spE0 = 0;
            fn_1_1AC688(metaAt(0xB8), &spE0);
            if (WPtr(spEC, 0x2C) != 0) {
                s32 spDC = 0;
                fn_1_1ABB0C(metaAt(0x158), &spDC);
                s32 col = 0;
                fn_1_1A0D5C((char*)WPtr(spEC, 0x2C) + 0x1C, &col);
                u8 cb = (u8)col;
                u8 cg = (u8)(col >> 8);
                u8 cr = (u8)(col >> 16);
                u8 ca = (u8)(col >> 24);
                f32 buf160[4];
                f32 buf150[4];
                f32 buf140[4];
                f32 buf130[4];
                void* c1 = fn_1_1353FC(buf140, cr, cg, &lbl_1_rodata_170A4, cb,
                                       (f32)cb * lbl_1_rodata_170A4, (f32)cg * lbl_1_rodata_170A4,
                                       (f32)cr * lbl_1_rodata_170A4, (f32)ca * lbl_1_rodata_170A4);
                fn_1_1ABAE8(buf160, c1);
                s32 col2 = 0;
                fn_1_1A0D5C((char*)WPtr(spEC, 0x2C) + 0x4C, &col2);
                u8 cb2 = (u8)col2;
                u8 cg2 = (u8)(col2 >> 8);
                u8 cr2 = (u8)(col2 >> 16);
                u8 ca2 = (u8)(col2 >> 24);
                void* c2 = fn_1_1353FC(buf130, cr2, cg2, &lbl_1_rodata_170A4, cb2,
                                       (f32)cb2 * lbl_1_rodata_170A4, (f32)cg2 * lbl_1_rodata_170A4,
                                       (f32)cr2 * lbl_1_rodata_170A4, (f32)ca2 * lbl_1_rodata_170A4);
                fn_1_1ABAE8(buf150, c2);
                fn_80144ABC((void*)(s32)spDC, 0, 0, 0, buf160);
                fn_80144ABC((void*)(s32)spDC, 0, 1, 0, buf150);
                fn_80144ABC((void*)(s32)spDC, 1, 0, 0, buf160);
                fn_80144ABC((void*)(s32)spDC, 1, 1, 0, buf150);
                fn_80144ABC((void*)(s32)spDC, 0, 0, 1, buf160);
                fn_1_1C11E0((void*)(s32)spE0, WPtr(spEC, 0x2C), spDC);
                fn_1_1ABC44((void**)&spDC, -1);
            }
            if (WPtr(spEC, 0x30) != 0) {
                fn_1_1C1FC0((void*)(s32)spE0, WPtr(spEC, 0x30));
            }
            if (WPtr(spEC, 0x28) != 0) {
                s32 spD4 = 0;
                fn_1_1AC550(metaAt(0xCC), &spD4);
                s32 sp128 = 0;
                s32 sp12C = 0;
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x48, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x50, &sp12C);
                fn_1_1E3A9C((void*)(s32)spD4, 0, 0, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spD4, 0, 1, 0, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x5C, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x64, &sp12C);
                fn_1_1E3A9C((void*)(s32)spD4, 1, 0, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spD4, 1, 1, 0, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x6C, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x74, &sp12C);
                fn_1_1E3A9C((void*)(s32)spD4, 0, 0, 1, &sp128);
                fn_1_1C0594((void*)(s32)spE0, WPtr(spEC, 0x28), (void*)(s32)spD4,
                            (char*)WPtr(spEC, 0x28) + 0x1C, spEC);
                fn_1_10ACE8((void**)&spD4, -1);
            }
            void* sp58 = 0;
            void* sp54 = 0;
            void* sp50 = 0;
            void* sp4C = 0;
            fn_1_1ABAC4((void**)&sp58, (void**)&spEC);
            fn_1_1ABAA0((void**)&sp54, (s32*)&spE8);
            fn_1_1ABA7C((void**)&sp50, (s32*)&spE4);
            fn_1_1AC250((void**)&sp4C, (s32*)&spE0);
            fn_1_1A5C84((void**)&sp58, (void**)&sp54, (void**)&sp50, (void**)&sp4C);
            fn_1_19A218((void**)&sp4C, -1);
            fn_1_E4318((void**)&sp50, -1);
            fn_1_E438C((void**)&sp54, -1);
            fn_1_3B9B0((void**)&sp58, -1);
            fn_80150FCC(sp10C, spEC);
            fn_8005B9F8(WPtr(sp10C, 0x3C), spEC);
            if (W32(spEC, 0x24) == 1) {
                *(u8*)((char*)spEC + 0x6E) = *(u8*)((char*)e2 + 0x90);
                *(u8*)((char*)spEC + 0x6C) = *(u8*)((char*)e2 + 0x91);
            }
            fn_1_1AC7C0((void**)&spE0, -1);
            fn_1_1ABDF0((void**)&spE4, -1);
            fn_1_1ABF9C((void**)&spE8, -1);
            fn_1_1AC148((void**)&spEC, -1);
        }

        if (*(u8*)((char*)sp114 + 0x65) != 0) {
            for (s32 k = 0; k < W32(sp10C, 0x38) - 1; k++) {
                void* sp48 = 0;
                fn_1_1C28D4((void**)&sp48, fn_1_1ABA68(sp10C, k));
                void* spD0 = 0;
                fn_1_1ABA44((void**)&spD0, (void**)&sp48);
                fn_1_1AC148((void**)&sp48, -1);
                fn_80150FCC(sp10C, spD0);
                fn_1_1AC148((void**)&spD0, -1);
            }
        }
        setW(sp10C, 0x34, W32(sub, 0xCC));
        fn_80143354(sp124, sp114);
        fn_1_1ACB34((void**)&sp104, -1);
        fn_1_1ACCE0((void**)&sp108, -1);
        fn_1_1ACE8C((void**)&sp10C, -1);
        fn_1_19A1A4((void**)&sp114, -1);
    }

    fn_1_1AB9D4(sp124, fn_1_1C022C(sp124, W32(arg1, 0x78)));
    for (s32 i = 0; i < W32(arg1, 0x48); i++) {
        void* spCC = 0;
        fn_1_1AB828(metaAt(0x16C), (void**)&spCC);
        setW(spCC, 0x24, W32(WPtr(arg1, 0x4C), i * 4));
        s32 spC8 = 0;
        fn_1_1AC418(metaAt(0xE0), &spC8);
        s32 spC4 = 0;
        fn_1_1AC2E0(metaAt(0xF4), &spC4);
        s32 spC0 = 0;
        fn_1_1AC550(metaAt(0xCC), &spC0);
        s32 sp128 = 0;
        s32 sp12C = 0;
        fn_1_1A0D5C((char*)(s32)W32(spCC, 0x24) + 0x48, &sp128);
        fn_1_1A0D5C((char*)(s32)W32(spCC, 0x24) + 0x50, &sp12C);
        fn_1_1E3A9C((void*)(s32)spC0, 0, 0, 1, &sp128);
        s32 spBC = 0;
        fn_1_1AC688(metaAt(0xB8), &spBC);
        fn_1_1C0594((void*)(s32)spBC, (void*)(s32)W32(spCC, 0x24), (void*)(s32)spC0,
                    (char*)(s32)W32(spCC, 0x24) + 0x1C, 0);
        void* sp44 = 0;
        void* sp40 = 0;
        void* sp3C = 0;
        void* sp38 = 0;
        fn_1_1AB804((void**)&sp44, (void**)&spCC);
        fn_1_1AC298((void**)&sp40, (s32*)&spC8);
        fn_1_1AC274((void**)&sp3C, (s32*)&spC4);
        fn_1_1AC250((void**)&sp38, (s32*)&spBC);
        fn_1_1A5C84((void**)&sp44, (void**)&sp40, (void**)&sp3C, (void**)&sp38);
        fn_1_19A218((void**)&sp38, -1);
        fn_1_E4318((void**)&sp3C, -1);
        fn_1_E438C((void**)&sp40, -1);
        fn_1_3B9B0((void**)&sp44, -1);
        fn_801486B4(spCC, 0);
        fn_80143354(sp124, spCC);
        fn_1_1AC7C0((void**)&spBC, -1);
        fn_1_10ACE8((void**)&spC0, -1);
        fn_1_E4318((void**)&spC4, -1);
        fn_1_E438C((void**)&spC8, -1);
        fn_1_1AB960((void**)&spCC, -1);
    }
    for (s32 i = 0; i < W32(arg1, 0x50); i++) {
        void* spB8 = 0;
        fn_1_1AB658(metaAt(0x180), (void**)&spB8);
        setW(spB8, 0x24, W32(WPtr(arg1, 0x54), i * 4));
        s32 spB4 = 0;
        fn_1_1AC418(metaAt(0xE0), &spB4);
        s32 spB0 = 0;
        fn_1_1AC2E0(metaAt(0xF4), &spB0);
        s32 spAC = 0;
        fn_1_1AC688(metaAt(0xB8), &spAC);
        fn_1_1C11E0((void*)(s32)spAC, (void*)(s32)W32(spB8, 0x24), 0);
        void* sp34 = 0;
        void* sp30 = 0;
        void* sp2C = 0;
        void* sp28 = 0;
        fn_1_1AB634((void**)&sp34, (void**)&spB8);
        fn_1_1AC298((void**)&sp30, (s32*)&spB4);
        fn_1_1AC274((void**)&sp2C, (s32*)&spB0);
        fn_1_1AC250((void**)&sp28, (s32*)&spAC);
        fn_1_1A5C84((void**)&sp34, (void**)&sp30, (void**)&sp2C, (void**)&sp28);
        fn_1_19A218((void**)&sp28, -1);
        fn_1_E4318((void**)&sp2C, -1);
        fn_1_E438C((void**)&sp30, -1);
        fn_1_3B9B0((void**)&sp34, -1);
        fn_801486B4(spB8, 0);
        fn_80143354(sp124, spB8);
        fn_1_1AC7C0((void**)&spAC, -1);
        fn_1_E4318((void**)&spB0, -1);
        fn_1_E438C((void**)&spB4, -1);
        fn_1_1AB790((void**)&spB8, -1);
    }
    for (s32 i = 0; i < W32(arg1, 0x58); i++) {
        void* spA8 = 0;
        fn_1_1AB488(metaAt(0x194), (void**)&spA8);
        setW(spA8, 0x24, W32(WPtr(arg1, 0x5C), i * 4));
        s32 spA4 = 0;
        fn_1_1AC418(metaAt(0xE0), &spA4);
        s32 spA0 = 0;
        fn_1_1AC2E0(metaAt(0xF4), &spA0);
        s32 sp9C = 0;
        fn_1_1AC688(metaAt(0xB8), &sp9C);
        fn_1_1C11E0((void*)(s32)sp9C, (void*)(s32)W32(spA8, 0x24), 0);
        void* sp24 = 0;
        void* sp20 = 0;
        void* sp1C = 0;
        void* sp18 = 0;
        fn_1_1AB464((void**)&sp24, (void**)&spA8);
        fn_1_1AC298((void**)&sp20, (s32*)&spA4);
        fn_1_1AC274((void**)&sp1C, (s32*)&spA0);
        fn_1_1AC250((void**)&sp18, (s32*)&sp9C);
        fn_1_1A5C84((void**)&sp24, (void**)&sp20, (void**)&sp1C, (void**)&sp18);
        fn_1_19A218((void**)&sp18, -1);
        fn_1_E4318((void**)&sp1C, -1);
        fn_1_E438C((void**)&sp20, -1);
        fn_1_3B9B0((void**)&sp24, -1);
        fn_801486B4(spA8, 0);
        fn_80143354(sp124, spA8);
        fn_1_1AC7C0((void**)&sp9C, -1);
        fn_1_E4318((void**)&spA0, -1);
        fn_1_E438C((void**)&spA4, -1);
        fn_1_1AB5C0((void**)&spA8, -1);
    }
    for (s32 i = 0; i < W32(arg1, 0x60); i++) {
        void* sp98 = 0;
        fn_1_1AB2B8(metaAt(0x1A8), (void**)&sp98);
        setW(sp98, 0x24, W32(WPtr(arg1, 0x64), i * 4));
        s32 sp94 = 0;
        fn_1_1AC418(metaAt(0xE0), &sp94);
        s32 sp90 = 0;
        fn_1_1AC2E0(metaAt(0xF4), &sp90);
        s32 sp8C = 0;
        fn_1_1AC688(metaAt(0xB8), &sp8C);
        fn_1_1C1FC0((void*)(s32)sp8C, (void*)(s32)W32(sp98, 0x24));
        void* sp14 = 0;
        void* sp10 = 0;
        void* spC = 0;
        void* sp8 = 0;
        fn_1_1AB294((void**)&sp14, (void**)&sp98);
        fn_1_1AC298((void**)&sp10, (s32*)&sp94);
        fn_1_1AC274((void**)&spC, (s32*)&sp90);
        fn_1_1AC250((void**)&sp8, (s32*)&sp8C);
        fn_1_1A5C84((void**)&sp14, (void**)&sp10, (void**)&spC, (void**)&sp8);
        fn_1_19A218((void**)&sp8, -1);
        fn_1_E4318((void**)&spC, -1);
        fn_1_E438C((void**)&sp10, -1);
        fn_1_3B9B0((void**)&sp14, -1);
        fn_801486B4(sp98, 0);
        fn_80143354(sp124, sp98);
        fn_1_1AC7C0((void**)&sp8C, -1);
        fn_1_E4318((void**)&sp90, -1);
        fn_1_E438C((void**)&sp94, -1);
        fn_1_1AB3F0((void**)&sp98, -1);
    }

    fn_1_1AB21C((void**)((char*)arg1 + 4), (void**)&sp124);
    {
        Cont54* cont = (Cont54*)WPtr(arg0, 0x54);
        s32 cnt = cont->count;
        for (s32 bc = 0, boff = 0; bc < cnt; bc += 4) {
            void* elemWord = *(void**)((char*)cont->array + boff);
            void* o = fn_8013672C(elemWord, 0);
            s32 idx = bc / 4;
            boff += 0x10;
            void* o3 = WPtr(WPtr(o, 0xC), 0xC);
            *(s32*)((char*)o3 + 0x20) = idx;
        }
    }
    *(u8*)((char*)arg0 + 0x10) = 1;
    fn_1_1AD424((void**)&sp118, -1);
    fn_1_100670((void**)&sp11C, -1);
    fn_1_1AD708((void**)&sp120, -1);
    fn_1_1A1BF0((void**)&sp124, -1);
}
#else
extern "C" void fn_1_1A9D40(void* arg0, void* arg1) {
    void* sp124 = 0;
    fn_1_1AD77C(metaAt(4), (void**)&sp124);
    s32 sp120 = 0;
    fn_1_1AD5D0(metaAt(0x18), &sp120);
    s32 sp11C = 0;
    fn_1_1AD498(metaAt(0x2C), &sp11C);
    s32 sp118 = 0;
    fn_1_1AD2EC(metaAt(0x40), &sp118);
    void* sp88 = 0;
    void* sp84 = 0;
    void* sp80 = 0;
    void* sp7C = 0;
    fn_1_1AD2C8((void**)&sp88, (void**)&sp124);
    fn_1_1AD2A4((void**)&sp84, (s32*)&sp120);
    fn_1_1AD280((void**)&sp80, (s32*)&sp11C);
    fn_1_1AD25C((void**)&sp7C, (s32*)&sp118);
    fn_1_1A5C84((void**)&sp88, (void**)&sp84, (void**)&sp80, (void**)&sp7C);
    fn_1_19A218((void**)&sp7C, -1);
    fn_1_E4318((void**)&sp80, -1);
    fn_1_E438C((void**)&sp84, -1);
    fn_1_3B9B0((void**)&sp88, -1);

    setW(sp124, 0x2C, W32(arg1, 0x68));
    setW(sp124, 0x30, W32(arg1, 0x6C));
    setW(sp124, 0x34, W32(arg1, 0x70));
    setW(sp124, 0x38, W32(arg1, 0x74));
    *(void**)((char*)sp124 + 0x24) = (char*)arg1 + 0x28;
    *(void**)((char*)sp124 + 0x28) = (char*)arg1 + 0x34;

    for (s32 i = 0; i < W32(arg1, 0x40); i++) {
        void* sub = *(void**)((char*)WPtr(arg1, 0x44) + i * 4);
        void* sp114 = 0;
        if ((W32(arg1, 0x68) == 3) || (W32(arg1, 0x68) == 1)) {
            s32 sp110 = 0;
            fn_1_1AD0B0(metaAt(0x374), &sp110);
            fn_1_1AD038((void**)&sp114, &sp110);
            fn_1_1AD1E8(&sp110, -1);
        } else {
            fn_1_1ACF00(metaAt(0x54), (void**)&sp114);
        }
        *(void**)((char*)sp114 + 0x5C) = (char*)sub + 0x44;
        *(void**)((char*)sp114 + 0x58) = WPtr(sub, 0xB8);
        u8 var26 = (W32(sub, 0x28) == 0) ? 1 : 0;
        fn_1_1A1D54((char*)sp114 + 0x38, (char*)sub, 0x20);
        *(u8*)((char*)sp114 + 0x64) = (W32(sub, 0x20) != 0);
        *(u8*)((char*)sp114 + 0x8C) = (W32(sub, 0x24) != 0);
        *(u8*)((char*)sp114 + 0x66) = (W32(sub, 0x2C) != 0);
        void* sp10C = 0;
        fn_1_1ACD54(metaAt(0x68), (void**)&sp10C);
        void* t30f = WPtr(sub, 0x30);
        *(void**)((char*)sp10C + 0x38) = t30f;
        *(void**)((char*)sp10C + 0x48) = t30f;
        *(u8*)((char*)sp114 + 0x65) = (W32(sub, 0x34) != 0);
        setW(sp114, 0x60, W32(sub, 0x38));
        setW(sp10C, 0x40, W32(sub, 0x3C));
        setW(sp10C, 0x44, W32(sub, 0x40));
        void* sp108 = 0;
        fn_1_1ACBA8(metaAt(0x7C), (void**)&sp108);
        s32 sp104 = 0;
        fn_1_1AC9FC(metaAt(0x90), &sp104);
        s32 v7 = (var26 != 0) ? 1 : 3;
        s32 v6 = (var26 != 0) ? 0 : 2;
        setW(sp108, 0x10, v7);
        setW(sp108, 0xC, v6);
        void* sp78 = 0;
        void* sp74 = 0;
        void* sp70 = 0;
        void* sp6C = 0;
        fn_1_1AC9D8((void**)&sp78, (void**)&sp114, sp108);
        fn_1_1AC9B4((void**)&sp74, (void**)&sp10C);
        fn_1_1AC990((void**)&sp70, (void**)&sp108);
        fn_1_1AC96C((void**)&sp6C, (s32*)&sp104);
        fn_1_1A5C84((void**)&sp78, (void**)&sp74, (void**)&sp70, (void**)&sp6C);
        fn_1_19A218((void**)&sp6C, -1);
        fn_1_E4318((void**)&sp70, -1);
        fn_1_E438C((void**)&sp74, -1);
        fn_1_3B9B0((void**)&sp78, -1);
        fn_1_1BB508(sp114, 1);
        fn_1_1BB508(sp114, 0);
        fn_80142F88((void*)(s32)sp104, var26 == 0);

        setW(sp114, 0x90, W32(sub, 0xBC));
        for (s32 k = 0; k < W32(sub, 0xBC); k++) {
            void* elem = *(void**)((char*)WPtr(sub, 0xC0) + k * 4);
            void* sp100 = 0;
            fn_1_1AC834(metaAt(0xA4), (void**)&sp100);
            setW(sp100, 0x28, W32(elem, 0));
            setW(sp100, 0x2C, W32(elem, 4));
            setW(sp100, 0x30, W32(elem, 8));
            s32 spFC = 0;
            fn_1_1AC688(metaAt(0xB8), &spFC);
            if (W32(sp100, 0x2C) != 0) {
                fn_1_1C11E0((void*)(s32)spFC, (void*)(s32)W32(sp100, 0x2C), 0);
            }
            if (W32(sp100, 0x28) != 0) {
                s32 sp128 = 0;
                s32 sp12C = 0;
                fn_1_1A0D5C((char*)(s32)W32(sp100, 0x28) + 0x48, &sp128);
                fn_1_1A0D5C((char*)(s32)W32(sp100, 0x28) + 0x50, &sp12C);
                s32 spF8 = 0;
                fn_1_1AC550(metaAt(0xCC), &spF8);
                fn_1_1E3A9C((void*)(s32)spF8, 0, 0, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spF8, 0, 1, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spF8, 1, 0, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spF8, 1, 1, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spF8, 0, 0, 1, &sp128);
                fn_1_1C0594((void*)(s32)spFC, (void*)(s32)W32(sp100, 0x28), (void*)(s32)spF8,
                            (char*)(s32)W32(sp100, 0x28) + 0x1C, 0);
                fn_1_10ACE8((void**)&spF8, -1);
            }
            s32 spF4 = 0;
            fn_1_1AC418(metaAt(0xE0), &spF4);
            s32 spF0 = 0;
            fn_1_1AC2E0(metaAt(0xF4), &spF0);
            void* sp68 = 0;
            void* sp64 = 0;
            void* sp60 = 0;
            void* sp5C = 0;
            fn_1_1AC2BC((void**)&sp68, (void**)&sp100);
            fn_1_1AC298((void**)&sp64, (s32*)&spF4);
            fn_1_1AC274((void**)&sp60, (s32*)&spF0);
            fn_1_1AC250((void**)&sp5C, &spFC);
            fn_1_1A5C84((void**)&sp68, (void**)&sp64, (void**)&sp60, (void**)&sp5C);
            fn_1_19A218((void**)&sp5C, -1);
            fn_1_E4318((void**)&sp60, -1);
            fn_1_E438C((void**)&sp64, -1);
            fn_1_3B9B0((void**)&sp68, -1);
            fn_1_1AC1BC(sp114, k, sp100);
            fn_1_E4318((void**)&spF0, -1);
            fn_1_E438C((void**)&spF4, -1);
            fn_1_1AC7C0((void**)&spFC, -1);
            fn_1_19AC40((void**)&sp100, -1);
        }

        if (W32(sub, 0xC4) >= W32(WPtr(sp10C, 0x3C), 8)) {
            fn_800281F0(WPtr(sp10C, 0x3C), W32(sub, 0xC4), 4);
        }
        for (s32 k = 0; k < W32(sub, 0xC4); k++) {
            void* e2 = *(void**)((char*)WPtr(sub, 0xC8) + k * 4);
            void* spEC = 0;
            fn_1_1AC010(metaAt(0x108), (void**)&spEC);
            setW(spEC, 0x34, W32(e2, 0x6C));
            *(f32*)((char*)spEC + 0x38) = WF(e2, 0x70);
            *(void**)((char*)spEC + 0x3C) = e2;
            *(void**)((char*)spEC + 0x40) = (char*)e2 + 0xC;
            *(void**)((char*)spEC + 0x44) = (char*)e2 + 0x18;
            *(void**)((char*)spEC + 0x48) = (char*)e2 + 0x24;
            *(void**)((char*)spEC + 0x4C) = (char*)e2 + 0x30;
            *(void**)((char*)spEC + 0x50) = (char*)e2 + 0x3C;
            *(void**)((char*)spEC + 0x54) = (char*)e2 + 0x48;
            *(void**)((char*)spEC + 0x58) = (char*)e2 + 0x54;
            *(void**)((char*)spEC + 0x5C) = (char*)e2 + 0x60;
            setW(spEC, 0x68, W32(e2, 0x7C));
            setW(spEC, 0x60, W32(e2, 0x74));
            setW(spEC, 0x64, W32(e2, 0x78));
            *(void**)((char*)spEC + 0x28) = WPtr(e2, 0x80);
            *(void**)((char*)spEC + 0x2C) = WPtr(e2, 0x84);
            *(void**)((char*)spEC + 0x30) = WPtr(e2, 0x88);
            setW(spEC, 0x24, W32(e2, 0x8C));
            s32 spE8 = 0;
            fn_1_1ABE64(metaAt(0x130), &spE8);
            s32 spE4 = 0;
            fn_1_1ABCB8(metaAt(0x144), &spE4);
            s32 spE0 = 0;
            fn_1_1AC688(metaAt(0xB8), &spE0);
            if (WPtr(spEC, 0x2C) != 0) {
                s32 spDC = 0;
                fn_1_1ABB0C(metaAt(0x158), &spDC);
                s32 col = 0;
                fn_1_1A0D5C((char*)WPtr(spEC, 0x2C) + 0x1C, &col);
                u8 cb = (u8)col;
                u8 cg = (u8)(col >> 8);
                u8 cr = (u8)(col >> 16);
                u8 ca = (u8)(col >> 24);
                f32 buf160[4];
                f32 buf150[4];
                f32 buf140[4];
                f32 buf130[4];
                void* c1 = fn_1_1353FC(buf140, cr, cg, &lbl_1_rodata_170A4, cb,
                                       (f32)cb * lbl_1_rodata_170A4, (f32)cg * lbl_1_rodata_170A4,
                                       (f32)cr * lbl_1_rodata_170A4, (f32)ca * lbl_1_rodata_170A4);
                fn_1_1ABAE8(buf160, c1);
                s32 col2 = 0;
                fn_1_1A0D5C((char*)WPtr(spEC, 0x2C) + 0x4C, &col2);
                u8 cb2 = (u8)col2;
                u8 cg2 = (u8)(col2 >> 8);
                u8 cr2 = (u8)(col2 >> 16);
                u8 ca2 = (u8)(col2 >> 24);
                void* c2 = fn_1_1353FC(buf130, cr2, cg2, &lbl_1_rodata_170A4, cb2,
                                       (f32)cb2 * lbl_1_rodata_170A4, (f32)cg2 * lbl_1_rodata_170A4,
                                       (f32)cr2 * lbl_1_rodata_170A4, (f32)ca2 * lbl_1_rodata_170A4);
                fn_1_1ABAE8(buf150, c2);
                fn_80144ABC((void*)(s32)spDC, 0, 0, 0, buf160);
                fn_80144ABC((void*)(s32)spDC, 0, 1, 0, buf150);
                fn_80144ABC((void*)(s32)spDC, 1, 0, 0, buf160);
                fn_80144ABC((void*)(s32)spDC, 1, 1, 0, buf150);
                fn_80144ABC((void*)(s32)spDC, 0, 0, 1, buf160);
                fn_1_1C11E0((void*)(s32)spE0, WPtr(spEC, 0x2C), spDC);
                fn_1_1ABC44((void**)&spDC, -1);
            }
            if (WPtr(spEC, 0x30) != 0) {
                fn_1_1C1FC0((void*)(s32)spE0, WPtr(spEC, 0x30));
            }
            if (WPtr(spEC, 0x28) != 0) {
                s32 spD4 = 0;
                fn_1_1AC550(metaAt(0xCC), &spD4);
                s32 sp128 = 0;
                s32 sp12C = 0;
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x48, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x50, &sp12C);
                fn_1_1E3A9C((void*)(s32)spD4, 0, 0, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spD4, 0, 1, 0, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x5C, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x64, &sp12C);
                fn_1_1E3A9C((void*)(s32)spD4, 1, 0, 0, &sp128);
                fn_1_1E3A9C((void*)(s32)spD4, 1, 1, 0, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x6C, &sp128);
                fn_1_1A0D5C((char*)WPtr(spEC, 0x28) + 0x74, &sp12C);
                fn_1_1E3A9C((void*)(s32)spD4, 0, 0, 1, &sp128);
                fn_1_1C0594((void*)(s32)spE0, WPtr(spEC, 0x28), (void*)(s32)spD4,
                            (char*)WPtr(spEC, 0x28) + 0x1C, spEC);
                fn_1_10ACE8((void**)&spD4, -1);
            }
            void* sp58 = 0;
            void* sp54 = 0;
            void* sp50 = 0;
            void* sp4C = 0;
            fn_1_1ABAC4((void**)&sp58, (void**)&spEC);
            fn_1_1ABAA0((void**)&sp54, (s32*)&spE8);
            fn_1_1ABA7C((void**)&sp50, (s32*)&spE4);
            fn_1_1AC250((void**)&sp4C, (s32*)&spE0);
            fn_1_1A5C84((void**)&sp58, (void**)&sp54, (void**)&sp50, (void**)&sp4C);
            fn_1_19A218((void**)&sp4C, -1);
            fn_1_E4318((void**)&sp50, -1);
            fn_1_E438C((void**)&sp54, -1);
            fn_1_3B9B0((void**)&sp58, -1);
            fn_80150FCC(sp10C, spEC);
            fn_8005B9F8(WPtr(sp10C, 0x3C), spEC);
            if (W32(spEC, 0x24) == 1) {
                *(u8*)((char*)spEC + 0x6E) = *(u8*)((char*)e2 + 0x90);
                *(u8*)((char*)spEC + 0x6C) = *(u8*)((char*)e2 + 0x91);
            }
            fn_1_1AC7C0((void**)&spE0, -1);
            fn_1_1ABDF0((void**)&spE4, -1);
            fn_1_1ABF9C((void**)&spE8, -1);
            fn_1_1AC148((void**)&spEC, -1);
        }

        if (*(u8*)((char*)sp114 + 0x65) != 0) {
            for (s32 k = 0; k < W32(sp10C, 0x38) - 1; k++) {
                void* sp48 = 0;
                fn_1_1C28D4((void**)&sp48, fn_1_1ABA68(sp10C, k));
                void* spD0 = 0;
                fn_1_1ABA44((void**)&spD0, (void**)&sp48);
                fn_1_1AC148((void**)&sp48, -1);
                fn_80150FCC(sp10C, spD0);
                fn_1_1AC148((void**)&spD0, -1);
            }
        }
        setW(sp10C, 0x34, W32(sub, 0xCC));
        fn_80143354(sp124, sp114);
        fn_1_1ACB34((void**)&sp104, -1);
        fn_1_1ACCE0((void**)&sp108, -1);
        fn_1_1ACE8C((void**)&sp10C, -1);
        fn_1_19A1A4((void**)&sp114, -1);
    }

    fn_1_1AB9D4(sp124, fn_1_1C022C(sp124, W32(arg1, 0x78)));
    for (s32 i = 0; i < W32(arg1, 0x48); i++) {
        void* spCC = 0;
        fn_1_1AB828(metaAt(0x16C), (void**)&spCC);
        setW(spCC, 0x24, W32(WPtr(arg1, 0x4C), i * 4));
        s32 spC8 = 0;
        fn_1_1AC418(metaAt(0xE0), &spC8);
        s32 spC4 = 0;
        fn_1_1AC2E0(metaAt(0xF4), &spC4);
        s32 spC0 = 0;
        fn_1_1AC550(metaAt(0xCC), &spC0);
        s32 sp128 = 0;
        s32 sp12C = 0;
        fn_1_1A0D5C((char*)(s32)W32(spCC, 0x24) + 0x48, &sp128);
        fn_1_1A0D5C((char*)(s32)W32(spCC, 0x24) + 0x50, &sp12C);
        fn_1_1E3A9C((void*)(s32)spC0, 0, 0, 1, &sp128);
        s32 spBC = 0;
        fn_1_1AC688(metaAt(0xB8), &spBC);
        fn_1_1C0594((void*)(s32)spBC, (void*)(s32)W32(spCC, 0x24), (void*)(s32)spC0,
                    (char*)(s32)W32(spCC, 0x24) + 0x1C, 0);
        void* sp44 = 0;
        void* sp40 = 0;
        void* sp3C = 0;
        void* sp38 = 0;
        fn_1_1AB804((void**)&sp44, (void**)&spCC);
        fn_1_1AC298((void**)&sp40, (s32*)&spC8);
        fn_1_1AC274((void**)&sp3C, (s32*)&spC4);
        fn_1_1AC250((void**)&sp38, (s32*)&spBC);
        fn_1_1A5C84((void**)&sp44, (void**)&sp40, (void**)&sp3C, (void**)&sp38);
        fn_1_19A218((void**)&sp38, -1);
        fn_1_E4318((void**)&sp3C, -1);
        fn_1_E438C((void**)&sp40, -1);
        fn_1_3B9B0((void**)&sp44, -1);
        fn_801486B4(spCC, 0);
        fn_80143354(sp124, spCC);
        fn_1_1AC7C0((void**)&spBC, -1);
        fn_1_10ACE8((void**)&spC0, -1);
        fn_1_E4318((void**)&spC4, -1);
        fn_1_E438C((void**)&spC8, -1);
        fn_1_1AB960((void**)&spCC, -1);
    }
    for (s32 i = 0; i < W32(arg1, 0x50); i++) {
        void* spB8 = 0;
        fn_1_1AB658(metaAt(0x180), (void**)&spB8);
        setW(spB8, 0x24, W32(WPtr(arg1, 0x54), i * 4));
        s32 spB4 = 0;
        fn_1_1AC418(metaAt(0xE0), &spB4);
        s32 spB0 = 0;
        fn_1_1AC2E0(metaAt(0xF4), &spB0);
        s32 spAC = 0;
        fn_1_1AC688(metaAt(0xB8), &spAC);
        fn_1_1C11E0((void*)(s32)spAC, (void*)(s32)W32(spB8, 0x24), 0);
        void* sp34 = 0;
        void* sp30 = 0;
        void* sp2C = 0;
        void* sp28 = 0;
        fn_1_1AB634((void**)&sp34, (void**)&spB8);
        fn_1_1AC298((void**)&sp30, (s32*)&spB4);
        fn_1_1AC274((void**)&sp2C, (s32*)&spB0);
        fn_1_1AC250((void**)&sp28, (s32*)&spAC);
        fn_1_1A5C84((void**)&sp34, (void**)&sp30, (void**)&sp2C, (void**)&sp28);
        fn_1_19A218((void**)&sp28, -1);
        fn_1_E4318((void**)&sp2C, -1);
        fn_1_E438C((void**)&sp30, -1);
        fn_1_3B9B0((void**)&sp34, -1);
        fn_801486B4(spB8, 0);
        fn_80143354(sp124, spB8);
        fn_1_1AC7C0((void**)&spAC, -1);
        fn_1_E4318((void**)&spB0, -1);
        fn_1_E438C((void**)&spB4, -1);
        fn_1_1AB790((void**)&spB8, -1);
    }
    for (s32 i = 0; i < W32(arg1, 0x58); i++) {
        void* spA8 = 0;
        fn_1_1AB488(metaAt(0x194), (void**)&spA8);
        setW(spA8, 0x24, W32(WPtr(arg1, 0x5C), i * 4));
        s32 spA4 = 0;
        fn_1_1AC418(metaAt(0xE0), &spA4);
        s32 spA0 = 0;
        fn_1_1AC2E0(metaAt(0xF4), &spA0);
        s32 sp9C = 0;
        fn_1_1AC688(metaAt(0xB8), &sp9C);
        fn_1_1C11E0((void*)(s32)sp9C, (void*)(s32)W32(spA8, 0x24), 0);
        void* sp24 = 0;
        void* sp20 = 0;
        void* sp1C = 0;
        void* sp18 = 0;
        fn_1_1AB464((void**)&sp24, (void**)&spA8);
        fn_1_1AC298((void**)&sp20, (s32*)&spA4);
        fn_1_1AC274((void**)&sp1C, (s32*)&spA0);
        fn_1_1AC250((void**)&sp18, (s32*)&sp9C);
        fn_1_1A5C84((void**)&sp24, (void**)&sp20, (void**)&sp1C, (void**)&sp18);
        fn_1_19A218((void**)&sp18, -1);
        fn_1_E4318((void**)&sp1C, -1);
        fn_1_E438C((void**)&sp20, -1);
        fn_1_3B9B0((void**)&sp24, -1);
        fn_801486B4(spA8, 0);
        fn_80143354(sp124, spA8);
        fn_1_1AC7C0((void**)&sp9C, -1);
        fn_1_E4318((void**)&spA0, -1);
        fn_1_E438C((void**)&spA4, -1);
        fn_1_1AB5C0((void**)&spA8, -1);
    }
    for (s32 i = 0; i < W32(arg1, 0x60); i++) {
        void* sp98 = 0;
        fn_1_1AB2B8(metaAt(0x1A8), (void**)&sp98);
        setW(sp98, 0x24, W32(WPtr(arg1, 0x64), i * 4));
        s32 sp94 = 0;
        fn_1_1AC418(metaAt(0xE0), &sp94);
        s32 sp90 = 0;
        fn_1_1AC2E0(metaAt(0xF4), &sp90);
        s32 sp8C = 0;
        fn_1_1AC688(metaAt(0xB8), &sp8C);
        fn_1_1C1FC0((void*)(s32)sp8C, (void*)(s32)W32(sp98, 0x24));
        void* sp14 = 0;
        void* sp10 = 0;
        void* spC = 0;
        void* sp8 = 0;
        fn_1_1AB294((void**)&sp14, (void**)&sp98);
        fn_1_1AC298((void**)&sp10, (s32*)&sp94);
        fn_1_1AC274((void**)&spC, (s32*)&sp90);
        fn_1_1AC250((void**)&sp8, (s32*)&sp8C);
        fn_1_1A5C84((void**)&sp14, (void**)&sp10, (void**)&spC, (void**)&sp8);
        fn_1_19A218((void**)&sp8, -1);
        fn_1_E4318((void**)&spC, -1);
        fn_1_E438C((void**)&sp10, -1);
        fn_1_3B9B0((void**)&sp14, -1);
        fn_801486B4(sp98, 0);
        fn_80143354(sp124, sp98);
        fn_1_1AC7C0((void**)&sp8C, -1);
        fn_1_E4318((void**)&sp90, -1);
        fn_1_E438C((void**)&sp94, -1);
        fn_1_1AB3F0((void**)&sp98, -1);
    }

    fn_1_1AB21C((void**)((char*)arg1 + 4), (void**)&sp124);
    {
        Cont54* cont = (Cont54*)WPtr(arg0, 0x54);
        s32 cnt = cont->count;
        for (s32 bc = 0, boff = 0; bc < cnt; bc += 4) {
            void* elemWord = *(void**)((char*)cont->array + boff);
            void* o = fn_8013672C(elemWord, 0);
            s32 idx = bc / 4;
            boff += 0x10;
            void* o3 = WPtr(WPtr(o, 0xC), 0xC);
            *(s32*)((char*)o3 + 0x20) = idx;
        }
    }
    *(u8*)((char*)arg0 + 0x10) = 1;
    fn_1_1AD424((void**)&sp118, -1);
    fn_1_100670((void**)&sp11C, -1);
    fn_1_1AD708((void**)&sp120, -1);
    fn_1_1A1BF0((void**)&sp124, -1);
}
#endif
