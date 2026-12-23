// REL unit .text 0x16CDCC..0x16DCE0.
//
// Object list of the VV event system: the handlers that rel_16c1c8 dispatches
// (4: create/update one object, 5: remove objects by id, 6: one-shot object),
// the same create/update for a single entity (rel_17461c, rel_172df4) and the
// removal of every object. Names are local placeholders: only offsets, call
// targets and vtable slots are verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

struct Node {
    Node* next;  // 0x00
    Node* prev;  // 0x04
    void* elem;  // 0x08
};

struct List {
    u8 pad00[8];
    Node* head;  // 0x08
    Node* tail;  // 0x0C: also the first free node
    u32 x10;
    s32 count;  // 0x14
};

struct Stream {
    u8 pad00[4];
    u8* data;  // 0x04
    u32 size;  // 0x08: capacity in bits
    u32 pos;   // 0x0C
    u32 end;   // 0x10
};

struct Entity {
    u8 pad00[8];
    u8 type;  // 0x08
    u8 pad09;
    u16 id;  // 0x0A
};

class Object {
public:
    u32 x00;  // vptr at 0x04
    virtual void v08();
    virtual void read(Stream* stream);  // 0x0C
    virtual void copy(Entity* entity);  // 0x10
};

class Factory {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual Object* create(u8 type, u16 id);  // 0x14
    virtual void release(void* obj);          // 0x18
    virtual void added(Object* obj);          // 0x1C
    virtual void removed(void* obj);          // 0x20
    virtual void v24();
    virtual Object* createTemp(u8 type);      // 0x28
    virtual void releaseTemp(Object* obj);    // 0x2C
};

struct Self {
    u8 pad00[0x0C];
    Factory* factory;  // 0x0C
    u8 pad10[0x2C - 0x10];
    List* list;  // 0x2C
};

extern "C" {
void fn_1_16AFA4(Node** out, List* list);
void fn_1_16AF98(Node** out, List* list);
void* fn_1_16E020(void* self, u16 id);
}

static __inline Node* listBegin(List* list) {
    Node* it;
    fn_1_16AFA4(&it, list);
    return it;
}

static __inline Node* listEnd(List* list) {
    Node* it;
    fn_1_16AF98(&it, list);
    return it;
}

static __inline bool isSame(Node* a, Node* b) { return a == b; }
static __inline bool isNot(Node* a, Node* b) { return a != b; }

// Moves a node to the free part of the list and returns the following one.
static __inline Node* erase(List* list, Node* node) {
    if (isSame(node, listEnd(list))) {
        return node;
    }
    Node* next = node->next;
    if (node == list->head) {
        list->head = next;
    }
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = list->tail;
    node->prev = list->tail->prev;
    list->tail->prev->next = node;
    list->tail->prev = node;
    list->tail = node;
    list->count--;
    return next;
}

// Takes the first free node and links it in front of the head.
static __inline void pushFront(List* list, void* elem) {
    Node* node = list->tail;
    list->tail = node->next;
    list->tail->prev = node->prev;
    list->tail->prev->next = list->tail;
    node->elem = elem;
    node->next = list->head;
    node->prev = list->head->prev;
    list->head->prev->next = node;
    list->head->prev = node;
    list->head = node;
    list->count++;
}

// Copy `n` bits from the stream cursor to the low bits of a word.
static __inline void copyBits(Stream* stream, u8* dst, u32 n) {
    u32 srcBit = stream->pos;
    u32 dstBit = 0;
    if ((srcBit & 7) == 0) {
        u32 bytes = n >> 3;
        for (u32 i = 0; i < bytes; i++)
            dst[(dstBit >> 3) + i] = stream->data[(srcBit >> 3) + i];
        dstBit += bytes * 8;
        srcBit += bytes * 8;
        n &= 7;
    }
    while (n != 0) {
        u32 d = dstBit & 7;
        u32 s = srcBit & 7;
        u32 spaceDst = 8 - d;
        u32 spaceSrc = 8 - s;
        u32 chunk = spaceDst;
        if (n < chunk) {
            chunk = n;
        }
        if (chunk < spaceSrc) {
            spaceSrc = chunk;
        }
        chunk = spaceSrc;
        dst[dstBit >> 3] = chunk == 8 ? 0 : dst[dstBit >> 3] & ~(((1 << chunk) - 1) << d);
        dst[dstBit >> 3] |= (chunk == 8 ? stream->data[srcBit >> 3]
                                        : ((1 << chunk) - 1) & ((s32)stream->data[srcBit >> 3] >> s))
                            << d;
        dstBit += chunk;
        srcBit += chunk;
        n -= chunk;
    }
}

// The bits land in the word's bytes in little-endian order; retail swaps the
// whole word. The port's targets are little-endian, so there it is right already.
static __inline u32 swapWord(u32 x) {
#ifdef PORT
    return x;
#else
    return ((x >> 8) & 0xFF00) + ((x << 8) & 0xFF0000) + (x << 24) + (x >> 24);
#endif
}

static __inline u32 readBits(Stream* stream, u32 count) {
    u32 result;
    if (stream->pos + count > stream->end) {
        result = 0;
    } else {
        result = 0;
        copyBits(stream, (u8*)&result, count);
        stream->pos += count;
        result = swapWord(result);
    }
    return result;
}

static __inline void skipBits(Stream* stream, u32 count) {
    if (stream->pos + count <= stream->size) {
        stream->pos += count;
    }
}

extern "C" void fn_1_16CDCC(Self* self) {
    Node* cur = listBegin(self->list);
    while (isNot(cur, listEnd(self->list))) {
        self->factory->removed(cur->elem);
        self->factory->release(cur->elem);
        cur = erase(self->list, cur);
    }
}

extern "C" void fn_1_16CF00(Self* self, Stream* stream) {
    u32 size = readBits(stream, 16);
    u32 type = readBits(stream, 8);
    u32 id = readBits(stream, 16);
    Object* obj = (Object*)fn_1_16E020(self, id);
    if (obj == 0) {
        obj = self->factory->create(type, id);
        if (obj == 0) {
            skipBits(stream, size);
        } else {
            obj->read(stream);
            pushFront(self->list, obj);
            self->factory->added(obj);
        }
    } else {
        obj->read(stream);
    }
}

extern "C" void fn_1_16D458(Self* self, Entity* entity, u8 create) {
    Object* obj = (Object*)fn_1_16E020(self, entity->id);
    if (obj == 0) {
        if (create) {
            obj = self->factory->create(entity->type, entity->id);
            if (obj != 0) {
                obj->copy(entity);
                pushFront(self->list, obj);
                self->factory->added(obj);
            }
        }
    } else {
        obj->copy(entity);
    }
}

extern "C" void fn_1_16D574(Self* self, Stream* stream) {
    s32 count = readBits(stream, 8);
    for (s32 i = 0; i < count; i++) {
        void* obj = fn_1_16E020(self, readBits(stream, 16));
        if (obj != 0) {
            List* list = self->list;
            Node* cur = listBegin(list);
            while (isNot(cur, listEnd(list))) {
                if (cur->elem == obj) {
                    cur = erase(list, cur);
                } else {
                    cur = cur->next;
                }
            }
            self->factory->removed(obj);
            self->factory->release(obj);
        }
    }
}

extern "C" void fn_1_16D984(Self* self, Stream* stream) {
    u32 size = readBits(stream, 16);
    u32 type = readBits(stream, 8);
    Object* obj = self->factory->createTemp(type);
    if (obj == 0) {
        skipBits(stream, size);
    } else {
        obj->read(stream);
        self->factory->releaseTemp(obj);
    }
}
