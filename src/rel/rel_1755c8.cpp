// REL unit .text 0x1755C8..0x176478: bitstream serialization and
// pool draining over the node pools (head at +8, free head at +0xC,
// tail at +0x10, count at +0x14; accessors are the twin helpers
// fn_1_169C58/169C4C (head/tail), fn_1_169A60/169A54 (head/tail) and
// fn_1_16AFA4/16AF98 (head/tail)).
//   fn_1_1755C8 removes the node matching arg1 from the +0x30 pool,
//     then appends arg1+0xA (u16) to the array at +0x34.
//   fn_1_1756DC writes a header byte, the entry count byte, and each
//     indexed entry (resolved through fn_1_1716EC, removed from the
//     arg1+0xB0 pool) as 16 bits into the stream selected from arg1.
//   fn_1_175C7C repeats (fn_1_16B4CC, header byte 3, low byte of
//     arg2, align, fn_1_170B24) three times on the global stream,
//     then optionally calls slot 0x10 on arg0+8, runs fn_1_176308,
//     removes arg1 from the arg0+0xC pool, and frees arg1.
//   fn_1_1760E8 drains the arg0+0xC pool through fn_1_176308, then
//     clears the +0x30 pool and flushes the +0x40 array.
//   fn_1_176294 calls slot 0x1C on the owner at +8 for each word in
//     the array at +0x40 (count at +0x44), then zeroes the count.
//   fn_1_176308 walks arg1's +0xB0 pool removing each node's value
//     (and its duplicate in the same pool) and reporting it through
//     arg0+8's slot 0x18.
//
// EQUIVALENT: same calls and stores; GC/2.7 scheduling differs in the
// bit-merge loops and pool walks.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long s32;
typedef unsigned long uptr;

extern "C" void fn_800590E4(void* p);
extern "C" u32 fn_1_1716EC(void* arg1, u16 index);
extern "C" void fn_1_16B4CC(void* stream);
extern "C" void fn_1_170B24(void* arg1, void* stream, s32 a, s32 b);
extern "C" void fn_1_17020C(void* arg1, s32 a);

typedef void (*GetFn)(void** out, void* pool);
extern "C" void fn_1_169C58(void** out, void* pool);
extern "C" void fn_1_169C4C(void** out, void* pool);
extern "C" void fn_1_169A60(void** out, void* pool);
extern "C" void fn_1_169A54(void** out, void* pool);
extern "C" void fn_1_16AFA4(void** out, void* pool);
extern "C" void fn_1_16AF98(void** out, void* pool);

struct Node {
    Node* next;       // +0x00
    Node* prev;       // +0x04
    void* data;       // +0x08
};

struct Pool {
    u8 pad00[8];
    Node* head;       // +0x08
    Node* freeHead;   // +0x0C
    Node* tail;       // +0x10
    s32 count;        // +0x14
};

struct Stream {
    u8 pad00[4];
    u8* buf;          // +0x04
    u32 cap;          // +0x08
    u32 readPos;      // +0x0C
    u32 writePos;     // +0x10
};

struct Owner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* slot1C(u32 size);         // +0x1C
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void slot2C(void* ptr);         // +0x2C
};

typedef void (*Slot18Fn)(void* self, u32 arg);
typedef void (*Slot10Fn)(void* self, void* arg);

static inline void unlinkNode(Pool* pool, Node* node, Node* next) {
    if (node == pool->head) {
        pool->head = next;
    }
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = pool->freeHead;
    node->prev = pool->freeHead->prev;
    pool->freeHead->prev->next = node;
    pool->freeHead->prev = node;
    pool->freeHead = node;
    pool->count--;
}

static inline void removeByValue(Pool* pool, u32 value, GetFn getHead, GetFn getTail) {
    Node* var;
    getHead((void**)&var, pool);
    for (;;) {
        Node* tail;
        getTail((void**)&tail, pool);
        if (var == tail) {
            break;
        }
        if (var->data == (void*)(uptr)value) {
            Node* head2;
            getTail((void**)&head2, pool);
            if (var != head2) {
                Node* node = var;
                var = var->next;
                unlinkNode(pool, node, var);
            }
        } else {
            var = var->next;
        }
    }
}

static inline u32 bswap32(u32 v) {
    return (v >> 24) + (((v >> 8) & 0xFF00) + ((v << 8) & 0xFF0000) + (v << 24));
}

