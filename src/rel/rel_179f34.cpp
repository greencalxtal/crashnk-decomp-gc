// REL unit .text 0x179F34..0x17A62C: table helpers over the inner
// table at arg0+4 (magic word at header+0 validated against
// lbl_1_data_1E2C0, width at header+8, cell words at inner+0x10):
//   fn_1_179F34/FEC/A090 return whether cell[row,col]'s type byte
//     (low byte of the packed cell) is in {1,2,3} / is 4 / is 5.
//   fn_1_17A134 initializes a table object from an inner header.
//   fn_1_17A188 frees the buffer at +4 through the owner at +0
//     (slot 0x2C) and calls fn_80006E00 when its short flag is > 0.
//   fn_1_17A1EC/17A290 hash lookups (fn_1_1416E4 hash, fn_1_17A348
//     bucket index) over the 12-byte entries at +0x10; the latter
//     bounds-checks the found value against +8.
//   fn_1_17A348 is the name hash (fold bytes >= 0x60 by -0x28).
//   fn_1_17A394 expands src[0..len) into dst[0..0x80) through the
//     byte table at lbl_1_rodata_16EE8, then recombines pairs.
//   fn_1_17A4CC instantiates a 0x2C-byte object with deep-string
//     members at +8/+0xC/+0x28 (vtable chain walk-down teardown).
//
// EQUIVALENT: same loads, calls and stores; GC/2.7 scheduling and
// register choices differ in the bit loops and hash walks.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(void* block, void* header);
extern "C" void* memset(void* dst, int val, u32 n);
extern "C" void* memcpy(void* dst, const void* src, u32 n);
extern "C" s32 strlen(const u8* s);

struct RefObj {
    void* vtable;
    u32 refs;
};

struct StrDeep {
    char* p;
    void release() {
        if (p != 0) {
            char* h = p - 8;
            u32 n = *(u32*)(p - 4) - 1;
            *(u32*)(h + 4) = n;
            if (n == 0)
                fn_8006BD54(*(void**)h, (void*)h);
        }
    }
};

struct Header {
    u32 magic;        // +0x00
    u32 pad04;        // +0x04
    u32 width;        // +0x08
};

struct Inner {
    u8 pad00[0x0C];
    Header* header;   // +0x0C
    u32* items;       // +0x10
    char* values;     // +0x14
};

struct CellObj {
    u8 pad00[4];
    Inner* inner;     // +0x04
};

struct CellBits {
    u32 off : 24;
    u32 type : 8;
};

extern u32 lbl_1_data_1E2C0;

static inline int cellType(CellObj* obj, s32 row, s32 col) {
    Inner* inner = obj->inner;
    if (inner == 0 || lbl_1_data_1E2C0 != inner->header->magic) {
        return -1;
    }
    if ((u32)col >= inner->header->width) {
        return -1;
    }
    u32 cellWord = inner->items[col + row * inner->header->width];
    CellBits cell = *(CellBits*)&cellWord;
    CellBits cell2 = cell;
    return (s8)cell2.type;
}

extern "C" s32 fn_1_179F34(CellObj* obj, s32 row, u32 col) {
    s32 type = cellType(obj, row, col);
    return type == 1 || type == 2 || type == 3;
}

extern "C" s32 fn_1_179FEC(CellObj* obj, s32 row, u32 col) {
    return cellType(obj, row, col) == 4;
}

extern "C" s32 fn_1_17A090(CellObj* obj, s32 row, u32 col) {
    return cellType(obj, row, col) == 5;
}

struct TableObj {
    void* owner;      // +0x00
    void* inner;      // +0x04
    s32 f08;          // +0x08
    s32 width;        // +0x0C
    void* f10;        // +0x10
    char* f14;        // +0x14
};

struct TableInner {
    u8 pad00[4];
    s32 width;        // +0x04
    s32 count;        // +0x08
};

struct Owner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void slot2C(void* ptr);            // +0x2C
};

struct FreeObj {
    Owner* owner;     // +0x00
    void* buf;        // +0x04
};

extern "C" void fn_80006E00(void* obj);

extern "C" void fn_1_17A134(TableObj* obj, void* owner, TableInner* inner, s32 total) {
    obj->owner = owner;
    obj->inner = inner;
    obj->width = inner->width;
    obj->f10 = (char*)inner + 0xC;
    s32 count = inner->count;
    for (s32 i = count; i > 0; i--) {
    }
    s32 bytes = count * 0xC + 0xC;
    obj->f08 = total - bytes;
    obj->f14 = (char*)inner + bytes;
}

extern "C" FreeObj* fn_1_17A188(FreeObj* obj, short flag) {
    if (obj != 0) {
        Owner* owner = obj->owner;
        owner->slot2C(obj->buf);
        if (flag > 0) {
            fn_80006E00(obj);
        }
    }
    return obj;
}

