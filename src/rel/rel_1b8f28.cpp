// REL unit .text 0x1B8F28..0x1B9810:
//   45 tail thunks fn_1_1B8F28..fn_1_1B9088: fn_1_1B8948(arg0 - off)
//     with off = 4 + i*0x14.
//   fn_1_1B9090(arg0): reader building a wrapper {list, -1} (8-byte
//     alloc), list of 0x14-byte entries (vtable chain
//     24B64/24B70/24B80) from the cursor at arg0+0xC; per entry two
//     words (kind pair) then by kind 2 (sp10) 4/0xC(+fn_1_1BB384)/4/
//     alloc-8-word/4/4/4/4/8 bytes; vtable slot 3 of the list called
//     with (list, &pair). Returns the wrapper.
//   fn_1_1B93A4(arg0, arg1): node interpreter (see file body): ctx+4
//     incremented and clamped against *ctx+8, switch on node+4.
//   fn_1_1B9770(arg0, arg1): *arg1 = 0; repeats fn_1_1B93A4 over the
//     list at *arg0 (0x14-byte nodes) with a stack ctx {arg1, -1,
//     arg0+4, flag, *arg0} until it returns 1 and the flag is clear.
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
void fn_1_1B8948(void* a, short arg1);
extern char lbl_1_data_24B64[];
extern char lbl_1_data_24B70[];
extern char lbl_1_data_24B80[];
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
void* memcpy(void* dst, const void* src, int n);
void* fn_1_1B0520(void* a);
void fn_1_1BB384(void* a);
void* fn_1_1A23AC();
u8 fn_1_1B06CC(void* a, void* b);
void fn_1_1B1A94(s32 a);
s32 fn_1_1A0CB8(s32 a, void* b);
void fn_1_1BA114(void* a);
}

