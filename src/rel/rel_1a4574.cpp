// REL unit .text 0x1A4574..0x1A5F60 (GUI screen creation):
//   fn_1_1A4574(name, outIdx): linear search of the screen-entry
//     table at glob+0x34 (count +0x38) by name at entry+8.
//   fn_1_1A4628(self, arg1, name): installs self as lbl_1_bss_4C070,
//     mode-2 audio node creation, creates the +0x54/+0x24/+0x68/+0x28
//     objects, the meta-validated byte at obj68+fieldOff, the pooled
//     4259C object into +0x04, then (name != 0) reads the named data
//     block: pointer list (+0x48), BB218 list (+0x44) with
//     append-if-absent entries, screen table (+0x34/+0x38) with
//     per-entry sub-lists (AE8B0 at +0x44, AE358 at +0xC0, AE204 at
//     +0xC8 of each sub-entry; flag-gated 0x5C/0x4C/0x44/0x58
//     sub-object reads), the +0x58 block, the 9090 array (+0x3C),
//     and finally the 140864 node registration + 1A5C84/BFBC8
//     screen-register sequence.
//   fn_1_1A5C84(a,b,c,d): fn_801483D8/48368/48448/484B8 chain.
//   fn_1_1A5CF0/fn_1_1A5E58: destructors (vt + 24BE4/24BF4, list
//     teardown at +0x1C/+0x44, fn_1_1A0468, optional free).
//
// Call arguments checked per call site against retail asm:
// fn_1_23DD74(created, temp) and fn_1_100448(created, temp) take
// the vtable result in r3 and the owner in r4; fn_80056688(meta,
// name) and fn_8005A5AC(field, *80233D30); fn_1_1BB218(alloc,
// count); fn_1_1BAD6C(reader) single-arg; fn_80143538/43928/43C38
// take only the pool.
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
typedef signed short s16;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct Glob730 {
    u8 pad00[0x54];
    void* f54; // 0x54
    void* f58; // 0x58
};

struct ListObj {
    s32 f0;   // 0x00
    void* f4; // 0x04 array
    void* f8; // 0x08 vtable
    s32 fC;   // 0x0C kind
    s32 f10;  // 0x10 count
};

struct Entry {
    s32 f0;        // 0x00
    RefObj* f4;    // 0x04
    char name[0x20]; // 0x08
    void* f28;     // 0x28
    s32 f2C;       // 0x2C
    void* f30;     // 0x30
    void* f34;     // 0x34
    s32 f38;       // 0x38
    void* f3C;     // 0x3C
    s32 f40;       // 0x40
    void* f44;     // 0x44
    s32 f48;       // 0x48
    void* f4C;     // 0x4C
    s32 f50;       // 0x50
    void* f54;     // 0x54
    s32 f58;       // 0x58
    void* f5C;     // 0x5C
    s32 f60_count; // 0x60 (mode at +0x68 via name+0x60)
    void* f64;     // 0x64
    s32 f68;       // 0x68 mode
    s32 f6C;       // 0x6C mode
    s32 f70;       // 0x70
    s32 f74;       // 0x74
    s32 f78;       // 0x78
};

struct Scr {
    RefObj* f00; // 0x00
    RefObj* f04; // 0x04
    u8 pad08[0xC];
    void* f14; // 0x14
    u8 pad18[0xC];
    RefObj* f24; // 0x24
    RefObj* f28; // 0x28
    u8 pad2C[8];
    Entry** arr34; // 0x34
    s32 cnt38;     // 0x38
    void** arr3C;  // 0x3C
    s32 cnt40;     // 0x40
    void* f44;     // 0x44 BB218 list
    ListObj* f48;  // 0x48 pointer list
    s32 f4C;       // 0x4C
    s32 f50;       // 0x50
    RefObj* f54;   // 0x54
    void* f58;     // 0x58
    u8 pad5C[0xC];
    RefObj* f68; // 0x68
};

struct Reader {
    u8 pad00[0x0C];
    char* cursor; // 0x0C
};

struct Holder {
    u8 pad00[8];
    ListObj* f8; // 0x08
};

struct Elem12 {
    void* a; // 0x00
    void* b; // 0x04
    void* c; // 0x08
};

