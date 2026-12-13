// REL unit .text 0x176C14..0x177674: node pool and ring-stream entry
// management.
//   fn_1_176C14 inserts a data pointer into the pool list (pop free
//     node, link at head), fn_1_176C7C removes nodes matching a data
//     pointer, fn_1_176D70 finds a node by (id, subid) key.
//   fn_1_176E10 initializes an entry (vt chain 1E228 -> 1E288, key
//     fields, pool insertion, ring buffer allocation 0x578 bytes).
//   fn_1_176F78 destroys an entry (vt store, ring free, pool removal,
//     pool teardown when empty, vt restore, fn_80006E00 on flag > 0).
//   fn_1_1770B4 reads (4 + 2 + count) bytes from the ring into out
//     buffers; fn_1_177380 writes through fn_1_1773F0 when the key
//     is found; fn_1_1773F0 writes the header/count/data into the ring.
//
// EQUIVALENT: same list stores and ring copies; GC/2.7 scheduling
// differs in the walks and memcpy splits.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void* memset(void* dst, int val, u32 n);
extern "C" void* memcpy(void* dst, const void* src, u32 n);
extern "C" void fn_80006E00(void* obj);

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

struct Node {
    Node* next;       // +0x00
    Node* prev;       // +0x04
    void* data;       // +0x08
};

struct Pool {
    Owner* owner;     // +0x00
    Node* buf;        // +0x04
    Node* head;       // +0x08
    Node* freeHead;   // +0x0C
    Node* tail;       // +0x10
    s32 count;        // +0x14
    s32 capacity;     // +0x18
};

struct Wrapper {
    Owner* owner;     // +0x00
    Pool* pool;       // +0x04
};

extern "C" void fn_1_176BFC(Node** out, Pool* pool);
extern "C" void fn_1_176C08(Node** out, Pool* pool);
extern "C" Wrapper* fn_1_17698C(Owner* owner);
extern "C" void fn_1_176AC8(Wrapper* wrapper, short flag);

extern "C" void fn_1_176C14(Wrapper* wrapper, void* data) {
    Pool* pool = wrapper->pool;
    Node* node = pool->freeHead;
    pool->freeHead = node->next;
    pool->freeHead->prev = node->prev;
    pool->freeHead->prev->next = pool->freeHead;
    node->data = data;
    node->next = pool->head;
    node->prev = pool->head->prev;
    pool->head->prev->next = node;
    pool->head->prev = node;
    pool->head = node;
    pool->count++;
}

static inline void unlinkNode(Pool* pool, Node* node) {
    Node* next = node->next;
    if (node == pool->head) {
        pool->head = next;
    }
    next->prev = node->prev;
    node->prev->next = next;
    node->next = pool->freeHead;
    node->prev = pool->freeHead->prev;
    pool->freeHead->prev->next = node;
    pool->freeHead->prev = node;
    pool->freeHead = node;
    pool->count--;
}

extern "C" void fn_1_176C7C(Wrapper* wrapper, void* data) {
    Pool* pool = wrapper->pool;
    Node* var;
    fn_1_176C08(&var, pool);
    for (;;) {
        Node* sp10;
        fn_1_176BFC(&sp10, pool);
        if (var == sp10) {
            break;
        }
        if (var->data == data) {
            Node* sp8;
            fn_1_176BFC(&sp8, pool);
            if (var != sp8) {
                Node* node = var;
                var = var->next;
                unlinkNode(pool, node);
            }
        } else {
            var = var->next;
        }
    }
}

struct Key {
    u32 id;           // +0x00
    u16 sub;          // +0x04
};

struct EntryData {
    u8 pad00[0x8C];
    u32 id;           // +0x8C
    u16 sub;          // +0x90
};

extern "C" void* fn_1_176D70(Wrapper* wrapper, Key* key) {
    Pool* pool = wrapper->pool;
    Node* var;
    fn_1_176C08(&var, pool);
    for (;;) {
        Node* sp8;
        fn_1_176BFC(&sp8, pool);
        if (var == sp8) {
            return 0;
        }
        EntryData* entry = (EntryData*)var->data;
        if (entry->id == key->id && entry->sub == key->sub) {
            return var->data;
        }
        var = var->next;
    }
}

struct RingBuf {
    Owner* owner;     // +0x00
    u8* data;         // +0x04
    s32 size;         // +0x08
};

struct Stream {
    Owner* owner;     // +0x00
    RingBuf* buf;     // +0x04
    u32 readPos;      // +0x08
    u32 writePos;     // +0x0C
};

struct Entry {
    Owner* owner;     // +0x00
    void** vt;        // +0x04
    u8 pad08[0x88 - 0x08];
    s32 f88;          // +0x88
    u32 id;           // +0x8C
    u16 sub;          // +0x90
    u8 pad92[0x94 - 0x92];
    Stream* stream;   // +0x94
};

extern void* lbl_1_data_1E228[];
extern void* lbl_1_data_1E288[];
extern Wrapper* lbl_1_bss_49068;

