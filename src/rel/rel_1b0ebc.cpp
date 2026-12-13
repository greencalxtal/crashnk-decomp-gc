// REL unit .text 0x1B0EBC..0x1B1A94 + .ctors (GUI texture cache):
//   fn_1_1B0EBC: creates the 4CBD8 object, a 0x80-pair from
//     fn_800CC6E4 (slots 0x64/0x68/0x6C), names it with the pooled
//     string at lbl_1_data_24E64, slots 0x70/0x7C/0x80/0x74/0x78.
//   fn_1_1B1168: mode switch on (*(lbl_1_bss_28B0)+0x60) selecting a
//     data block (cases 10/2/6); counts via fn_1_13684, builds the
//     0x14 list at lbl_1_bss_4CBC8, per-entry fn_1_136B8 setup.
//   fn_1_1B1420: releases the 4D8 list entries and 4F8/4E8 refs.
//   fn_1_1B1594/fn_1_1B1714: cursor readers (fn_1_1A03F0(self,reader)
//     first; 0x1C-gated +0x20 word; byte flag at +0x48 from the read
//     word == 1); 1594 ends with a fn_1_1BA1BC index at +0x54, 1714
//     copies four words at +0x50..+5C.
//   fn_1_1B18B0: search comparator fn_8003D81C(a, b+4).
//   fn_1_1B18D4: name lookup (strcmp vs pooled name, fn_80077A34
//     search over the 4D8 list with 0x14 stride).
//   fn_1_1B196C: strips .tga/.png suffix, fn_1_135B20 lookup.
//   fn_1_1B1A00: global init (float bounds, __register_global_object
//     for 4E8/4F8); .ctors entry below.
//
// Call arguments checked per call site against retail asm:
// fn_80097A64(pool) and fn_800CC6E4(pool) are single-argument;
// fn_8004679C(alloc); fn_8006BD54(block, header);
// fn_80097578(sp10, spC, 0); fn_1_136B8(block, i, &out, &val);
// fn_1_1A1D54(&buf, val, 0x10); slot calls pass this explicitly.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// scheduling/register allocation differs (W8 rel-gui).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs; // 0x04
};

struct Glob730 {
    u8 pad00[0x58];
    void* f58; // 0x58
};

struct ListObj {
    void* f0;  // 0x00
    void* f4;  // 0x04 array
    void* f8;  // 0x08 vtable
    s32 fC;    // 0x0C kind
    s32 f10;   // 0x10 count
};

struct Glob4C6F0 {
    u8 pad00[0x24C];
    f32 f24C; // 0x24C
    f32 f250; // 0x250
    f32 f254; // 0x254
    u8 pad258[0x4D8 - 0x258];
    ListObj* f4D8; // 0x4D8
    void* f4DC;    // 0x4DC registration node
    u8 pad4E0[8];
    RefObj* f4E8; // 0x4E8
    void* f4EC;   // 0x4EC registration node
    u8 pad4F0[8];
    RefObj* f4F8; // 0x4F8
};

struct Rec {
    u8 pad00[0x1C];
    s32 f1C;   // 0x1C
    s32 f20;   // 0x20
    u8 f24[0x10];  // 0x24
    u8 f34[0x10];  // 0x34
    s32 f44;   // 0x44
    u8 b48;    // 0x48
    u8 pad49[3];
    s32 f4C;   // 0x4C
    s32 f50;   // 0x50
    s32 f54;   // 0x54
    s32 f58;   // 0x58
    s32 f5C;   // 0x5C
};

struct Reader {
    u8 pad00[0x0C];
    char* cursor; // 0x0C
};

struct Sp10Obj {
    u8 pad00[0x28];
    s32 f28; // 0x28
    s32 f2C; // 0x2C
    u8 pad30[0xC];
    s32 f3C; // 0x3C
};

