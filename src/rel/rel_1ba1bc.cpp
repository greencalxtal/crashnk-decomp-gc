// REL unit .text 0x1BA1BC..0x1BB04C:
//   fn_1_1BA1BC(arg0): reader creating a 0x14 list (vtables
//     24B9C/24BA8/24BB8, entries of 8 bytes); per entry a kind word
//     (0: value word through fn_1_1BB134, 1: raw word) then vtable
//     slot 3 (+0xC) with (list, &kindword). Returns list or null.
//   fn_1_1BA378(arg0, arg1): fn_1_1A03F0(arg0, arg1), the same list
//     stored at arg0+0x58, then field copies 0x10/8/4/4/4(+4)/4(+4)
//     from the cursor into arg0+0x1C..0x4C (the +0x20/+0x4C copies
//     are duplicated in both branches in retail).
//   fn_1_1BA674(arg0, arg1): tag expansion. Kind 0 uses arg0->f4 as
//     the source string; kind 1 looks arg0->f4 up in the
//     fn_1_1A23AC() table (null table returns 1, missing/flagnull
//     falls through returning 0). Copies the string, replaces each
//     <tag> with its table lookup (fn_1_1BB3CC + flag test) and
//     appends literal runs through fn_1_1A1DB8 into a 0x200 buffer,
//     then appends the result to arg1's buffer {buf, used, cap} via
//     fn_1_1A1D54. Returns 0.
//   fn_1_1BAB18(arg0, arg1): builds the out buffer fn_1_1B8E40(arg1)
//     and runs fn_1_1BA674 over arg0's 8-byte entries until one
//     returns 1. Returns the buffer.
//   fn_1_1BAB9C(arg0, arg1): fn_1_1BA378(arg0, arg1) then four
//     conditional 4-byte field copies at +0x64/+0x5C/+0x74/+0x6C
//     groups (both branches copy in retail).
//   fn_1_1BAD6C(arg0): reads count + size word into the global at
//     lbl_1_bss_4DB10 (size at +0x4E4), creates the list at +0x4DC
//     (vtables 254F4/254E4, 4-byte entries) and fills it via slot 3;
//     when the size word is nonzero allocates that many bytes into
//     +0x4E0 and copies them from the cursor. Returns 1.
//   fn_1_1BAF04(arg0, arg1): append-if-absent 4-byte element array.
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
extern char lbl_1_data_24B9C[];
extern char lbl_1_data_24BA8[];
extern char lbl_1_data_24BB8[];
extern char lbl_1_data_254E4[];
extern char lbl_1_data_254F4[];
extern u8 lbl_1_bss_4DB10[];
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
void fn_1_1B8EB8(void* p);
void* memcpy(void* dst, const void* src, int n);
u32 strlen(const char* s);
char* fn_1_1A1D54(char* dst, char* src, u32 max);
char* fn_1_1A1DB8(char* dst, char* src, u32 max);
void* fn_1_1A23AC();
s32 fn_1_1BB134(s32 arg);
s32 fn_1_1BB3CC(void* holder, const char* name);
void fn_1_1A03F0(void* a, void* b);
}

struct Reader {
    u8 pad0[0xC];
    char* cursor;  // 0x0C
};

struct ListObj {
    s32 f0;     // 0x00
    void* f4;   // 0x04
    void* f8;   // 0x08
    s32 fC;     // 0x0C
    s32 f10;    // 0x10
};

static inline s32 read32(Reader* r) {
    s32 v;
    memcpy(&v, r->cursor, 4);
    r->cursor += 4;
    return v;
}

static inline ListObj* makeList(s32 count, char* vt1, char* vt2, char* vt3, s32 stride) {
    ListObj* obj = (ListObj*)fn_1_1B8D58(0x14);
    if (obj != 0) {
        obj->f8 = vt1;
        obj->f0 = count;
        obj->fC = 1;
        switch (obj->fC) {
        case 0: obj->f4 = fn_1_1B8D78(count * stride); break;
        case 1: obj->f4 = fn_1_1B8D58(count * stride); break;
        case 2: obj->f4 = fn_1_1B8E40(count * stride); break;
        }
        obj->f8 = vt2;
        obj->f10 = 0;
        obj->f8 = vt3;
    }
    return obj;
}

// The list append copies the two adjacent words {kind, val}; keep
// them in one struct so the compiler cannot separate them.
struct Tag {
    s32 kind;
    s32 val;
};

static inline void callSlot3(ListObj* list, Tag* tag) {
    void** vt = *(void***)((char*)list + 8);
    ((void (*)(ListObj*, Tag*))vt[3])(list, tag);
}

