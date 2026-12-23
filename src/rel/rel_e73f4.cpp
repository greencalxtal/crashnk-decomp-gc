// REL unit .text 0xE73F4..0xE775C (HUD: reader of bracketed text sections).
//
// fn_1_E73F4 walks the lines of a text reader (ctx+0x8). A "[type name]" line
// starts an entry (fn_1_E56D0), chosen by a per-kind filter; the following
// lines are key/value pairs fed to the entry's vtable slot 0xC. The table
// lbl_1_data_12B28 maps a name to a row range in the second reader (ctx+0x4).
// Equivalent: the filter switch and the string buffers follow the retail
// stack layout; a NULL entry or strchr miss is handled instead of dereferenced.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Ctx;
struct Entry;
struct Obj;

struct EntryVT {
    u8 pad00[0xC];
    void (*kv)(Entry* self, const char* key, const char* val);  // 0x0C
    void (*setup)(Entry* self, Ctx* ctx);                       // 0x10
};

struct Entry {
    u8 pad00[4];
    const EntryVT* vt;                                         // 0x04
};

struct ObjVT {
    u8 pad00[0x2C];
    void (*slot2c)(Obj* self, void* reader);                   // 0x2C
};

struct Obj {
    const ObjVT* vt;                                           // 0x00
};

struct Ctx {
    u8 pad00[4];
    void* src4;                                                // 0x04
    void* reader;                                              // 0x08
};

struct Range {
    const char* name;                                          // 0x00
    s32 first;                                                 // 0x04
    s32 last;                                                  // 0x08
};

struct Global730 {
    u8 pad00[0xA70];
    s32 a70;                                                   // 0xA70
};

extern "C" {
u32 fn_1_1796E8(void* reader);
s32 fn_1_179734(void* reader);
void fn_1_179630(void* reader, s32 flags);
void fn_1_179B38(void* src, s32 line, s32 column, char* out, s32 size);
Entry* fn_1_E56D0(Ctx* ctx, const char* name);
void fn_1_EA36C(Entry* e, const char* name);
int sscanf(const char* str, const char* fmt, ...);
char* strchr(const char* s, int c);
int strcmp(const char* a, const char* b);
char* strcpy(char* dst, const char* src);
extern char lbl_1_data_13340[];
extern Range lbl_1_data_12B28[0x35];
extern Global730* lbl_1_bss_730;
}

extern "C" s32 fn_1_E73F4(Ctx* c) {
    Entry* cur = 0;
    s32 count = 0;
    char sp8[0x14];
    char sp1C[0x14];
    char sp30[0x14];
    char sp44[0x28];
    char sp6C[0x40];
    char spAC[0x40];
    char spEC[0x28];

    if (c->reader == 0) {
        return 0;
    }
    if (fn_1_1796E8(c->reader) < 1 || fn_1_179734(c->reader) != 2) {
        void* r = c->reader;
        fn_1_179630(r, -1);
        Obj* x = *(Obj**)r;
        x->vt->slot2c(x, r);
        c->reader = 0;
        return 0;
    }

    for (s32 line = 0; line < (s32)fn_1_1796E8(c->reader); line++) {
        fn_1_179B38(c->reader, line, 0, sp30, 0x14);
        if (sp30[0] != '[') {
            if (cur != 0) {
                fn_1_179B38(c->reader, line, 1, spEC, 0x28);
                cur->vt->kv(cur, sp30, spEC);
            }
            continue;
        }

        fn_1_179B38(c->reader, line, 1, sp1C, 0x14);
        if (sscanf(sp1C, lbl_1_data_13340, spAC, sp6C) == 2) {
            // spAC holds the type field; keep only the kinds this context takes.
            char want;
            switch (lbl_1_bss_730->a70) {
            case 0: want = 'e'; break;
            case 1: want = 'f'; break;
            case 2: want = 'g'; break;
            case 3: want = 'i'; break;
            case 4: want = 'd'; break;
            case 5: want = 's'; break;
            default: continue;
            }
            if (strchr(spAC, want) == 0) {
                continue;
            }
        } else {
            strcpy(sp6C, sp1C);
        }

        cur = fn_1_E56D0(c, sp6C);
        if (cur == 0) {
            continue;
        }
        count += 1;
        char* close = strchr(sp30, ']');
        if (close != 0) {
            *close = 0;
        }
        fn_1_EA36C(cur, sp30 + 1);
        cur->vt->setup(cur, c);

        if (c->src4 == 0) {
            continue;
        }
        s32 ti = 0;
        for (; ti < 0x35; ti++) {
            if (lbl_1_data_12B28[ti].name != 0 && strcmp(lbl_1_data_12B28[ti].name, sp6C) == 0) {
                break;
            }
        }
        if (ti >= 0x35) {
            continue;
        }
        s32 first = lbl_1_data_12B28[ti].first;
        if (first == -1) {
            continue;
        }
        for (s32 row = first; row <= lbl_1_data_12B28[ti].last; row++) {
            fn_1_179B38(c->src4, row, 0, sp8, 0x14);
            fn_1_179B38(c->src4, row, 1, sp44, 0x28);
            cur->vt->kv(cur, sp8, sp44);
        }
    }
    return count;
}
