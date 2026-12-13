// REL unit .text 0x1A1D54..0x1A23AC:
//   fn_1_1A1D54(dst, src, max): strcpy when strlen(src) < max, else
//     *dst = 0; returns dst.
//   fn_1_1A1DB8(dst, src, max): strcat when strlen(dst)+strlen(src) <
//     max, else *dst = 0; returns dst.
//   fn_1_1A1E28(arg0): when the global at lbl_1_bss_4C070 exists, runs
//     the two-key entry fixup (mode 1, key1 = global+0x4C, key2 =
//     fn_1_1A2B38 of sprintf("%d", arg0+1)) over its +0x44 table.
//   fn_1_1A1FD8(): two-phase lookup of global+0x4C in the +0x44 table;
//     -1 when missing/flagless, else sscanf(str, "%i") - 1.
//   fn_1_1A2170(arg0, a1, a2, a3): same fixup as fn_1_1A1E28 (key2 from
//     a1+1), then vtable slot +0x60 dispatch on arg0+0x24, falling back
//     to arg0+0x28 and arg0+4 while the byte result is 0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
u32 strlen(const char* s);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
int sprintf(char* buf, const char* fmt, ...);
int sscanf(const char* str, const char* fmt, ...);
s32 fn_1_1A2B38(char* s);
extern char lbl_1_data_24A0C[];
extern char lbl_1_data_24A10[];
}

struct TableEntry {
    s32 id;     // 0x00
    char* str;  // 0x04
    u8 flag;    // 0x08
    u8 pad9[3];
};

struct Table {
    u32 pad0;
    TableEntry* array;  // 0x04
    u8 pad8[8];
    s32 count;          // 0x10
};

struct Global {
    u8 pad0[0x44];
    Table* f44;  // 0x44
    u8 pad48[4];
    s32 f4C;     // 0x4C
};

extern "C" {
extern Global* lbl_1_bss_4C070;
}

static inline void runFixup(Table* table, s32* cmp) {
    u8 found = 0;
    TableEntry* savedEntry = 0;
    s32 hasSaved = 0;
    s32 savedVal = 0;
    s32 hasVal = 0;
    for (s32 i = 0; i < table->count; i++) {
        TableEntry* e = &table->array[i];
        s32 matched = 0;
        if (cmp[0] == 1) {
            if (e->id == cmp[1]) {
                e->str = (char*)cmp[2];
                e->flag = 1;
                found = 1;
                matched = 1;
            }
        } else if (cmp[0] == 0) {
            if (e->id == cmp[1]) {
                savedEntry = e;
                hasSaved = 1;
                if (hasVal != 0) {
                    e->str = (char*)savedVal;
                    e->flag = 1;
                    found = 1;
                    matched = 1;
                }
            }
            if (matched == 0) {
                if (e->id == cmp[2]) {
                    if (e->flag == 0) {
                        matched = 1;
                    } else {
                        hasVal = 1;
                        savedVal = (s32)(u32)e->str;
                        if (hasSaved != 0) {
                            savedEntry->str = (char*)savedVal;
                            savedEntry->flag = 1;
                            found = 1;
                            matched = 1;
                        }
                    }
                }
            }
        }
        if (matched != 0) {
            break;
        }
    }
}

extern "C" char* fn_1_1A1D54(char* dst, char* src, u32 max) {
    if (strlen(src) >= max) {
        *dst = 0;
        return dst;
    }
    return strcpy(dst, src);
}

extern "C" char* fn_1_1A1DB8(char* dst, char* src, u32 max) {
    if (strlen(dst) + strlen(src) >= max) {
        *dst = 0;
        return dst;
    }
    return strcat(dst, src);
}

extern "C" void fn_1_1A1E28(s32 arg0) {
    Global* g = lbl_1_bss_4C070;
    if (g != 0) {
        char buf[16];
        s32 cmp[3];
        cmp[0] = 1;
        cmp[1] = g->f4C;
        sprintf(buf, lbl_1_data_24A0C, arg0 + 1);
        cmp[2] = fn_1_1A2B38(buf);
        runFixup(g->f44, cmp);
    }
}

extern "C" s32 fn_1_1A1FD8() {
    Global* g = lbl_1_bss_4C070;
    if ((g == 0) || (g->f44 == 0)) {
        return -1;
    }
    Table* table = g->f44;
    s32 key = g->f4C;
    u8 flag = 0;
    for (s32 i = 0; i < table->count; i++) {
        if (table->array[i].id == key) {
            flag = table->array[i].flag;
            break;
        }
    }
    if (flag == 0) {
        return -1;
    }
    char* str = 0;
    u8 foundFlag = 0;
    for (s32 i = 0; i < table->count; i++) {
        if (table->array[i].id == key) {
            if (table->array[i].flag != 0) {
                str = table->array[i].str;
                foundFlag = 1;
            }
            break;
        }
    }
    if (foundFlag == 0) {
        return -1;
    }
    s32 v;
    sscanf(str, lbl_1_data_24A10, &v);
    return v - 1;
}

struct DispatchObj {
    u8 pad0[4];
    void* f4;     // 0x04
    u8 pad8[0x1C];
    void* f24;    // 0x24
    void* f28;    // 0x28
};

typedef u8 (*Slot60Fn)(void* self, s32 a, s32 b, s32 c);

static inline u8 callSlot60(void* obj, s32 a, s32 b, s32 c) {
    void** vt = *(void***)obj;
    return ((Slot60Fn)vt[0x60 / 4])(obj, a, b, c);
}

extern "C" void fn_1_1A2170(DispatchObj* arg0, s32 arg1, s32 arg2, s32 arg3) {
    Global* g = lbl_1_bss_4C070;
    if (g != 0) {
        char buf[16];
        s32 cmp[3];
        cmp[0] = 1;
        cmp[1] = g->f4C;
        sprintf(buf, lbl_1_data_24A0C, arg1 + 1);
        cmp[2] = fn_1_1A2B38(buf);
        runFixup(g->f44, cmp);
    }
    if (callSlot60(arg0->f24, arg1, arg2, arg3) == 0) {
        if (callSlot60(arg0->f28, arg1, arg2, arg3) == 0) {
            callSlot60(arg0->f4, arg1, arg2, arg3);
        }
    }
}