static inline void writeBits(Stream* stream, const u8* src, u32 nbits) {
    u32 dstBit = stream->writePos;
    if (dstBit + nbits <= stream->cap) {
        u32 remaining = nbits;
        u32 srcBit = 0;
        if ((dstBit & 7) == 0) {
            u32 dstByte = dstBit >> 3;
            u32 srcByte = 0;
            for (u32 i = 0; i < (nbits >> 3); i++) {
                stream->buf[dstByte] = src[srcByte];
                srcByte++;
                dstByte++;
            }
            dstBit = dstByte * 8;
            srcBit = srcByte * 8;
            remaining = 0;
        }
        while (remaining != 0) {
            u32 srcOff = srcBit & 7;
            u32 dstOff = dstBit & 7;
            u32 chunk = 8 - srcOff;
            u32 dstRoom = 8 - dstOff;
            if (remaining < chunk) {
                chunk = remaining;
            }
            if (chunk < dstRoom) {
                dstRoom = chunk;
            }
            chunk = dstRoom;
            u8 masked;
            if (chunk == 8) {
                masked = 0;
            } else {
                masked = stream->buf[dstBit >> 3] & ~(((1 << chunk) - 1) << dstOff);
            }
            stream->buf[dstBit >> 3] = masked;
            u8 bits;
            if (chunk == 8) {
                bits = src[srcBit >> 3];
            } else {
                bits = ((1 << chunk) - 1) & (src[srcBit >> 3] >> srcOff);
            }
            srcBit += chunk;
            dstBit += chunk;
            stream->buf[dstBit >> 3] = stream->buf[dstBit >> 3] | (bits << dstOff);
            remaining -= chunk;
        }
        stream->writePos = dstBit;
    }
}

struct Obj {
    u8 pad00[8];
    Owner* owner;     // +0x08
    u8 pad10[0x30 - 0x10];
    Pool* pool30;     // +0x30
    u16* ids34;       // +0x34
    s32 f38;          // +0x38
    u8 pad3C[0x40 - 0x3C];
    u32* words40;     // +0x40 (array storage accessed via cast)
    s32 f44;          // +0x44
};

struct ObjC {
    u8 pad00[8];
    Owner* owner;     // +0x08
    u8 pad0C[0x1C - 0x0C];
    Pool* poolAt1C;   // +0x1C (unused here)
    u8 f28;           // +0x28 in arg1 of fn_175C7C (separate struct below)
};

struct PoolWrap {
    u8 pad00[4];
    Pool* pool;       // +0x04
    u8 pad08[0x18 - 0x08];
    Stream* stream18; // +0x18 (only for the global ctx)
};

extern void* lbl_1_bss_49064;

extern "C" void fn_1_176294(Obj* obj);
extern "C" void fn_1_176308(Obj* obj, void* arg1);

extern "C" void fn_1_1755C8(Obj* obj, void* arg1) {
    removeByValue(obj->pool30, (u32)(uptr)arg1, fn_1_169C58, fn_1_169C4C);
    s32 at = obj->f38;
    obj->f38 = at + 1;
    obj->ids34[at] = *(u16*)((char*)arg1 + 0x0A);
}

struct Arg6DC {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x82 - 0x08];
    u32 f82;          // +0x82 (accessed via cast in code below)
    u8 pad86[0xB0 - 0x86];
    Pool* poolB0;     // +0xB0
};

extern "C" void fn_1_1756DC(Obj* obj, u8* arg1) {
    if ((u32)obj->f38 != 0) {
        u32 v = *(u32*)(arg1 + 0x82);
        u32 hi = v >> 31;
        u32 t = (v << 28) - hi;
        u32 idx = ((t << 4) | (t >> 28)) + hi;
        Stream* stream = *(Stream**)(arg1 + idx * 4 + 0x40);
        if ((stream->writePos + 8) <= stream->cap) {
            u32 w = 0x05000000;
            writeBits(stream, (u8*)&w, 8);
        }
        if ((stream->writePos + 8) <= stream->cap) {
            u32 w = bswap32((u32)obj->f38);
            writeBits(stream, (u8*)&w, 8);
        }
        for (s32 i = 0; i < obj->f38; i++) {
            u16 id = obj->ids34[i];
            u32 found = fn_1_1716EC(arg1, id);
            if (found != 0) {
                Pool* pool = *(Pool**)(arg1 + 0xB0);
                removeByValue(pool, found, fn_1_16AFA4, fn_1_16AF98);
                Owner* owner = obj->owner;
                ((Slot18Fn*)((void**)owner)[0])[0x18 / 4](owner, found);
            }
            if ((stream->writePos + 0x10) <= stream->cap) {
                u32 w = bswap32(id);
                writeBits(stream, (u8*)&w, 16);
            }
        }
        u32 pos = stream->writePos;
        if ((pos & 7) != 0) {
            u32 rounded = pos + (8 - (pos & 7));
            if (rounded <= stream->cap) {
                stream->writePos = rounded;
            }
        }
    }
}

