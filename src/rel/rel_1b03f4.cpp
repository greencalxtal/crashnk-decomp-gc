// REL unit .text 0x1B03F4..0x1B0D50:
//   fn_1_1B03F4(idx): lbl_1_bss_4C6B0[idx] = 0.001f * (float)delta
//     (delta from *(*lbl_1_bss_84C0+8)+0xC) for 0 <= idx < 0x10.
//   fn_1_1B045C(idx): lbl_1_bss_4C6B0[idx] = -1.0f, same range check.
//   fn_1_1B0488(idx, f): 0 out of range or entry == rodata float;
//     else (f + entry == delta).
//   fn_1_1B0520(arg0): reader creating a 0x14 list (vtables
//     2481C/24828/24838) of 0x14-byte entries; per entry two words,
//     kind 0 copies 0x10 bytes + fn_1_1BB384, else 4 bytes; vtable
//     slot 3 (+0xC) called with (list, &kindword). Returns list/null.
//   fn_1_1B06CC(arg0, arg1): byte-stack evaluator. Stack buffer
//     {0x20, alloc kind 2, vt, kind 2, top=-1} on the stack; for each
//     0x14 entry of arg0 (kind at +0): kind 1 pops two bytes and
//     pushes AND/OR by entry+4 mode (0: and, 1: or); kind 0 runs the
//     two-key fixup scan over arg1's 0xC entries (mode/key words at
//     entry+4) and pushes the found byte when the saved flag is set.
//     Finally pops the result (0 when empty), runs the buffer
//     destructor chain (vtables 24D90/24D9C then kind release),
//     returns it. Pop bytes default to 0 when the stack is empty
//     (retail keeps register leftovers there).
//   fn_1_1B0C08(a, b): memcmp(a, b, 1) == 0.
//   fn_1_1B0C40(arg0, arg1): fn_1_1A03F0(arg0, arg1), timer index
//     fn_1_1BA1BC(arg1) at +0x44, then 0x10/0x10/4/4/4-byte field
//     copies from the cursor and the ==1 byte flag at +0x48.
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
typedef float f32;

extern "C" {
extern f32 lbl_1_bss_4C6B0[];
extern f32 lbl_1_rodata_170E0;
extern void* lbl_1_bss_84C0;
extern char lbl_1_data_2481C[];
extern char lbl_1_data_24828[];
extern char lbl_1_data_24838[];
extern char lbl_1_data_24D90[];
extern char lbl_1_data_24D9C[];
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
void* memcpy(void* dst, const void* src, int n);
int memcmp(const void* a, const void* b, int n);
void fn_1_1BB384(void* a, void* b);
void fn_1_1A03F0(void* a, void* b);
s32 fn_1_1BA1BC(void* a);
}

static inline f32 deltaFloat() {
    return 0.001f * (f32)*(s32*)((char*)*(void***)((char*)lbl_1_bss_84C0 + 8) + 0xC);
}

extern "C" void fn_1_1B03F4(s32 arg0) {
    if ((arg0 >= 0) && ((u32)arg0 < 0x10U)) {
        lbl_1_bss_4C6B0[arg0] = deltaFloat();
    }
}

extern "C" void fn_1_1B045C(s32 arg0) {
    if ((arg0 >= 0) && ((u32)arg0 < 0x10U)) {
        lbl_1_bss_4C6B0[arg0] = -1.0f;
    }
}

