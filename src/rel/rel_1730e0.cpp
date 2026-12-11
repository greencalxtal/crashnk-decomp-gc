// REL unit .text 0x1730E0..0x17350C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Event-list pump for the game flow manager. It keeps a bit-reader over a
// byte buffer (position/end at +0xC/+0x10), pulls 8-bit command codes
// (byte-swapped after the bit copy), and dispatches them: 0/12 reset the
// reader, 1 skips, 3 retires the event and unlinks it from the double list,
// 6/11/7..10 run the per-command handlers, the rest drops the event. Virtual
// calls go through the manager object's vtable at +0 (slots 0xC/0x10) and the
// event's (slot 0x2C). Names are local placeholders: only offsets, call
// targets and the field layout are verified from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
void* fn_1_171F98(void* list, void* arg, void* stream);
u32 fn_1_170480(void* event, void* stream);
void fn_1_176308(void* mgr, void* event);
void fn_1_169A60(void* out, void* owner);
void fn_1_169A54(void* out, void* owner);
void fn_1_17020C(void* event, s32 flag);
void fn_1_17384C(void* mgr, void* stream, void* event);
void fn_1_17350C(void* mgr, void* event, void* stream);
void fn_1_1719B0(void* event, s32 arg, void* stream);
}

struct Stream {
    u8 pad00[4];
    u8* buffer;  // 0x04
    u8 pad08[4];
    u32 pos;  // 0x0C
    u32 end;  // 0x10
};

struct Node {
    Node* next;   // 0x00
    Node* prev;   // 0x04
    void* event;  // 0x08
};

struct ListOwner {
    u8 pad00[8];
    Node* head;  // 0x08
    Node* tail;  // 0x0C
    u8 pad10[4];
    s32 count;  // 0x14
};

struct Holder {
    u8 pad00[4];
    ListOwner* f04;  // 0x04
};

struct ObjVt {
    u8 pad00[0x0C];
    void (*slot0C)(void*, void*);  // 0x0C
    void (*slot10)(void*, void*);  // 0x10
};

struct Obj8 {
    ObjVt* vtable;  // 0x00
};

struct EventVt {
    u8 pad00[0x2C];
    void (*slot2C)(void*, void*);  // 0x2C
};

struct Event {
    EventVt* vtable;  // 0x00
    u8 pad04[0x24];
    u8 f28;  // 0x28
};

struct Mgr {
    u8 pad00[8];
    Obj8* f08;   // 0x08
    Holder* f0C;  // 0x0C
    u8 pad10[4];
    void* f14;  // 0x14
    void* f18;  // 0x18
};

struct Global {
    u8 pad00[0x14];
    Stream* f14;  // 0x14
};

extern Global* lbl_1_bss_49064;

// Copy `count` bits from the stream buffer to the low bits of a word.
static u32 readBits(Stream* stream, u32 count) {
    u32 result = 0;
    u32 outBits = 0;
    u32 inBits = stream->pos;
    u32 remaining = count;
    u8* out = (u8*)&result;
    if ((inBits & 7) == 0) {
        u32 byte = inBits >> 3;
        remaining = 0;
        result = stream->buffer[byte];
        inBits = (byte + 1) * 8;
        outBits = 8;
        out[0] = (u8)result;
    }
    while (remaining != 0) {
        u32 outOff = outBits & 7;
        u32 inOff = inBits & 7;
        u32 spaceOut = 8 - outOff;
        u32 spaceIn = 8 - inOff;
        u32 n = remaining < spaceOut ? remaining : spaceOut;
        if (n > spaceIn) {
            n = spaceIn;
        }
        u32 idx = outBits >> 3;
        if (n == 8) {
            out[idx] = 0;
        } else {
            out[idx] &= ~(((1 << n) - 1) << outOff);
        }
        u8 src;
        if (n == 8) {
            src = stream->buffer[inBits >> 3];
        } else {
            src = ((1 << n) - 1) & ((s32)stream->buffer[inBits >> 3] >> inOff);
        }
        outBits += n;
        inBits += n;
        out[idx] |= src << outOff;
        remaining -= n;
    }
    stream->pos += 8;
    return ((result >> 24) & 0xFF) | ((result >> 8) & 0xFF00) |
           ((result << 8) & 0xFF0000) | (result << 24);
}

extern "C" void fn_1_1730E0(Mgr* mgr) {
    Stream* stream = lbl_1_bss_49064->f14;
    for (;;) {
        Event* event;
        stream->end = 0;
        stream->pos = 0;
        event = (Event*)fn_1_171F98(mgr->f0C, mgr->f18, stream);
        if (event == 0) {
            event = (Event*)fn_1_171F98(mgr->f0C, mgr->f14, stream);
            if (event == 0) {
                return;
            }
        }
        if (fn_1_170480(event, stream) == 0) {
            continue;
        }
        for (;;) {
            u32 command;
            if ((stream->end - stream->pos) < 8) {
                stream->end = 0;
                stream->pos = 0;
                break;
            }
            if (stream->pos + 8 > stream->end) {
                command = 0;
            } else {
                command = readBits(stream, 8);
            }
            switch (command) {
            case 1:
                stream->end = 0;
                stream->pos = 0;
                continue;
            case 3: {
                if (((Event*)event)->f28 != 0) {
                    mgr->f08->vtable->slot10(mgr->f08, event);
                }
                fn_1_176308(mgr, event);
                ListOwner* owner = mgr->f0C->f04;
                Node* node = owner->head;
                Node* current;
                Node* limit;
                fn_1_169A60(&current, owner);
                for (;;) {
                    fn_1_169A54(&limit, owner);
                    if (current == limit) {
                        break;
                    }
                    if (current->event == event) {
                        Node* next;
                        fn_1_169A54(&next, owner);
                        if (current != next) {
                            if (current == owner->head) {
                                owner->head = current->next;
                            }
                            current->next->prev = current->prev;
                            current->prev->next = current->next;
                            current->next = owner->tail;
                            current->prev = owner->tail->prev;
                            owner->tail->prev->next = current;
                            owner->tail->prev = current;
                            owner->tail = current;
                            owner->count--;
                        }
                    } else {
                        current = current->next;
                    }
                }
                fn_1_17020C(event, -1);
                ((Event*)event)->vtable->slot2C(((Event*)event)->vtable, event);
                return;
            }
            case 6:
                fn_1_17384C(mgr, stream, event);
                goto align;
            case 7:
            case 8:
            case 9:
            case 10: {
                u8 old = ((Event*)event)->f28;
                fn_1_1719B0(event, 0, stream);
                if (old == 0 && ((Event*)event)->f28 != 0) {
                    mgr->f08->vtable->slot0C(mgr->f08, event);
                }
                goto align;
            }
            case 11:
                fn_1_17350C(mgr, event, stream);
                continue;
            case 0:
            case 12:
                stream->end = 0;
                stream->pos = 0;
                continue;
            default:
                stream->end = 0;
                stream->pos = 0;
                return;
            }
        align: {
            u32 pos = stream->pos;
            u32 off = pos & 7;
            if (off != 0) {
                u32 aligned = pos + (8 - off);
                if (aligned <= stream->end) {
                    stream->pos = aligned;
                }
            }
            continue;
        }
        }
    }
}