extern "C" {
extern Glob730* lbl_1_bss_730;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_3AEC0;
extern Glob4C6F0 lbl_1_bss_4C6F0;
extern void* lbl_1_bss_4CBC8;
extern RefObj* lbl_1_bss_4CBD8;
extern RefObj* lbl_1_bss_4CBE8;
extern u32 lbl_802333A8;
extern char lbl_1_data_24DA8[];
extern char lbl_1_data_24E64[];
extern char lbl_1_data_24EA0[];
extern char lbl_1_data_24EA8[];
extern char lbl_1_data_24EB0[];
extern char lbl_1_data_24EC0[];
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
void __register_global_object(void* a, void* b, void* c);
void fn_1_40C9C();
void fn_800590E4(void* p);
void* fn_80098284(void* a);
void* fn_80097A64(void* a);
void* fn_800CC6E4(void* a);
void* fn_80046988(s32 size);
void* fn_8004679C(void* mem);
void* fn_800468DC(void* pool, void* name, void** slot);
void fn_8006BD54(void* block, void* header);
void fn_800C85F0(void* a, void** b);
void fn_800CA3B0(void* a);
void fn_80097578(void* a, void* b, s32 c);
s32 fn_1_13684(void* a);
void fn_1_136B8(void* a, s32 i, void** out, char** val);
char* fn_1_1A1D54(char* dst, char* src, u32 max);
void fn_1_1B0EBC();
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
void fn_1_1A03F0(void* self, void* reader);
s32 fn_1_1BA1BC(void* a);
void* memcpy(void* dst, const void* src, int n);
s32 fn_8003D81C(void* a, void* b);
void* fn_80077A34(void* key, void* array, s32 count, s32 stride, void* cmp);
s32 strcmp(const char* a, const char* b);
char* strstr(char* s, const char* needle);
char* strncpy(char* dst, const char* src, u32 n);
s32 fn_1_135B20(void* a, char* b);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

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

static inline void vtCall(void* obj, s32 slot, s32 a) {
    ((void (*)(void*, s32))(*(void***)obj)[slot])(obj, a);
}

extern "C" void fn_1_1B0EBC() {
    {
        void* pool = lbl_1_bss_730->f58;
        refRelease(lbl_1_bss_4CBD8);
        lbl_1_bss_4CBD8 = (RefObj*)fn_80098284(pool);
    }
    RefObj* sp10 = (RefObj*)fn_80097A64(lbl_1_bss_730->f58);
    RefObj* spC = (RefObj*)fn_800CC6E4(lbl_1_bss_730->f58);
    vtCall(spC, 25, 0x80); // slot 0x64
    vtCall(spC, 26, 0x80); // slot 0x68
    vtCall(spC, 27, 7);    // slot 0x6C
    void* strObj;
    {
        if (lbl_802333A8 == 0) {
            void* v = fn_80046988(0x10);
            if (v != 0) {
                v = fn_8004679C(v);
            }
            lbl_802333A8 = (u32)v;
        }
        strObj = fn_800468DC((void*)lbl_802333A8, lbl_1_data_24E64, (void**)&lbl_802333A8);
    }
    fn_800C85F0(spC, &strObj);
    if (strObj != 0) {
        char* hdr = (char*)strObj - 8;
        s32 r = *(s32*)(hdr + 4) - 1;
        *(s32*)(hdr + 4) = r;
        if (r == 0) {
            fn_8006BD54(*(void**)hdr, hdr);
        }
    }
    fn_800CA3B0(spC);
    ((void (*)(void*))(*(void***)spC)[28])(spC); // slot 0x70
    ((Sp10Obj*)sp10)->f2C = 0;
    ((Sp10Obj*)sp10)->f3C = 1;
    fn_80097578(sp10, spC, 0);
    vtCall(sp10, 31, 1); // slot 0x7C
    vtCall(sp10, 32, 1); // slot 0x80
    ((Sp10Obj*)sp10)->f28 = 0;
    vtCall(sp10, 29, 1); // slot 0x74
    vtCall(sp10, 30, 1); // slot 0x78
    ((void (*)(void*, void*))(*(void***)lbl_1_bss_4CBD8)[30])(lbl_1_bss_4CBD8, sp10);
    vtCall(lbl_1_bss_4CBD8, 22, 0); // slot 0x58
    refRelease(spC);
    refRelease(sp10);
}

extern "C" s32 fn_1_1B1168() {
    void* var = 0;
    s32 mode = *(s32*)((char*)lbl_1_bss_28B0 + 0x60);
    switch (mode) {
    case 10:
        var = lbl_1_data_24DA8 + 0xC8;
        break;
    case 2:
        var = lbl_1_data_24DA8 + 0xD8;
        fn_1_1B0EBC();
        break;
    case 6:
        var = lbl_1_data_24DA8 + 0xE8;
        break;
    }
    s32 count = fn_1_13684(var);
    if (count > 0) {
        ListObj* obj = (ListObj*)fn_1_1B8D58(0x14);
        if (obj != 0) {
            obj->f8 = lbl_1_data_24EC0;
            obj->f0 = (void*)count;
            obj->fC = 1;
            switch (obj->fC) {
            case 0:
                obj->f4 = fn_1_1B8D78(count * 0x14);
                break;
            case 1:
                obj->f4 = fn_1_1B8D58(count * 0x14);
                break;
            case 2:
                obj->f4 = fn_1_1B8E40(count * 0x14);
                break;
            }
            obj->f8 = lbl_1_data_24EB0;
            obj->f10 = 0;
        }
        lbl_1_bss_4CBC8 = obj;
    }
    for (s32 i = 0; i < count; i++) {
        RefObj* out = 0;
        char* val = 0;
        fn_1_136B8(var, i, (void**)&out, &val);
        vtCall(out, 31, 1);
        vtCall(out, 32, 1);
        RefObj* tmp = (RefObj*)fn_80098284(lbl_1_bss_730->f58);
        ((void (*)(void*, void*))(*(void***)tmp)[30])(tmp, out);
        vtCall(tmp, 22, 0);
        char namebuf[0x10];
        fn_1_1A1D54(namebuf, val, 0x10);
        ListObj* list = (ListObj*)lbl_1_bss_4CBC8;
        ((void (*)(void*, void**))(*(void***)((char*)list + 8))[3])(list, (void**)&tmp);
    }
    if ((lbl_1_bss_3AEC0 != 0) && (*(void**)((char*)lbl_1_bss_3AEC0 + 0x338) != 0)) {
        void* pool = lbl_1_bss_730->f58;
        refRelease(lbl_1_bss_4CBE8);
        lbl_1_bss_4CBE8 = (RefObj*)fn_80098284(pool);
        void* sub = *(void**)((char*)lbl_1_bss_3AEC0 + 0x338);
        ((void (*)(void*, void*))(*(void***)lbl_1_bss_4CBE8)[30])(lbl_1_bss_4CBE8, *(void**)((char*)sub + 0xC));
        vtCall(lbl_1_bss_4CBE8, 22, 0);
    }
    return 1;
}

extern "C" void fn_1_1B1420() {
    Glob4C6F0* g = &lbl_1_bss_4C6F0;
    ListObj* obj = g->f4D8;
    if (obj != 0) {
        for (s32 i = 0; i < obj->f10; i++) {
            RefObj* e = (RefObj*)*(void**)((char*)obj->f4 + i * 0x14);
            refRelease(e);
        }
        obj = g->f4D8;
        if (obj != 0) {
            obj->f8 = lbl_1_data_24EB0;
            obj->f8 = lbl_1_data_24EC0;
            releaseByKind(obj);
        }
        fn_1_1B8E20(obj);
        g->f4D8 = 0;
    }
    refRelease(g->f4F8);
    g->f4F8 = 0;
    refRelease(g->f4E8);
    g->f4E8 = 0;
}

static inline s32 read32(Reader* r) {
    s32 v;
    memcpy(&v, r->cursor, 4);
    r->cursor += 4;
    return v;
}

extern "C" void fn_1_1B1594(Rec* self, Reader* reader) {
    fn_1_1A03F0(self, reader);
    self->f44 = fn_1_1BA1BC(reader);
    memcpy(self->f24, reader->cursor, 0x10);
    reader->cursor += 0x10;
    memcpy(self->f34, reader->cursor, 0x10);
    reader->cursor += 0x10;
    memcpy(&self->f1C, reader->cursor, 4);
    reader->cursor += 4;
    if (self->f1C != 0) {
        memcpy(&self->f20, reader->cursor, 4);
        reader->cursor += 4;
    } else {
        memcpy(&self->f20, reader->cursor, 4);
        reader->cursor += 4;
    }
    s32 v = read32(reader);
    self->b48 = (v == 1);
    memcpy(&self->f4C, reader->cursor, 4);
    reader->cursor += 4;
    if (self->f4C != 0) {
        memcpy(&self->f50, reader->cursor, 4);
        reader->cursor += 4;
    } else {
        memcpy(&self->f50, reader->cursor, 4);
        reader->cursor += 4;
    }
    self->f54 = fn_1_1BA1BC(reader);
}

extern "C" void fn_1_1B1714(Rec* self, Reader* reader) {
    fn_1_1A03F0(self, reader);
    self->f44 = fn_1_1BA1BC(reader);
    memcpy(self->f24, reader->cursor, 0x10);
    reader->cursor += 0x10;
    memcpy(self->f34, reader->cursor, 0x10);
    reader->cursor += 0x10;
    memcpy(&self->f1C, reader->cursor, 4);
    reader->cursor += 4;
    if (self->f1C != 0) {
        memcpy(&self->f20, reader->cursor, 4);
        reader->cursor += 4;
    } else {
        memcpy(&self->f20, reader->cursor, 4);
        reader->cursor += 4;
    }
    s32 v = read32(reader);
    self->b48 = (v == 1);
    memcpy(&self->f4C, reader->cursor, 4);
    reader->cursor += 4;
    memcpy(&self->f50, reader->cursor, 4);
    reader->cursor += 4;
    memcpy(&self->f54, reader->cursor, 4);
    reader->cursor += 4;
    memcpy(&self->f58, reader->cursor, 4);
    reader->cursor += 4;
    memcpy(&self->f5C, reader->cursor, 4);
    reader->cursor += 4;
}

extern "C" s32 fn_1_1B18B0(void* a, void* b) {
    return fn_8003D81C(a, (char*)b + 4);
}

extern "C" void* fn_1_1B18D4(char* arg0) {
    Glob4C6F0* g = &lbl_1_bss_4C6F0;
    if (strcmp(arg0, lbl_1_data_24E64) == 0) {
        return g->f4E8;
    }
    void* found = 0;
    if (g->f4D8 != 0) {
        found = fn_80077A34(arg0, g->f4D8->f4, g->f4D8->f10, 0x14, (void*)fn_1_1B18B0);
    }
    if (found == 0) {
        return g->f4F8;
    }
    return *(void**)found;
}

extern "C" s32 fn_1_1B196C(char* arg0) {
    if (lbl_1_bss_4CBE8 != 0) {
        char buf[0x64];
        strncpy(buf, arg0, 0x64);
        char* p = strstr(buf, lbl_1_data_24EA0);
        if (p == 0) {
            p = strstr(buf, lbl_1_data_24EA8);
        }
        if (p != 0) {
            *p = 0;
        }
        return fn_1_135B20(*(void**)((char*)lbl_1_bss_3AEC0 + 0x338), buf);
    }
    return 0;
}

extern "C" void fn_1_1B1A00() {
    Glob4C6F0* g = &lbl_1_bss_4C6F0;
    g->f24C = __float_epsilon;
    g->f250 = __float_max;
    g->f254 = __float_min;
    g->f4E8 = 0;
    __register_global_object(&g->f4E8, (void*)fn_1_40C9C, &g->f4DC);
    g->f4F8 = 0;
    __register_global_object(&g->f4F8, (void*)fn_1_40C9C, &g->f4EC);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1B1A00;
#pragma force_active off