extern "C" {
extern Glob730* lbl_1_bss_730;
extern void* lbl_1_bss_28B0;
extern Scr* lbl_1_bss_4C070;
extern f32 lbl_1_bss_4C074;
extern void* lbl_1_bss_4259C;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_53058;
extern void* lbl_80233D30;
extern f32 lbl_80239B10[];
extern f32 lbl_1_rodata_17088;
extern f32 lbl_1_rodata_1708C;
extern f32 lbl_1_rodata_17090;
extern f32 lbl_1_rodata_17094;
extern f32 lbl_1_rodata_17098;
extern char lbl_1_data_24810[];
extern char lbl_1_data_24848[];
extern char lbl_1_data_24950[];
extern char lbl_1_data_24B9C[];
extern char lbl_1_data_24BA8[];
extern char lbl_1_data_24BB8[];
extern char lbl_1_data_24BC8[];
extern char lbl_1_data_24BD8[];
extern char lbl_1_data_24BE4[];
extern char lbl_1_data_24BF4[];
extern char lbl_1_data_24C00[];
extern char lbl_1_data_24C0C[];
extern char lbl_1_data_24C24[];
extern char lbl_1_data_24C34[];
extern char lbl_1_data_24C44[];
extern char lbl_1_data_24C54[];
void* memcpy(void* dst, const void* src, int n);
s32 strcmp(const char* a, const char* b);
s32 strncmp(const char* a, const char* b, u32 n);
void fn_800590E4(void* p);
void fn_80006E00(void* p);
void* fn_1_136A10(void* a, s32 b);
void fn_1_23E70C();
void* fn_1_23DD74(void* created, void* temp);
void* fn_1_199CFC(void* a);
void* fn_1_19EBC4(void* a);
void* fn_1_19926C(void* a);
void fn_1_1B98F0();
void* fn_80150954(void* a);
void fn_8014FFB0(void* a, void* b);
void* fn_80056688(void* meta, const char* name);
u8 fn_8005A5AC(void* a, void* b);
void* fn_1_100448(void* created, void* temp);
void fn_1_1A650C(void** out, void* holder);
void* fn_1_6EE4(void* mgr, void* name);
void fn_1_1BAD6C(void* a);
void fn_1_1B9D8C(void* a);
void fn_1_1B1168(void* a);
void fn_1_1C93F0();
void fn_1_1C7E10(void* a);
s32 fn_1_1A0B04(void* a);
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
void* fn_1_1BB218(void* obj, s32 count);
void* fn_1_1B0520(void* reader);
void fn_1_1A13F0(void* holder, void* reader);
void fn_1_1AE204(s32* arg0, s32 n);
void fn_1_1AE358(s32* arg0, s32 n);
void fn_1_1AE3F0(s32* arg0, s32 n);
void fn_1_1AE53C(s32* arg0, s32 n);
void fn_1_1AE69C(s32* arg0, s32 n);
void fn_1_1AE7B0(s32* arg0, s32 n);
void fn_1_1AE8B0(s32* arg0, s32 n);
s32 fn_1_1BB134(s32 a);
void fn_1_1BA378(void* obj, void* reader);
void fn_1_1B0C40(void* obj, void* reader);
void fn_1_1B1594(void* obj, void* reader);
void fn_1_1B1714(void* obj, void* reader);
void fn_1_1C76D4(void* obj, void* reader);
void fn_1_1C7978(void* obj, void* reader);
void fn_1_1C7ACC(void* obj);
void fn_1_1BAB9C(void* obj, void* reader);
void* fn_1_1A5F60();
s32 fn_1_1D4854(void* self, char* name);
void* fn_1_1B9090(void* reader);
void fn_1_1B98BC(void* reader);
void* fn_80140864(void* a);
void fn_8014DAD4(void* a, s32 b, void* c, s32 d);
void* fn_80144628(void* a);
void* fn_80143538(void* a);
void* fn_80143928(void* a);
void* fn_80143C38(void* a);
void fn_801483D8(void* self, void* value);
void fn_80148368(void* self, void* value);
void fn_80148448(void* self, void* value);
void fn_801484B8(void* self);
void fn_1_1BFBC8(void* a, void** b);
void fn_1_1A5C84(void** a, void** b, void** c, void** d);
void fn_1_1A0468(void* self, s32 flag);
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

static inline s32 read32(Reader* r) {
    s32 v;
    memcpy(&v, r->cursor, 4);
    r->cursor += 4;
    return v;
}

static inline void* W(char* p, s32 off) { return (void*)(s32)*(s32*)(p + off); }
static inline void setW(char* p, s32 off, s32 v) { *(s32*)(p + off) = v; }
static inline void setP(char* p, s32 off, void* v) { *(void**)(p + off) = v; }
static inline void setF(char* p, s32 off, f32 v) { *(f32*)(p + off) = v; }

static inline void releaseByKind(ListObj* o) {
    if (o->f4 != 0) {
        switch (o->fC) {
        case 0:
            fn_1_1B8DCC(o->f4);
            break;
        case 1:
            fn_1_1B8E20(o->f4);
            break;
        case 2:
            fn_1_1B8EB8(o->f4);
            break;
        }
        o->f4 = 0;
    }
    o->f0 = 0;
}

extern "C" void* fn_1_1A4574(char* name, s32* outIdx) {
    for (s32 i = 0;; i++) {
        if (i >= lbl_1_bss_4C070->cnt38) {
            if (outIdx != 0) {
                *outIdx = -1;
            }
            return 0;
        }
        if (strcmp(name, lbl_1_bss_4C070->arr34[i]->name) == 0) {
            if (outIdx != 0) {
                *outIdx = i;
            }
            return lbl_1_bss_4C070->arr34[i];
        }
    }
}

static inline void init5C(char* o) {
    setP(o, 0, lbl_1_data_24810);
    setW(o, 4, 0);
    setP(o, 0, lbl_1_data_24848);
    setW(o, 8, 0);
    setW(o, 0x18, -1);
    setP(o, 0, lbl_1_data_24C00);
    setW(o, 0x48, -0x7BA);
    setW(o, 0x50, -0x7BA);
    setW(o, 0x48, -0x7BA);
    setW(o, 0x50, -0x7BA);
    *(u8*)(o + 0x1C) = 0;
    setF(o, 0x2C, lbl_1_rodata_17098);
    setF(o, 0x30, lbl_1_rodata_17098);
    setF(o, 0x34, lbl_1_rodata_17098);
    setF(o, 0x38, lbl_1_rodata_17098);
    setF(o, 0x3C, lbl_1_rodata_17098);
    setW(o, 0x48, -0x7BA);
    setW(o, 0x50, -0x7BA);
    setF(o, 0x40, lbl_1_rodata_17098);
    setW(o, 0x44, -1);
    setW(o, 0x58, 0);
}

static inline void init4C(char* o) {
    setP(o, 0, lbl_1_data_24810);
    setW(o, 4, 0);
    setP(o, 0, lbl_1_data_24848);
    setW(o, 8, 0);
    setW(o, 0x18, -1);
    setP(o, 0, lbl_1_data_24BF4);
    setW(o, 0x1C, -0x7BA);
    setF(o, 0x24, lbl_1_rodata_17098);
    setF(o, 0x28, lbl_1_rodata_17098);
    setF(o, 0x2C, lbl_1_rodata_17098);
    setF(o, 0x30, lbl_1_rodata_17098);
    setF(o, 0x34, lbl_1_rodata_17098);
    setF(o, 0x38, lbl_1_rodata_17098);
    setF(o, 0x3C, lbl_1_rodata_17098);
    setF(o, 0x40, lbl_1_rodata_17098);
    setW(o, 0x44, 0);
    setF(o, 0x24, lbl_1_rodata_17098);
    setF(o, 0x28, lbl_1_rodata_17098);
    setF(o, 0x2C, lbl_1_rodata_17098);
    setF(o, 0x30, lbl_1_rodata_17098);
    setF(o, 0x34, lbl_1_rodata_17098);
    setF(o, 0x38, lbl_1_rodata_17098);
    setF(o, 0x3C, lbl_1_rodata_17098);
    setF(o, 0x40, lbl_1_rodata_17098);
    setW(o, 0x1C, -0x7BA);
    *(u8*)(o + 0x48) = 0;
}

static inline void init44(char* o) {
    setP(o, 0, lbl_1_data_24810);
    setW(o, 4, 0);
    setP(o, 0, lbl_1_data_24848);
    setW(o, 8, 0);
    setW(o, 0x18, -1);
    setP(o, 0, lbl_1_data_24BE4);
    setP(o, 0x20, 0);
    setW(o, 0x1C, 0);
    {
        void* r = *(void**)(o + 0x20);
        if (r != 0) {
            refRelease((RefObj*)r);
        }
    }
    setP(o, 0x20, 0);
    setF(o, 0x28, lbl_80239B10[0]);
    setF(o, 0x2C, lbl_80239B10[1]);
    setF(o, 0x30, lbl_80239B10[2]);
    setF(o, 0x34, lbl_80239B10[0]);
    setF(o, 0x38, lbl_80239B10[1]);
    setF(o, 0x3C, lbl_80239B10[2]);
    setF(o, 0x24, lbl_1_rodata_17094);
    *(u8*)(o + 0x40) = 0;
}


static inline void init58C(char* o) {
    setP(o, 0, lbl_1_data_24810);
    setW(o, 4, 0);
    setP(o, 0, lbl_1_data_24848);
    setW(o, 8, 0);
    setW(o, 0x18, -1);
    setP(o, 0, lbl_1_data_24BE4);
    setP(o, 0x20, 0);
    setW(o, 0x1C, 0);
    {
        void* r = *(void**)(o + 0x20);
        if (r != 0) {
            refRelease((RefObj*)r);
        }
    }
    setP(o, 0x20, 0);
    setF(o, 0x28, lbl_80239B10[0]);
    setF(o, 0x2C, lbl_80239B10[1]);
    setF(o, 0x30, lbl_80239B10[2]);
    setF(o, 0x34, lbl_80239B10[0]);
    setF(o, 0x38, lbl_80239B10[1]);
    setF(o, 0x3C, lbl_80239B10[2]);
    setF(o, 0x24, lbl_1_rodata_17094);
    *(u8*)(o + 0x40) = 0;
    setP(o, 0, lbl_1_data_24BC8);
    setW(o, 0x4C, 0);
    setW(o, 0x48, 0);
    *(u8*)(o + 0x50) = 0;
    *(u8*)(o + 0x51) = 1;
}

extern "C" void fn_1_1A4628(Scr* arg0, void* arg1, void* arg2) {
    lbl_1_bss_4C070 = arg0;
    if (*(s32*)((char*)lbl_1_bss_28B0 + 0x60) == 2) {
        fn_1_23E70C();
        void* temp = fn_1_136A10(lbl_1_bss_730->f54, 1);
        void* created = ((void* (*)(void*, s32))(*(void***)temp)[7])(temp, 0x18BC);
        s32 v = (s32)created;
        if (v != 0) {
            v = (s32)fn_1_23DD74(created, temp);
        }
        arg0->f50 = v;
    }
    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(arg0->f54);
        arg0->f54 = (RefObj*)fn_1_199CFC(pool);
    }
    arg0->f14 = arg1;
    arg0->f4C = -1;
    fn_1_1B98F0();
    lbl_1_bss_4C074 = lbl_1_rodata_17088;
    (&lbl_1_bss_4C074)[1] = lbl_1_rodata_1708C;
    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(arg0->f24);
        arg0->f24 = (RefObj*)fn_1_19EBC4(pool);
    }
    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(arg0->f68);
        arg0->f68 = (RefObj*)fn_80150954(pool);
    }
    {
        void* slotRes = ((void* (*)(void*))(*(void***)arg1)[35])(arg1);
        fn_8014FFB0(arg0->f68, slotRes);
    }
    {
        void* slotRes = ((void* (*)(void*))(*(void***)arg0->f68)[19])(arg0->f68);
        void* field = fn_80056688(slotRes, lbl_1_data_24950 + 0x104);
        if ((field == 0) || (fn_8005A5AC(field, lbl_80233D30) == 0)) {
            field = 0;
        }
        *(s32*)((char*)arg0->f68 + *(s32*)((char*)field + 8)) = 2;
    }
    {
        void* temp = fn_1_136A10(lbl_1_bss_730->f54, 1);
        if (lbl_1_bss_4259C == 0) {
            void* created = ((void* (*)(void*, s32))(*(void***)temp)[7])(temp, 8);
            u32 v = (u32)created;
            if (v != 0) {
                v = (u32)fn_1_100448(created, temp);
            }
            lbl_1_bss_4259C = (void*)v;
        }
    }
    {
        RefObj* sp20 = 0;
        fn_1_1A650C((void**)&sp20, lbl_1_bss_4259C);
        refAdd(sp20);
        refRelease(arg0->f04);
        arg0->f04 = sp20;
        refRelease(sp20);
    }
    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(arg0->f28);
        arg0->f28 = (RefObj*)fn_1_19926C(pool);
    }

    if (arg2 != 0) {
        Reader* reader = (Reader*)fn_1_6EE4(lbl_1_bss_E78, arg2);
        s32 firstWord;
        memcpy(&firstWord, reader->cursor, 4);
        reader->cursor += 4;
        (void)firstWord;
        fn_1_1BAD6C(reader);
        fn_1_1B9D8C(reader);
        fn_1_1B1168(reader);
        fn_1_1C93F0();
        fn_1_1C7E10(reader);
        fn_1_1A0B04(reader);

        s32 cnt48 = read32(reader);
        if (cnt48 > 0) {
            ListObj* list = (ListObj*)fn_1_1B8D58(0x14);
            if (list != 0) {
                list->f8 = lbl_1_data_24C54;
                list->f0 = cnt48;
                list->fC = 1;
                switch (list->fC) {
                case 0:
                    list->f4 = fn_1_1B8D78(cnt48 * 4);
                    break;
                case 1:
                    list->f4 = fn_1_1B8D58(cnt48 * 4);
                    break;
                case 2:
                    list->f4 = fn_1_1B8E40(cnt48 * 4);
                    break;
                }
                list->f8 = lbl_1_data_24C44;
                list->f10 = 0;
                list->f8 = lbl_1_data_24C34;
                list->f8 = lbl_1_data_24C24;
            }
            arg0->f48 = list;
        }
        for (s32 i = 0; i < cnt48; i++) {
            s32 w = read32(reader);
            s32 val = fn_1_1BB134(w);
            ListObj* list = arg0->f48;
            ((void (*)(void*, s32*))(*(void***)((char*)list + 8))[3])(list, &val);
        }

        s32 cnt44 = read32(reader);
        {
            void* alloc = fn_1_1B8D58(0x18);
            void* obj44 = alloc;
            if (alloc != 0) {
                obj44 = fn_1_1BB218(alloc, cnt44);
            }
            arg0->f44 = obj44;
        }
        for (s32 i = 0; i < cnt44; i++) {
            struct AppItem {
                s32 id;
                s32 val;
                u8 flag;
                u8 pad[3];
                char buf[0x20];
            };
            AppItem item;
            item.flag = 0;
            memcpy(item.buf, reader->cursor, 0x20);
            reader->cursor += 0x20;
            item.id = i;
            ListObj* obj44 = (ListObj*)arg0->f44;
            {
                ListObj* sub = *(ListObj**)((char*)obj44 + 0x14);
                ((void (*)(void*, void*))(*(void***)((char*)sub + 8))[3])(sub, item.buf);
            }
            if (obj44->f0 > obj44->f10) {
                u8 ok = 1;
                for (s32 j = 0; j < obj44->f10; j++) {
                    void* elem = (char*)obj44->f4 + j * 0xC;
#ifdef PORT
                    // The callee returns bool; s32 reads the upper EAX bits as garbage on x86.
                    if (((bool (*)(void*, void*, void*))((void***)obj44->f8)[2])(obj44, &item, elem)) {
#else
                    if (((s32 (*)(void*, void*, void*))((void***)obj44->f8)[2])(obj44, &item, elem) != 0) {
#endif
                        ok = 0;
                        break;
                    }
                }
                if (ok != 0) {
                    char* dst = (char*)obj44->f4 + obj44->f10 * 0xC;
                    *(s32*)(dst + 0) = item.id;
                    *(s32*)(dst + 4) = item.val;
                    *(u8*)(dst + 8) = item.flag;
                    obj44->f10 = obj44->f10 + 1;
                }
            }
        }

        s32 dummy58 = read32(reader);
        (void)dummy58;
        for (s32 i = 0; i < 1; i++) {
            s32 w = read32(reader);
            *(s32*)((char*)arg0 + 0x4C + i * 4) = w;
        }

        s32 cnt34 = read32(reader);
        arg0->arr34 = (Entry**)fn_1_1B8D58(cnt34 * 4);
        arg0->cnt38 = cnt34;
        for (s32 ei = 0; ei < cnt34; ei++) {
            Entry* entry = (Entry*)fn_1_1B8D58(0x7C);
            if (entry != 0) {
                entry->f0 = -1;
                entry->f4 = 0;
                refAdd(entry->f4);
                entry->f28 = lbl_1_data_24810;
                entry->f2C = 0;
                entry->f28 = lbl_1_data_24C0C;
                entry->f30 = 0;
                entry->f34 = lbl_1_data_24810;
                entry->f38 = 0;
                entry->f34 = lbl_1_data_24C0C;
                entry->f3C = 0;
                entry->f44 = 0;
                setW((char*)entry, 0x4C, 0);
                setW((char*)entry, 0x54, 0);
                setW((char*)entry, 0x5C, 0);
                setW((char*)entry, 0x64, 0);
                entry->f68 = -1;
                entry->f6C = -1;
                entry->f70 = -1;
                entry->f74 = -1;
                entry->f78 = 0;
            }
            arg0->arr34[ei] = entry;
            char* name = (char*)entry + 8;
            memcpy(name, reader->cursor, 0x20);
            reader->cursor += 0x20;
            fn_1_1A13F0((char*)entry + 0x28, reader);
            fn_1_1A13F0((char*)entry + 0x34, reader);
            if (strcmp(name, lbl_1_data_24950 + 0x114) == 0) {
                entry->f68 = 0;
            } else if (strcmp(name, lbl_1_data_24950 + 0x120) == 0) {
                entry->f68 = 1;
            } else if (strcmp(name, lbl_1_data_24950 + 0x130) == 0) {
                entry->f68 = 2;
            } else if (strcmp(name, lbl_1_data_24950 + 0x140) == 0) {
                entry->f68 = 3;
            } else if (strcmp(name, lbl_1_data_24950 + 0x150) == 0) {
                entry->f6C = 0;
            } else if (strcmp(name, lbl_1_data_24950 + 0x160) == 0) {
                entry->f6C = 1;
            } else if (strcmp(name, lbl_1_data_24950 + 0x16C) == 0) {
                entry->f6C = 2;
            } else if (strncmp(name, lbl_1_data_24950 + 0x17C, 9) == 0) {
                entry->f70 = fn_1_1D4854(lbl_1_bss_53058, name);
            } else if (strcmp(name, lbl_1_data_24950 + 0x188) == 0) {
                entry->f74 = 0;
            }
            entry->f0 = read32(reader);
            s32 cnt44e = read32(reader);
            entry->f40 = cnt44e;
            fn_1_1AE8B0((s32*)&entry->f44, cnt44e);
            for (s32 si = 0; si < cnt44e; si++) {
                char* sub = *(char**)((char*)entry->f44 + si * 4);
                *(void**)(sub + 0xB8) = fn_1_1B0520(reader);
                memcpy(sub, reader->cursor, 0x44);
                reader->cursor += 0x44;
                memcpy(sub + 0xB0, reader->cursor, 4);
                reader->cursor += 4;
                memcpy(sub + 0xB4, reader->cursor, 4);
                reader->cursor += 4;
                fn_1_1A13F0(sub + 0x44, reader);
                fn_1_1A13F0(sub + 0x50, reader);
                fn_1_1A13F0(sub + 0x5C, reader);
                fn_1_1A13F0(sub + 0x68, reader);
                fn_1_1A13F0(sub + 0x74, reader);
                fn_1_1A13F0(sub + 0x80, reader);
                fn_1_1A13F0(sub + 0x8C, reader);
                fn_1_1A13F0(sub + 0x98, reader);
                fn_1_1A13F0(sub + 0xA4, reader);
                s32 cntC0 = read32(reader);
                *(s32*)(sub + 0xBC) = cntC0;
                fn_1_1AE358((s32*)(sub + 0xC0), cntC0);
                for (s32 k = 0; k < cntC0; k++) {
                    Elem12* elem = *(Elem12**)((char*)*(void**)(sub + 0xC0) + k * 4);
                    s32 flags = read32(reader);
                    if (flags & 1) {
                        char* o = (char*)fn_1_1B8D58(0x5C);
                        if (o != 0) {
                            init5C(o);
                        }
                        elem->a = o;
                        fn_1_1BA378(elem->a, reader);
                    }
                    if (flags & 2) {
                        char* o = (char*)fn_1_1B8D58(0x4C);
                        if (o != 0) {
                            init4C(o);
                        }
                        elem->b = o;
                        fn_1_1B0C40(elem->b, reader);
                    }
                    if (flags & 4) {
                        char* o = (char*)fn_1_1B8D58(0x44);
                        if (o != 0) {
                            init44(o);
                        }
                        elem->c = o;
                        fn_1_1C76D4(elem->c, reader);
                    }
                }
                s32 cntC4 = read32(reader);
                *(s32*)(sub + 0xC4) = cntC4;
                fn_1_1AE204((s32*)(sub + 0xC8), cntC4);
                for (s32 k = 0; k < cntC4; k++) {
                    char* e2 = *(char**)((char*)*(void**)(sub + 0xC8) + k * 4);
                    *(void**)(e2 + 0x7C) = fn_1_1B0520(reader);
                    memcpy(e2 + 0x74, reader->cursor, 8);
                    reader->cursor += 8;
                    s32 flags = read32(reader);
                    if (flags & 1) {
                        *(void**)(e2 + 0x80) = fn_1_1A5F60();
                        fn_1_1BAB9C(*(void**)(e2 + 0x80), reader);
                    }
                    if (flags & 2) {
                        char* o = (char*)fn_1_1B8D58(0x58);
                        if (o != 0) {
                            {

    setP(o, 0, lbl_1_data_24810);
    setW(o, 4, 0);
    setP(o, 0, lbl_1_data_24848);
    setW(o, 8, 0);
    setW(o, 0x18, -1);
    setP(o, 0, lbl_1_data_24BF4);
    setW(o, 0x1C, -0x7BA);
    setF(o, 0x24, lbl_1_rodata_17098);
    setF(o, 0x28, lbl_1_rodata_17098);
    setF(o, 0x2C, lbl_1_rodata_17098);
    setF(o, 0x30, lbl_1_rodata_17098);
    setF(o, 0x34, lbl_1_rodata_17098);
    setF(o, 0x38, lbl_1_rodata_17098);
    setF(o, 0x3C, lbl_1_rodata_17098);
    setF(o, 0x40, lbl_1_rodata_17098);
    setW(o, 0x44, 0);
    setF(o, 0x24, lbl_1_rodata_17098);
    setF(o, 0x28, lbl_1_rodata_17098);
    setF(o, 0x2C, lbl_1_rodata_17098);
    setF(o, 0x30, lbl_1_rodata_17098);
    setF(o, 0x34, lbl_1_rodata_17098);
    setF(o, 0x38, lbl_1_rodata_17098);
    setF(o, 0x3C, lbl_1_rodata_17098);
    setF(o, 0x40, lbl_1_rodata_17098);
    setW(o, 0x1C, -0x7BA);
    *(u8*)(o + 0x48) = 0;
    setP(o, 0, lbl_1_data_24BD8);
    setW(o, 0x4C, -0x7BA);
    setW(o, 0x44, 0);
    setF(o, 0x24, lbl_1_rodata_17098);
    setF(o, 0x28, lbl_1_rodata_17098);
    setF(o, 0x2C, lbl_1_rodata_17098);
    setF(o, 0x30, lbl_1_rodata_17098);
    setF(o, 0x34, lbl_1_rodata_17098);
    setF(o, 0x38, lbl_1_rodata_17098);
    setF(o, 0x3C, lbl_1_rodata_17098);
    setF(o, 0x40, lbl_1_rodata_17098);
    setW(o, 0x1C, -0x7BA);
    *(u8*)(o + 0x48) = 0;
    setW(o, 0x4C, -0x7BA);
    setW(o, 0x54, 0);
                        }
                        }
                        *(void**)(e2 + 0x84) = o;
                        fn_1_1B1594(o, reader);
                    }
                    if (flags & 4) {
                        char* o = (char*)fn_1_1B8D58(0x58);
                        if (o != 0) {
                            init58C(o);
                        }
                        *(void**)(e2 + 0x88) = o;
                        fn_1_1C7978(o, reader);
                        fn_1_1C7ACC(o);
                    }
                    memcpy(e2 + 0x8C, reader->cursor, 4);
                    reader->cursor += 4;
                    if (*(s32*)(e2 + 0x8C) == 1) {
                        s32 w1 = read32(reader);
                        *(u8*)(e2 + 0x90) = (w1 != 0);
                        s32 w2 = read32(reader);
                        *(u8*)(e2 + 0x91) = (w2 != 0);
                    }
                    memcpy(e2 + 0x6C, reader->cursor, 4);
                    reader->cursor += 4;
                    memcpy(e2 + 0x70, reader->cursor, 4);
                    reader->cursor += 4;
                    fn_1_1A13F0(e2 + 0x00, reader);
                    fn_1_1A13F0(e2 + 0x0C, reader);
                    fn_1_1A13F0(e2 + 0x18, reader);
                    fn_1_1A13F0(e2 + 0x24, reader);
                    fn_1_1A13F0(e2 + 0x30, reader);
                    fn_1_1A13F0(e2 + 0x3C, reader);
                    fn_1_1A13F0(e2 + 0x48, reader);
                    fn_1_1A13F0(e2 + 0x54, reader);
                    fn_1_1A13F0(e2 + 0x60, reader);
                }
            }
            s32 cnt40e = read32(reader);
            entry->f48 = cnt40e;
            fn_1_1AE7B0((s32*)&entry->f4C, cnt40e);
            for (s32 k = 0; k < cnt40e; k++) {
                fn_1_1BA378(((void**)entry->f4C)[k], reader);
            }
            s32 cnt50e = read32(reader);
            entry->f50 = cnt50e;
            fn_1_1AE69C((s32*)&entry->f54, cnt50e);
            for (s32 k = 0; k < cnt50e; k++) {
                fn_1_1B0C40(((void**)entry->f54)[k], reader);
            }
            s32 cnt58e = read32(reader);
            entry->f58 = cnt58e;
            fn_1_1AE53C((s32*)&entry->f5C, cnt58e);
            for (s32 k = 0; k < cnt58e; k++) {
                fn_1_1B1714(((void**)entry->f5C)[k], reader);
            }
            s32 cnt60e = read32(reader);
            entry->f60_count = cnt60e;
            fn_1_1AE3F0((s32*)&entry->f64, cnt60e);
            for (s32 k = 0; k < cnt60e; k++) {
                fn_1_1C76D4(((void**)entry->f64)[k], reader);
            }
        }

        arg0->f58 = fn_1_1B8D58(0x100);
        memcpy((char*)arg0 + 0x40, reader->cursor, 4);
        reader->cursor += 4;
        arg0->cnt40 = arg0->cnt40 + 1;
        arg0->arr3C = (void**)fn_1_1B8D58(arg0->cnt40 * 4);
        for (s32 i = 0; i < arg0->cnt40; i++) {
            arg0->arr3C[i] = fn_1_1B9090(reader);
        }
        fn_1_1B98BC(reader);
    }

    void* node = fn_80140864(lbl_1_bss_730->f58);
    *(void**)((char*)node + 8) = arg0;
    *(void**)((char*)node + 0xC) = *(void**)(lbl_1_data_24950 + 0xF8);
    *(void**)((char*)node + 0x10) = *(void**)(lbl_1_data_24950 + 0xFC);
    *(void**)((char*)node + 0x14) = *(void**)(lbl_1_data_24950 + 0x100);
    fn_8014DAD4(arg0->f28, 0xC, node, *(s32*)(lbl_1_data_24950 + 0xF8));

    refRelease(arg0->f00);
    arg0->f00 = (RefObj*)fn_80144628(lbl_1_bss_730->f58);
    RefObj* sp2C = (RefObj*)fn_80143538(lbl_1_bss_730->f58);
    RefObj* sp28 = (RefObj*)fn_80143928(lbl_1_bss_730->f58);
    RefObj* sp24 = (RefObj*)fn_80143C38(lbl_1_bss_730->f58);
    RefObj* sp1C = arg0->f00;
    refAdd(sp1C);
    RefObj* sp18 = sp2C;
    refAdd(sp18);
    RefObj* sp14 = sp28;
    refAdd(sp14);
    RefObj* sp10 = sp24;
    refAdd(sp10);
    fn_1_1A5C84((void**)&sp1C, (void**)&sp18, (void**)&sp14, (void**)&sp10);
    refRelease(sp10);
    refRelease(sp14);
    refRelease(sp18);
    refRelease(sp1C);
    {
        RefObj* spC = arg0->f00;
        refAdd(spC);
        fn_1_1BFBC8(arg0->f04, (void**)&spC);
        refRelease(spC);
    }
    refRelease(sp24);
    refRelease(sp28);
    refRelease(sp2C);
    refRelease((RefObj*)node);
}