extern "C" ListObj* fn_1_1BA1BC(Reader* arg0) {
    ListObj* result = 0;
    s32 count = read32(arg0);
    if (count > 0) {
        result = makeList(count, lbl_1_data_24B9C, lbl_1_data_24BA8, lbl_1_data_24BB8, 8);
    }
    for (s32 i = 0; i < count; i++) {
        Tag tag;
        tag.kind = -1;
        tag.val = -1;
        tag.kind = read32(arg0);
        switch (tag.kind) {
        case 1:
            tag.val = read32(arg0);
            break;
        case 0:
            tag.val = fn_1_1BB134(read32(arg0));
            break;
        }
        callSlot3(result, &tag);
    }
    return result;
}

extern "C" void fn_1_1BA378(char* arg0, Reader* arg1) {
    fn_1_1A03F0(arg0, arg1);
    ListObj* list = 0;
    s32 count = read32(arg1);
    if (count > 0) {
        list = makeList(count, lbl_1_data_24B9C, lbl_1_data_24BA8, lbl_1_data_24BB8, 8);
    }
    for (s32 i = 0; i < count; i++) {
        Tag tag;
        tag.kind = -1;
        tag.val = -1;
        tag.kind = read32(arg1);
        switch (tag.kind) {
        case 1:
            tag.val = read32(arg1);
            break;
        case 0:
            tag.val = fn_1_1BB134(read32(arg1));
            break;
        }
        callSlot3(list, &tag);
    }
    *(ListObj**)(arg0 + 0x58) = list;
    memcpy(arg0 + 0x1C, arg1->cursor, 0x10);
    arg1->cursor += 0x10;
    memcpy(arg0 + 0x2C, arg1->cursor, 8);
    arg1->cursor += 8;
    memcpy(arg0 + 0x40, arg1->cursor, 4);
    arg1->cursor += 4;
    memcpy(arg0 + 0x44, arg1->cursor, 4);
    arg1->cursor += 4;
    memcpy(arg0 + 0x50, arg1->cursor, 4);
    arg1->cursor += 4;
    if (*(s32*)(arg0 + 0x50) != 0) {
        memcpy(arg0 + 0x54, arg1->cursor, 4);
        arg1->cursor += 4;
    } else {
        memcpy(arg0 + 0x54, arg1->cursor, 4);
        arg1->cursor += 4;
    }
    memcpy(arg0 + 0x48, arg1->cursor, 4);
    arg1->cursor += 4;
    if (*(s32*)(arg0 + 0x48) != 0) {
        memcpy(arg0 + 0x4C, arg1->cursor, 4);
        arg1->cursor += 4;
        return;
    }
    memcpy(arg0 + 0x4C, arg1->cursor, 4);
    arg1->cursor += 4;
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

struct OutBuf {
    char* buf;  // 0x00
    s32 used;   // 0x04
    s32 cap;    // 0x08
};

struct TagArg {
    s32 kind;       // 0x00
    char* str;      // 0x04
    u8 pad8[0xC];
};

static s32 expandTags(char* src, OutBuf* out) {
    char* dst = (char*)fn_1_1B8E40(0x200);
    u32 len = strlen(src) + 1;
    char* copy = (char*)fn_1_1B8E40(len);
    fn_1_1A1D54(copy, src, len);
    dst[0] = 0;
    char* cur = copy;
    while (*cur != 0) {
        if (*cur == '<') {
            char* p = cur;
            while (*p != 0) {
                char nxt = p[1];
                p++;
                if (nxt == '>') {
                    break;
                }
            }
            char saved = *p;
            *p = 0;
            Table* table = (Table*)fn_1_1A23AC();
            s32 idx = fn_1_1BB3CC(table, cur + 1);
            char* str = 0;
            for (s32 i = 0; i < table->count; i++) {
                if (table->array[i].id == idx) {
                    if (table->array[i].flag != 0) {
                        str = table->array[i].str;
                    }
                    break;
                }
            }
            fn_1_1A1DB8(dst, str, 0x200);
            *p = saved;
            p++;
            cur = p;
        } else {
            char* p = cur;
            while (*p != 0) {
                char nxt = p[1];
                p++;
                if (nxt == '<') {
                    break;
                }
            }
            char saved = *p;
            *p = 0;
            fn_1_1A1DB8(dst, cur, 0x200);
            *p = saved;
            cur = p;
        }
    }
    fn_1_1B8EB8(copy);
    fn_1_1A1D54(out->buf + out->used, dst, out->cap - out->used);
    out->used = out->used + strlen(dst);
    fn_1_1B8EB8(dst);
    return 0;
}

extern "C" s32 fn_1_1BA674(TagArg* arg0, OutBuf* arg1) {
    switch (arg0->kind) {
    case 0:
        return expandTags(arg0->str, arg1);
    case 1: {
        Table* table = (Table*)fn_1_1A23AC();
        if (table == 0) {
            return 1;
        }
        char* str = 0;
        s32 found = 0;
        for (s32 i = 0; i < table->count; i++) {
            s32 id = (s32)(u32)arg0->str;
            if (table->array[i].id == id) {
                if (table->array[i].flag != 0) {
                    str = table->array[i].str;
                    found = 1;
                }
                break;
            }
        }
        if (found == 0) {
            return 0;
        }
        if (str != 0) {
            return expandTags(str, arg1);
        }
        return 0;
    }
    }
    return 0;
}

extern "C" u8* fn_1_1BAB18(ListObj* arg0, s32 arg1) {
    u8* buf = (u8*)fn_1_1B8E40(arg1);
    OutBuf out;
    out.buf = (char*)buf;
    out.used = 0;
    out.cap = arg1;
    for (s32 i = 0; i < arg0->f10; i++) {
        TagArg* e = (TagArg*)((char*)arg0->f4 + i * 8);
        if (fn_1_1BA674(e, &out) == 1) {
            break;
        }
    }
    return buf;
}

extern "C" void fn_1_1BAB9C(char* arg0, Reader* arg1) {
    fn_1_1BA378(arg0, arg1);
    memcpy(arg0 + 0x64, arg1->cursor, 4);
    arg1->cursor += 4;
    if (*(s32*)(arg0 + 0x64) != 0) {
        memcpy(arg0 + 0x68, arg1->cursor, 4);
        arg1->cursor += 4;
    } else {
        memcpy(arg0 + 0x68, arg1->cursor, 4);
        arg1->cursor += 4;
    }
    memcpy(arg0 + 0x5C, arg1->cursor, 4);
    arg1->cursor += 4;
    if (*(s32*)(arg0 + 0x5C) != 0) {
        memcpy(arg0 + 0x60, arg1->cursor, 4);
        arg1->cursor += 4;
    } else {
        memcpy(arg0 + 0x60, arg1->cursor, 4);
        arg1->cursor += 4;
    }
    memcpy(arg0 + 0x74, arg1->cursor, 4);
    arg1->cursor += 4;
    if (*(s32*)(arg0 + 0x74) != 0) {
        memcpy(arg0 + 0x78, arg1->cursor, 4);
        arg1->cursor += 4;
    } else {
        memcpy(arg0 + 0x78, arg1->cursor, 4);
        arg1->cursor += 4;
    }
    memcpy(arg0 + 0x6C, arg1->cursor, 4);
    arg1->cursor += 4;
    if (*(s32*)(arg0 + 0x6C) != 0) {
        memcpy(arg0 + 0x70, arg1->cursor, 4);
        arg1->cursor += 4;
        return;
    }
    memcpy(arg0 + 0x70, arg1->cursor, 4);
    arg1->cursor += 4;
}

extern "C" s32 fn_1_1BAD6C(Reader* arg0) {
    s32 count = read32(arg0);
    memcpy(lbl_1_bss_4DB10 + 0x4E4, arg0->cursor, 4);
    arg0->cursor += 4;
    ListObj* list = 0;
    if (count > 0) {
        list = (ListObj*)fn_1_1B8D58(0x14);
        if (list != 0) {
            list->f8 = lbl_1_data_254F4;
            list->f0 = count;
            list->fC = 1;
            switch (list->fC) {
            case 0: list->f4 = fn_1_1B8D78(count * 4); break;
            case 1: list->f4 = fn_1_1B8D58(count * 4); break;
            case 2: list->f4 = fn_1_1B8E40(count * 4); break;
            }
            list->f8 = lbl_1_data_254E4;
            list->f10 = 0;
        }
        *(ListObj**)(lbl_1_bss_4DB10 + 0x4DC) = list;
    }
    for (s32 i = 0; i < count; i++) {
        s32 v = read32(arg0);
        ListObj* l = *(ListObj**)(lbl_1_bss_4DB10 + 0x4DC);
        void** vt = *(void***)((char*)l + 8);
        ((void (*)(ListObj*, s32*))vt[3])(l, &v);
    }
    s32 sizeWord = *(s32*)(lbl_1_bss_4DB10 + 0x4E4);
    if (sizeWord == 0) {
        return 1;
    }
    void* buf = fn_1_1B8D58(sizeWord);
    *(void**)(lbl_1_bss_4DB10 + 0x4E0) = buf;
    memcpy(buf, arg0->cursor, sizeWord);
    arg0->cursor += sizeWord;
    return 1;
}

struct Self4 {
    s32 f0;     // 0x00 capacity
    u32* f4;    // 0x04 array
    void** f8;  // 0x08 vtable holder
    s32 fC;     // 0x0C
    s32 f10;    // 0x10 count
};

extern "C" s32 fn_1_1BAF04(Self4* arg0, u32* arg1) {
    if (arg1 == 0) {
        return 0;
    }
    if (arg0->f0 <= arg0->f10) {
        return 0;
    }
    void** vt = arg0->f8;
    s32 ok = 1;
    for (s32 i = 0; i < arg0->f10; i++) {
        if (((int (*)(Self4*, u32*, u32*))vt[2])(arg0, arg1, arg0->f4 + i) != 0) {
            ok = 0;
            break;
        }
    }
    if (ok == 0) {
        return 0;
    }
    arg0->f4[arg0->f10] = *arg1;
    arg0->f10 = arg0->f10 + 1;
    return 1;
}