extern "C" Entry* fn_1_176E10(Entry* entry, Owner* owner, Key* key) {
    entry->owner = owner;
    entry->vt = lbl_1_data_1E228;
    entry->f88 = 0;
    entry->vt = lbl_1_data_1E288;
    entry->id = key->id;
    entry->sub = key->sub;
    if (lbl_1_bss_49068 == 0) {
        Wrapper* w = (Wrapper*)owner->slot1C(8);
        if (w != 0) {
            w = (Wrapper*)fn_1_17698C(owner);
        }
        lbl_1_bss_49068 = w;
    }
    fn_1_176C14(lbl_1_bss_49068, entry);
    Stream* stream = (Stream*)owner->slot1C(0x10);
    if (stream != 0) {
        stream->owner = owner;
        stream->readPos = 0;
        stream->writePos = 0;
        RingBuf* buf = (RingBuf*)owner->slot1C(0xC);
        if (buf != 0) {
            buf->owner = owner;
            buf->size = 0x578;
            buf->data = (u8*)owner->slot1C(0x578);
            memset(buf->data, 0, buf->size);
        }
        stream->buf = buf;
    }
    entry->stream = stream;
    return entry;
}

extern "C" Entry* fn_1_176F78(Entry* entry, short flag) {
    if (entry != 0) {
        entry->vt = lbl_1_data_1E288;
        Stream* stream = entry->stream;
        if (stream != 0) {
            RingBuf* buf = stream->buf;
            if (buf != 0) {
                Owner* owner = buf->owner;
                owner->slot2C(buf->data);
                owner->slot2C(buf);
            }
            Owner* owner2 = stream->owner;
            owner2->slot2C(stream);
        }
        fn_1_176C7C(lbl_1_bss_49068, entry);
        if (lbl_1_bss_49068->pool->count == 0 && lbl_1_bss_49068 != 0) {
            Owner* owner = lbl_1_bss_49068->owner;
            fn_1_176AC8(lbl_1_bss_49068, -1);
            owner->slot2C(lbl_1_bss_49068);
            lbl_1_bss_49068 = 0;
        }
        entry->vt = lbl_1_data_1E228;
        if (flag > 0) {
            fn_80006E00(entry);
        }
    }
    return entry;
}

static inline void ringReadAdvance(Stream* stream, u8* dst, u32 n) {
    RingBuf* buf = stream->buf;
    u32 pos = stream->readPos;
    u32 first = buf->size - pos;
    if (first > n) {
        first = n;
    }
    memcpy(dst, buf->data + pos, first);
    u32 pos2 = pos + first;
    if (pos2 >= (u32)buf->size) {
        pos2 = 0;
    }
    u32 rest = n - first;
    if (rest != 0) {
        memcpy(dst + first, buf->data + pos2, rest);
    }
    stream->readPos = (pos + n) % buf->size;
}

extern "C" u32 fn_1_1770B4(Entry* entry, u32* arg1, u32* arg3) {
    Stream* stream = entry->stream;
    u32 writePos = stream->writePos;
    u32 readPos = stream->readPos;
    u32 available;
    if (writePos >= readPos) {
        available = writePos - readPos;
    } else {
        available = writePos + (stream->buf->size - readPos);
    }
    if (available == 0) {
        return 0;
    }
    ringReadAdvance(stream, (u8*)arg3, 4);
    ringReadAdvance(stream, (u8*)arg3 + 4, 2);
    u32 count;
    ringReadAdvance(stream, (u8*)&count, 4);
    ringReadAdvance(stream, (u8*)arg1, count);
    return count;
}

static inline void ringWriteAdvance(Stream* stream, const u8* src, u32 n) {
    RingBuf* buf = stream->buf;
    u32 pos = stream->writePos;
    u32 first = buf->size - pos;
    if (first > n) {
        first = n;
    }
    memcpy(buf->data + pos, src, first);
    stream->writePos = pos + first;
    if (stream->writePos >= (u32)buf->size) {
        stream->writePos = 0;
    }
    u32 rest = n - first;
    if (rest != 0) {
        memcpy(buf->data + stream->writePos, src + first, rest);
        stream->writePos += rest;
    }
}

extern "C" void fn_1_1773F0(Entry* entry, u32* arg1, u32 arg2, u8* arg3) {
    Stream* stream = entry->stream;
    ringWriteAdvance(stream, arg3, 4);
    ringWriteAdvance(stream, arg3 + 4, 2);
    ringWriteAdvance(stream, (u8*)&arg2, 4);
    ringWriteAdvance(stream, (u8*)arg1, arg2);
}

extern "C" s32 fn_1_177380(u8* arg0, void* arg1, u32 arg2, Key* arg4) {
    void* found = fn_1_176D70(lbl_1_bss_49068, arg4);
    if (found != 0) {
        fn_1_1773F0((Entry*)found, (u32*)arg1, arg2, arg0 + 0x8C);
        return 1;
    }
    return 0;
}