extern "C" void fn_1_1A5C84(void** arg0, void** arg1, void** arg2, void** arg3) {
    fn_801483D8(*arg0, *arg1);
    fn_80148368(*arg0, *arg2);
    if (*arg3 != 0) {
        fn_80148448(*arg0, *arg3);
    }
    fn_801484B8(*arg0);
}

extern "C" void* fn_1_1A5CF0(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = lbl_1_data_24BE4;
        refRelease(*(RefObj**)((char*)arg0 + 0x20));
        *(void**)((char*)arg0 + 0x20) = 0;
        ListObj* sub = *(ListObj**)((char*)arg0 + 0x1C);
        if (sub != 0) {
            sub->f8 = lbl_1_data_24BB8;
            sub->f8 = lbl_1_data_24BA8;
            sub->f8 = lbl_1_data_24B9C;
            releaseByKind(sub);
            fn_1_1B8E20(sub);
            *(void**)((char*)arg0 + 0x1C) = 0;
        }
        refRelease(*(RefObj**)((char*)arg0 + 0x20));
        fn_1_1A0468(arg0, 0);
        if (arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}

extern "C" void* fn_1_1A5E58(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = lbl_1_data_24BF4;
        ListObj* sub = *(ListObj**)((char*)arg0 + 0x44);
        if (sub != 0) {
            sub->f8 = lbl_1_data_24BB8;
            sub->f8 = lbl_1_data_24BA8;
            sub->f8 = lbl_1_data_24B9C;
            releaseByKind(sub);
            fn_1_1B8E20(sub);
            *(void**)((char*)arg0 + 0x44) = 0;
        }
        fn_1_1A0468(arg0, 0);
        if (arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