extern "C" s32 fn_1_1B0488(s32 arg0, f32 farg0) {
    if ((arg0 < 0) || ((u32)arg0 >= 0x10U)) {
        return 0;
    }
    f32 t = lbl_1_bss_4C6B0[arg0];
    if (t == lbl_1_rodata_170E0) {
        return 0;
    }
    return (farg0 + t) == deltaFloat();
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

#pragma dont_inline on
static void* allocByKind(s32 kind, s32 size) {
    void* p = 0;
    switch (kind) {
    case 0: p = fn_1_1B8D78(size); break;
    case 1: p = fn_1_1B8D58(size); break;
    case 2: p = fn_1_1B8E40(size); break;
    }
    return p;
}

static void releaseByKind(s32 kind, void* p) {
    switch (kind) {
    case 0: fn_1_1B8DCC(p); break;
    case 1: fn_1_1B8E20(p); break;
    case 2: fn_1_1B8EB8(p); break;
    }
}
#pragma dont_inline reset

extern "C" ListObj* fn_1_1B0520(Reader* arg0) {
    ListObj* result = 0;
    s32 count = read32(arg0);
    if (count > 0) {
        ListObj* obj = (ListObj*)fn_1_1B8D58(0x14);
        if (obj != 0) {
            obj->f8 = lbl_1_data_2481C;
            obj->f0 = count;
            obj->fC = 1;
            switch (obj->fC) {
            case 0: obj->f4 = fn_1_1B8D78(count * 0x14); break;
            case 1: obj->f4 = fn_1_1B8D58(count * 0x14); break;
            case 2: obj->f4 = fn_1_1B8E40(count * 0x14); break;
            }
            obj->f8 = lbl_1_data_24828;
            obj->f10 = 0;
            obj->f8 = lbl_1_data_24838;
        }
        result = obj;
    }
    for (s32 i = 0; i < count; i++) {
        s32 kind = -1;
        kind = read32(arg0);
        char buf[0x10];
        if (kind == 0) {
            char* cur = arg0->cursor;
            memcpy(buf, cur, 0x10);
            arg0->cursor += 0x10;
            fn_1_1BB384(buf, cur);
        } else {
            memcpy(buf, arg0->cursor, 4);
            arg0->cursor += 4;
        }
        void** vt = *(void***)((char*)result + 8);
        ((void (*)(ListObj*, s32*))vt[3])(result, &kind);
    }
    return result;
}

struct ByteBuf {
    s32 size;      // 0x00
    u8* ptr;       // 0x04
    void* vt;      // 0x08
    s32 kind;      // 0x0C
    s32 top;       // 0x10
};

#pragma dont_inline on
static u8 popByte(ByteBuf* b, u8* leftover) {
    // Retail keeps the target register unchanged when the stack is
    // empty/out of range, so the previous pop result (or the
    // caller's leftover register byte) is returned.
    s32 top = b->top;
    if ((top >= 0) && (top < b->size)) {
        *leftover = b->ptr[top];
        b->top = top - 1;
    }
    return *leftover;
}

static void pushByte(ByteBuf* b, u8 v) {
    s32 top = b->top;
    if ((top >= -1) && (top < b->size - 1)) {
        b->top = top + 1;
        b->ptr[b->top] = v;
    }
}
#pragma dont_inline reset

struct EvalEntry {
    s32 f0;   // 0x00 kind
    s32 f4;   // 0x04 mode3
    s32 f8;   // 0x08 mode2
    s32 fC;   // 0x0C keyA
    s32 f10;  // 0x10 keyB
};

struct EvalList {
    s32 f0;            // 0x00 capacity
    EvalEntry* array;  // 0x04 (0x14 stride)
    u8 pad8[8];
    s32 count;         // 0x10
};

struct FixEntry {
    s32 id;   // 0x00
    s32 val;  // 0x04
    u8 flag;  // 0x08
    u8 pad9[3];
};

struct FixList {
    s32 f0;           // 0x00
    FixEntry* array;  // 0x04
    u8 pad8[8];
    s32 count;        // 0x10
};

struct KeyObj {
    FixList* f0;  // 0x00
};

extern "C" u8 fn_1_1B06CC(EvalList* arg0, FixList* arg1) {
    ByteBuf buf;
    buf.size = 0x20;
    buf.ptr = (u8*)allocByKind(2, 0x20);
    buf.vt = lbl_1_data_24D90;
    buf.kind = 2;
    buf.top = -1;
    u8 v31 = 0;
    u8 v30 = 0;
    for (s32 i = 0; i < arg0->count; i++) {
        EvalEntry* e = &arg0->array[i];
        if (e->f0 == 1) {
            popByte(&buf, &v31);
            popByte(&buf, &v30);
            u8 res = 0;
            if (e->f4 == 0) {
                if ((v30 != 0) && (v31 != 0)) {
                    res = 1;
                }
            } else if (e->f4 == 1) {
                if ((v30 != 0) || (v31 != 0)) {
                    res = 1;
                }
            }
            pushByte(&buf, res);
        } else if (e->f0 == 0) {
            u8 found = 0;
            s32 savedVal = 0;
            u8 hasVal = 0;
            FixList* fl = arg1;
            for (s32 j = 0; j < fl->count; j++) {
                FixEntry* fe = &fl->array[j];
                s32 matched = 0;
                if (e->f8 == 1) {
                    if (fe->id == e->fC) {
                        if (fe->flag != 0) {
                            hasVal = 1;
                            if (e->f4 == 0) {
                                found = (fe->val == e->f10);
                            } else if (e->f4 == 1) {
                                found = (fe->val != e->f10);
                            }
                        } else {
                            found = 0;
                        }
                        matched = 1;
                    }
                } else if (e->f8 == 0) {
                    if ((fe->id == e->fC) || (fe->id == e->f10)) {
                        if (fe->flag != 0) {
                            if (hasVal != 0) {
                                if (e->f4 == 0) {
                                    found = (fe->val == savedVal);
                                } else if (e->f4 == 1) {
                                    found = (fe->val != savedVal);
                                }
                                matched = 1;
                            } else {
                                hasVal = 1;
                                savedVal = fe->val;
                            }
                        } else {
                            found = 0;
                            matched = 1;
                        }
                    }
                }
                if (matched != 0) {
                    break;
                }
            }
            if (hasVal != 0) {
                pushByte(&buf, found);
            }
        }
    }
    u8 result = 0;
    s32 top = buf.top;
    s32 foundTop = 0;
    if ((top >= 0) && (top < buf.size)) {
        result = buf.ptr[top];
        buf.top = top - 1;
        foundTop = 1;
    }
    buf.vt = lbl_1_data_24D90;
    buf.vt = lbl_1_data_24D9C;
    if (buf.ptr != 0) {
        releaseByKind(buf.kind, buf.ptr);
        buf.ptr = 0;
    }
    buf.size = 0;
    if (foundTop == 0) {
        return 0;
    }
    return result;
}

extern "C" s32 fn_1_1B0C08(void* unused, void* arg1, void* arg2) {
    (void)unused;
    return memcmp(arg1, arg2, 1) == 0;
}

struct Rec {
    u8 pad0[0x1C];
    s32 f1C;     // 0x1C
    u32 f20;     // 0x20
    u8 pad24[0x20];
    s32 f44;     // 0x44
    u8 b48;      // 0x48
};

extern "C" void fn_1_1B0C40(Rec* arg0, Reader* arg1) {
    fn_1_1A03F0(arg0, arg1);
    arg0->f44 = fn_1_1BA1BC(arg1);
    memcpy((char*)arg0 + 0x24, arg1->cursor, 0x10);
    arg1->cursor += 0x10;
    memcpy((char*)arg0 + 0x34, arg1->cursor, 0x10);
    arg1->cursor += 0x10;
    memcpy((char*)arg0 + 0x1C, arg1->cursor, 4);
    arg1->cursor += 4;
    if (arg0->f1C != 0) {
        memcpy((char*)arg0 + 0x20, arg1->cursor, 4);
        arg1->cursor += 4;
    } else {
        memcpy((char*)arg0 + 0x20, arg1->cursor, 4);
        arg1->cursor += 4;
    }
    s32 v = read32(arg1);
    arg0->b48 = (v == 1);
}