struct Arg7BC {
    u8 pad00[4];
    void* f04;
    u8 pad28[0xA0 - 0x28];
};

extern "C" void fn_1_175C7C(Obj* obj, u8* arg1, u32 arg2) {
    Stream* stream = *(Stream**)((char*)lbl_1_bss_49064 + 0x18);
    for (s32 iter = 0; iter < 3; iter++) {
        fn_1_16B4CC(stream);
        if ((stream->writePos + 8) <= stream->cap) {
            u32 w = 0x03000000;
            writeBits(stream, (u8*)&w, 8);
        }
        if ((stream->writePos + 8) <= stream->cap) {
            u32 w = bswap32(arg2);
            writeBits(stream, (u8*)&w, 8);
        }
        u32 pos = stream->writePos;
        if ((pos & 7) != 0) {
            u32 rounded = pos + (8 - (pos & 7));
            if (rounded <= stream->cap) {
                stream->writePos = rounded;
            }
        }
        fn_1_170B24(arg1, stream, 0, 0);
    }
    if (*(u8*)(arg1 + 0x28) != 0) {
        Owner* owner = obj->owner;
        ((Slot10Fn*)((void**)owner)[0])[0x10 / 4](owner, arg1);
    }
    fn_1_176308(obj, arg1);
    PoolWrap* wrap = *(PoolWrap**)((char*)obj + 0x0C);
    Pool* pool = wrap->pool;
    Node* var;
    fn_1_169A60((void**)&var, pool);
    for (;;) {
        Node* tail;
        fn_1_169A54((void**)&tail, pool);
        if (var == tail) {
            break;
        }
        if (var->data == arg1) {
            Node* tail2;
            fn_1_169A54((void**)&tail2, pool);
            if (var != tail2) {
                Node* node = var;
                var = var->next;
                unlinkNode(pool, node, var);
            }
        } else {
            var = var->next;
        }
    }
    fn_1_17020C(arg1, -1);
    Owner* argOwner = *(Owner**)arg1;
    argOwner->slot2C(arg1);
}

struct WrapC {
    u8 pad00[4];
    Pool* pool;       // +0x04
    Node* cursor;     // +0x08
};

extern "C" void fn_1_1760E8(Obj* obj, void* arg1) {
    WrapC* wrap = *(WrapC**)((char*)obj + 0x0C);
    Node* cursor;
    fn_1_169A60((void**)&cursor, wrap->pool);
    wrap->cursor = cursor;
    Node* tail;
    fn_1_169A54((void**)&tail, wrap->pool);
    u32 value = wrap->cursor == tail ? 0 : (u32)(uptr)wrap->cursor->data;
    while (value != 0) {
        fn_1_176308(obj, arg1);
        WrapC* wrap2 = *(WrapC**)((char*)obj + 0x0C);
        Node* tail2;
        fn_1_169A54((void**)&tail2, wrap2->pool);
        if (wrap2->cursor == tail2) {
            value = 0;
        } else {
            wrap2->cursor = wrap2->cursor->next;
            Node* tail3;
            fn_1_169A54((void**)&tail3, wrap2->pool);
            value = wrap2->cursor == tail3 ? 0 : (u32)(uptr)wrap2->cursor->data;
        }
    }
    Pool* pool30 = obj->pool30;
    Node* var;
    fn_1_169C58((void**)&var, pool30);
    for (;;) {
        Node* tail4;
        fn_1_169C4C((void**)&tail4, pool30);
        if (var == tail4) {
            break;
        }
        Node* tail5;
        fn_1_169C4C((void**)&tail5, pool30);
        if (var != tail5) {
            Node* node = var;
            var = var->next;
            unlinkNode(pool30, node, var);
        }
    }
    fn_1_176294(obj);
}

extern "C" void fn_1_176294(Obj* obj) {
    u32* words = (u32*)((char*)obj + 0x40);
    for (s32 i = 0; i < obj->f44; i++) {
        obj->owner->slot1C(words[i]);
    }
    obj->f44 = 0;
}

extern "C" void fn_1_176308(Obj* obj, void* arg1) {
    Pool* pool = *(Pool**)((char*)arg1 + 0xB0);
    Node* var;
    fn_1_16AFA4((void**)&var, pool);
    for (;;) {
        Node* tail;
        fn_1_16AF98((void**)&tail, pool);
        if (var == tail) {
            break;
        }
        Node* savedNext = var->next;
        u32 value = (u32)(uptr)var->data;
        removeByValue(pool, value, fn_1_16AFA4, fn_1_16AF98);
        Owner* owner = obj->owner;
        ((Slot18Fn*)((void**)owner)[0])[0x18 / 4](owner, value);
        var = savedNext;
    }
}