struct HashObj {
    u8 pad00[8];
    s32 limit;        // +0x08
    s32 buckets;      // +0x0C (modulus)
    void* entries;    // +0x10
    s32 base;         // +0x14
};

struct HashEntry {
    u32 hash;         // +0x00
    s32 value;        // +0x04
    s32 next;         // +0x08
};

extern "C" u32 fn_1_1416E4(int zero, const u8* name, s32 len);
extern "C" s32 fn_1_17A348(HashObj* obj, const u8* name);

extern "C" s32 fn_1_17A1EC(HashObj* obj, const u8* name) {
    u32 hash = fn_1_1416E4(0, name, strlen(name));
    HashEntry* entries = (HashEntry*)obj->entries;
    HashEntry* entry = &entries[fn_1_17A348(obj, name)];
    s32 value;
    for (;;) {
        if (entry->hash == hash) {
            value = entry->value;
            break;
        }
        s32 next = entry->next;
        if ((u32)(next + 0x10000) == 0xFFFFFFFFU) {
            value = -1;
            break;
        }
        entry = &entries[next];
    }
    return obj->base + value;
}

extern "C" s32 fn_1_17A290(HashObj* obj, const u8* name) {
    u32 hash = fn_1_1416E4(0, name, strlen(name));
    HashEntry* entries = (HashEntry*)obj->entries;
    HashEntry* entry = &entries[fn_1_17A348(obj, name)];
    u32 value;
    for (;;) {
        if (entry->hash == hash) {
            value = entry->value;
            break;
        }
        s32 next = entry->next;
        if ((u32)(next + 0x10000) == 0xFFFFFFFFU) {
            value = -1;
            break;
        }
        entry = &entries[next];
    }
    if (value >= (u32)obj->limit) {
        return 0;
    }
    return obj->base + (s32)value;
}

extern "C" s32 fn_1_17A348(HashObj* obj, const u8* name) {
    u32 h = 0;
    const u8* p = name;
    while (*p != 0) {
        s32 c = (s8)*p;
        if ((u32)c >= 0x60) {
            c -= 0x28;
        }
        p++;
        h = h * 8 + ((h >> 28) + (u32)c);
    }
    return h % obj->buckets;
}

extern u8 lbl_1_rodata_16EE8[];

extern "C" void fn_1_17A394(const u8* src, u16 len, u16 bits, u8* dst) {
    u16 count = len;
    memcpy(dst, src, count);
    if (count < 0x80) {
        u8 cur = dst[count - 1];
        u16 i = 0;
        do {
            u16 at = count;
            u8 b = dst[i];
            count++;
            i++;
            cur = lbl_1_rodata_16EE8[(u8)(cur + b)];
            dst[at] = cur;
        } while (count < 0x80);
    }
    u16 chunk = (bits + 7) >> 3;
    u16 pos = 0x80 - chunk;
    u8 cur = lbl_1_rodata_16EE8[(0xFF >> (((s32)bits * -1) & 7)) & dst[pos]];
    dst[pos] = cur;
    for (;;) {
        int done = pos == 0;
        pos--;
        if (done) {
            break;
        }
        cur = lbl_1_rodata_16EE8[cur ^ dst[chunk + pos]];
        dst[pos] = cur;
    }
    for (s32 i = 0x3F;; i--) {
        u32 offset = (i * 2) & 0x1FFFE;
        int done = i == 0;
        u16* pair = (u16*)(dst + offset);
        *pair = dst[offset] + (dst[offset + 1] << 8);
        if (done) {
            break;
        }
    }
}

struct InstObj {
    void** vt;          // 0x00
    u32 pad04;          // 0x04
    StrDeep m08;        // 0x08
    StrDeep m0C;        // 0x0C
    u8 pad10[0x28 - 0x10];
    StrDeep m28;        // 0x28
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_801F5C54[];
extern void* lbl_1_data_1E364[];
extern void* lbl_802329D0;

extern "C" void* fn_1_17A4CC() {
    InstObj* obj = (InstObj*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_1E2F8;
        obj->m08.p = 0;
        obj->vt = lbl_801F5C54;
        obj->m0C.p = 0;
        obj->m28.p = 0;
        obj->vt = lbl_1_data_1E364;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vt = lbl_1_data_1E364;
        if (obj != 0) {
            obj->vt = lbl_801F5C54;
            if (&obj->m28 != 0) {
                obj->m28.release();
            }
            if (&obj->m0C != 0) {
                obj->m0C.release();
            }
            if (obj != 0) {
                obj->vt = lbl_1_data_1E2F8;
                if (&obj->m08 != 0) {
                    obj->m08.release();
                }
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