extern "C" void fn_1_1B8F28(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x4, arg1);
}
extern "C" void fn_1_1B8F30(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x18, arg1);
}
extern "C" void fn_1_1B8F38(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x2c, arg1);
}
extern "C" void fn_1_1B8F40(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x40, arg1);
}
extern "C" void fn_1_1B8F48(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x54, arg1);
}
extern "C" void fn_1_1B8F50(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x68, arg1);
}
extern "C" void fn_1_1B8F58(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x7c, arg1);
}
extern "C" void fn_1_1B8F60(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x90, arg1);
}
extern "C" void fn_1_1B8F68(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0xa4, arg1);
}
extern "C" void fn_1_1B8F70(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0xb8, arg1);
}
extern "C" void fn_1_1B8F78(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0xcc, arg1);
}
extern "C" void fn_1_1B8F80(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0xe0, arg1);
}
extern "C" void fn_1_1B8F88(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0xf4, arg1);
}
extern "C" void fn_1_1B8F90(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x108, arg1);
}
extern "C" void fn_1_1B8F98(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x11c, arg1);
}
extern "C" void fn_1_1B8FA0(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x130, arg1);
}
extern "C" void fn_1_1B8FA8(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x144, arg1);
}
extern "C" void fn_1_1B8FB0(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x158, arg1);
}
extern "C" void fn_1_1B8FB8(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x16c, arg1);
}
extern "C" void fn_1_1B8FC0(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x180, arg1);
}
extern "C" void fn_1_1B8FC8(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x194, arg1);
}
extern "C" void fn_1_1B8FD0(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x1a8, arg1);
}
extern "C" void fn_1_1B8FD8(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x1bc, arg1);
}
extern "C" void fn_1_1B8FE0(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x1d0, arg1);
}
extern "C" void fn_1_1B8FE8(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x1e4, arg1);
}
extern "C" void fn_1_1B8FF0(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x1f8, arg1);
}
extern "C" void fn_1_1B8FF8(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x20c, arg1);
}
extern "C" void fn_1_1B9000(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x220, arg1);
}
extern "C" void fn_1_1B9008(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x234, arg1);
}
extern "C" void fn_1_1B9010(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x248, arg1);
}
extern "C" void fn_1_1B9018(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x25c, arg1);
}
extern "C" void fn_1_1B9020(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x270, arg1);
}
extern "C" void fn_1_1B9028(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x284, arg1);
}
extern "C" void fn_1_1B9030(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x298, arg1);
}
extern "C" void fn_1_1B9038(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x2ac, arg1);
}
extern "C" void fn_1_1B9040(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x2c0, arg1);
}
extern "C" void fn_1_1B9048(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x2d4, arg1);
}
extern "C" void fn_1_1B9050(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x2e8, arg1);
}
extern "C" void fn_1_1B9058(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x2fc, arg1);
}
extern "C" void fn_1_1B9060(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x310, arg1);
}
extern "C" void fn_1_1B9068(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x324, arg1);
}
extern "C" void fn_1_1B9070(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x338, arg1);
}
extern "C" void fn_1_1B9078(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x34c, arg1);
}
extern "C" void fn_1_1B9080(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x360, arg1);
}
extern "C" void fn_1_1B9088(char* arg0, short arg1) {
    fn_1_1B8948(arg0 - 0x374, arg1);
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

struct Item9090 {
    s32 f0;          // 0x00
    s32 kind;        // 0x04
    char data[0xC];  // 0x08
};

struct Wrap {
    ListObj* f0;  // 0x00
    s32 f4;       // 0x04
};

static inline s32 read32(Reader* r) {
    s32 v;
    memcpy(&v, r->cursor, 4);
    r->cursor += 4;
    return v;
}

extern "C" Wrap* fn_1_1B9090(Reader* arg0) {
    Wrap* wrap = (Wrap*)fn_1_1B8D58(8);
    if (wrap != 0) {
        wrap->f0 = 0;
        wrap->f4 = -1;
    }
    s32 count = read32(arg0);
    if (count > 0) {
        ListObj* list = (ListObj*)fn_1_1B8D58(0x14);
        if (list != 0) {
            list->f8 = lbl_1_data_24B64;
            list->f0 = count;
            list->fC = 1;
            switch (list->fC) {
            case 0: list->f4 = fn_1_1B8D78(count * 0x14); break;
            case 1: list->f4 = fn_1_1B8D58(count * 0x14); break;
            case 2: list->f4 = fn_1_1B8E40(count * 0x14); break;
            }
            list->f8 = lbl_1_data_24B70;
            list->f10 = 0;
            list->f8 = lbl_1_data_24B80;
        }
        wrap->f0 = list;
    }
    for (s32 i = 0; i < count; i++) {
        // one 0x14-byte entry on the stack: the list copies it whole
        Item9090 item;
        item.f0 = -1;
        item.kind = -1;
        memcpy(&item.f0, arg0->cursor, 4);
        arg0->cursor += 4;
        memcpy(&item.kind, arg0->cursor, 4);
        arg0->cursor += 4;
        if ((u32)item.kind <= 0xBU) {
            switch (item.kind) {
            case 0:
                memcpy(item.data, arg0->cursor, 4);
                arg0->cursor += 4;
                break;
            case 1:
                memcpy(item.data, arg0->cursor, 0xC);
                arg0->cursor += 0xC;
                fn_1_1BB384(item.data);
                break;
            case 2:
                memcpy(item.data, arg0->cursor, 4);
                arg0->cursor += 4;
                break;
            case 3:
            case 4: {
                Wrap* w2 = (Wrap*)fn_1_1B8D58(8);
                if (w2 != 0) {
                    w2->f0 = 0;
                    w2->f4 = -1;
                }
                w2->f0 = (ListObj*)fn_1_1B0520(arg0);
                memcpy(&w2->f4, arg0->cursor, 4);
                arg0->cursor += 4;
                *(Wrap**)item.data = w2;
                break;
            }
            case 5:
                memcpy(item.data, arg0->cursor, 4);
                arg0->cursor += 4;
                break;
            case 6:
                memcpy(item.data, arg0->cursor, 4);
                arg0->cursor += 4;
                break;
            case 8:
                memcpy(item.data, arg0->cursor, 4);
                arg0->cursor += 4;
                break;
            case 9:
                memcpy(item.data, arg0->cursor, 4);
                arg0->cursor += 4;
                break;
            case 10:
                memcpy(item.data, arg0->cursor, 8);
                arg0->cursor += 8;
                break;
            case 7:
            case 11:
                break;
            }
            ListObj* list = wrap->f0;
            void** vt = *(void***)((char*)list + 8);
            ((void (*)(ListObj*, Item9090*))vt[3])(list, &item);
        }
    }
    return wrap;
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

struct Node {
    s32 f0;  // 0x00
    s32 f4;  // 0x04 kind
    s32 f8;  // 0x08
    s32 fC;  // 0x0C
    s32 f10; // 0x10
};

struct Ctx {
    s32* f0;      // 0x00 out pair
    s32 f4;       // 0x04 counter
    s32* f8;      // 0x08 counter pointer
    u8 fC;        // 0x0C flag byte
    u8 padD[3];
    void* f10;    // 0x10 container
};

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

extern "C" s32 fn_1_1B93A4(Node* arg0, Ctx* ctx) {
    ctx->f4 = ctx->f4 + 1;
    if (ctx->f4 < *ctx->f8) {
        return 0;
    }
    *ctx->f8 = ctx->f4;
    switch (arg0->f4) {
    case 0:
        *ctx->f8 = ctx->f4 + 1;
        ctx->f0[0] = 1;
        ctx->f0[1] = arg0->f8;
        return 1;
    case 1:
        runFixup((Table*)fn_1_1A23AC(), (s32*)((char*)arg0 + 8));
        return 0;
    case 2:
        *ctx->f8 = arg0->f8;
        ctx->fC = 1;
        return 1;
    case 3: {
        Node* cur = arg0;
        for (;;) {
            Table* table = (Table*)fn_1_1A23AC();
            s32 ok;
            if ((u32)((Node*)cur->f8)->f0 != 0) {
                ok = fn_1_1B06CC((void*)(u32)((Node*)cur->f8)->f0, table);
            } else {
                ok = 1;
            }
            if (ok != 0) {
                break;
            }
            *ctx->f8 = ((Node*)cur->f8)->f4 + *ctx->f8 + 1;
            Table* cont = (Table*)ctx->f10;
            s32 idx = *ctx->f8;
            if (idx >= cont->count) {
                return 1;
            }
            Node* next;
            if ((idx >= 0) && (idx < cont->count)) {
                next = (Node*)((char*)cont->array + idx * 0x14);
            } else {
                next = 0;
            }
            cur = next;
            if ((cur->f4 != 4) || (cur->f0 != arg0->f0)) {
                break;
            }
        }
        if ((cur == arg0) || (((cur->f4 == 4) && (cur->f0 == arg0->f0)) || ((cur->f4 == 5) && (cur->f0 == arg0->f0)))) {
            *ctx->f8 = *ctx->f8 + 1;
        }
        ctx->fC = 1;
        return 1;
    }
    case 4:
        *ctx->f8 = ((Node*)arg0->f8)->f4 + *ctx->f8 + 1;
        ctx->fC = 1;
        return 1;
    case 5:
        *ctx->f8 = arg0->f8 + *ctx->f8 + 1;
        ctx->fC = 1;
        return 1;
    case 6:
        fn_1_1B1A94(arg0->f8);
        return 0;
    case 7:
        return 1;
    case 8:
        fn_1_1A0CB8(arg0->f8, fn_1_1A23AC());
        return 0;
    case 9:
        ctx->f0[0] = 2;
        ctx->f0[1] = arg0->f8;
        return 1;
    case 10:
        fn_1_1BA114((char*)arg0 + 8);
        return 0;
    }
    return 0;
}

struct Holder9770 {
    ListObj* f0;     // 0x00
    s32 f4;          // 0x04
};

extern "C" void fn_1_1B9770(Holder9770* arg0, s32* arg1) {
    Ctx ctx;
    ctx.f0 = arg1;
    ctx.f8 = &arg0->f4;
    ctx.f10 = arg0->f0;
    *arg1 = 0;
    do {
        ctx.f4 = -1;
        ctx.fC = 0;
        ListObj* cont = arg0->f0;
        for (s32 i = 0; i < cont->f10; i++) {
            Node* node = (Node*)((char*)cont->f4 + i * 0x14);
            if (fn_1_1B93A4(node, &ctx) == 1) {
                break;
            }
        }
    } while (ctx.fC != 0);
}
