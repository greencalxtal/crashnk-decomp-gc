// ig unit .text 0x800326E4-0x80033A50: a recorder of request records: its
// context names, open, close, reset and the serialiser of one request into the
// byte stream. Retail names unknown.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"
#include "string.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

struct Stream {
    igU32 _0, _4;
    igS32 count;    // 0x08
    igS32 capacity; // 0x0C
};

/* The 0x90-byte request record (ig_80036d0c.cpp). */
struct Request {
    igS32 type;          // 0x00
    igU32 _04;
    igU32 address;       // 0x08
    igS32 line;          // 0x0C
    igS32 value10;       // 0x10
    igS32 kind;          // 0x14
    igS32 value18;       // 0x18
    const char* text1C;
    igS32 index20;       // 0x20
    igS32 index24;       // 0x24
    const char* text28;
    const char* text2C;
    const char* text30;
    const char* text34;
    const char* text38;
    igU32 _3C;
    const char* text40;
    igU32 value44;
    igU32 _48;
    igU32 channels;      // 0x4C
    igU32 _50[16];
};

/* Object at +0x54: stack walker. */
class Walker {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void* caller(igS32 skip, igS32 depth); // +0x54
    virtual igU8 active();                         // +0x58
};

/* Object at +0x40. */
class CallerTable {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual igS32 indexOf(void* address); // +0x60
};

struct Request;

class Recorder {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void record(struct Request* req, igS32 depth); // +0x5C
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual igResult lineOf(igS32 index, igS32* line);    // +0x6C
    virtual igS32 indexOfAddress(igU32 address);          // +0x70
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void note(igU32 address, igS32 offset);      // +0xB8
    virtual void reserve(igS32 size);                    // +0xBC

    igU32 _04;
    igU32 state;          // 0x08: bit 1 = busy
    igU32 typeMask;       // 0x0C
    igU32 kindMask;       // 0x10
    igU32 indexMask;      // 0x14
    igU32 _18;
    igS32 count;          // 0x1C
    igS32 records;        // 0x20
    igS32 echo;           // 0x24
    igU32 _28;
    void* names2C;
    void* names30;
    void* names34;
    void* names38;
    void* names3C;
    CallerTable* callers; // 0x40
    void* _44;
    Stream* stream;       // 0x48
    Stream* _4C;
    void (*hook)();       // 0x50
    Walker* walker;       // 0x54
    char pad58[0x2320 - 0x58];
    char context1[0x100]; // 0x2320
    igS32 context1Index;  // 0x2420
    char context2[0x100]; // 0x2424
    igS32 context2Index;  // 0x2524
};

extern "C" {
void fn_8001F750(void* self, igS32 value);
void fn_8001F758(void* self, igS32 value);
void fn_8001F760(void* self);
void fn_8001F7BC(void* self);
void fn_8001F89C(void* self);
void fn_800281F0(void* self, igS32 capacity, igS32 elementSize);
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void fn_80028424(void* self, igS32 n, const void* src, igS32 es);
void* fn_80036D0C(void* dst, const void* src);
void fn_80036E50(void* out, igS32 value);
igU32 fn_80036EF4(void* self, igS32 i);
igS32 fn_80036F18(void* self, igS32 i);
igS32 fn_80036F74(void* self, igS32 i);
const char* fn_80036FD0(void* self, igS32 i);
void fn_80046F90(void* self, igS32 value);
void fn_80046F98(void* self, igS32 value);
void fn_80046FA0(void* self);
void fn_80047044(void* self);
void fn_8006C978(void* self, int value);
void fn_8006C980(void* self, int value);
void fn_8006C988(void* self);
void fn_8006C9E4(void* self);
void fn_8006CA9C(void* self);
igS32 fn_8006CD3C(void* table, const char* s);
void fn_800326D0();
extern igS32 lbl_801F4A6C;
}

extern "C" void fn_800326E4(Recorder* self, const char* name) {
    igU32 state = self->state;
    if ((state >> 1) & 1)
        return;
    self->state = state | 2;
    if (name)
        strncpy(self->context1, name, 0xFF);
    else
        self->context1[0] = 0;
    if (self->context1[0])
        self->context1Index = fn_8006CD3C(self->names2C, self->context1);
    else
        self->context1Index = -1;
    self->state &= ~2;
}

extern "C" void fn_80032774(Recorder* self, const char* name) {
    igU32 state = self->state;
    if ((state >> 1) & 1)
        return;
    self->state = state | 2;
    if (name)
        strncpy(self->context2, name, 0xFF);
    else
        self->context2[0] = 0;
    if (self->context2[0])
        self->context2Index = fn_8006CD3C(self->names30, self->context2);
    else
        self->context2Index = -1;
    self->state &= ~2;
}

extern "C" void fn_80032804(Recorder* self) {
    fn_8006C978(self->names2C, 0x100);
    fn_8006C980(self->names2C, 0x20);
    fn_8006C988(self->names2C);
    fn_8006C978(self->names30, 0x1000);
    fn_8006C980(self->names30, 0x100);
    fn_8006C988(self->names30);
    fn_8006C978(self->names3C, 0x200);
    fn_8006C980(self->names3C, 0x20);
    fn_8006C988(self->names3C);
    fn_8006C978(self->names38, 0x10000);
    fn_8006C980(self->names38, 0x1000);
    fn_8006C988(self->names38);
    fn_8006C978(self->names3C, 0x2000);
    fn_8006C980(self->names3C, 0x100);
    fn_8006C988(self->names3C);
    fn_8001F750(self->callers, 0x10000);
    fn_8001F758(self->callers, 0x1000);
    fn_8001F760(self->callers);
    if (self->walker->active()) {
        fn_80046F90(self->_44, 0x4000);
        fn_80046F98(self->_44, 0x4000);
        fn_80046FA0(self->_44);
    }
    if (self->count * 20 >= self->stream->count)
        fn_800281F0(self->stream, self->count * 20, 1);
    self->reserve(self->count * 2);
    fn_800326D0();
    self->hook = fn_800326D0;
}

static inline void clearStream(Stream* s) {
    if (s->capacity >= 0)
        s->count = 0;
    else
        fn_800282F4(s, 0, 1);
}

extern "C" void fn_80032974(Recorder* self) {
    igU32 state = self->state;
    if ((state >> 1) & 1)
        return;
    self->state = state | 2;
    fn_8006C9E4(self->names2C);
    fn_8006C9E4(self->names30);
    fn_8006C9E4(self->names3C);
    fn_8006C9E4(self->names38);
    fn_8006C9E4(self->names3C);
    fn_8001F7BC(self->callers);
    if (self->walker->active())
        fn_80047044(self->_44);
    clearStream(self->stream);
    if (self->stream->count <= 0)
        fn_800281F0(self->stream, 0, 1);
    self->state &= ~2;
}

extern "C" void fn_80032A54(Recorder* self) {
    self->records = 0;
    fn_8006CA9C(self->names2C);
    fn_8006CA9C(self->names30);
    fn_8006CA9C(self->names3C);
    fn_8006CA9C(self->names38);
    fn_8006CA9C(self->names3C);
    fn_8001F89C(self->callers);
    clearStream(self->stream);
    self->reserve(self->_4C->capacity);
}

/* 7 bits per byte, low first, top bit set on all but the last. */
static inline igU8* writeUnsigned(igU8* p, igU32 v) {
    do {
        *p = v & 0x7F;
        v >>= 7;
        if (v)
            *p |= 0x80;
        p++;
    } while (v);
    return p;
}

/* Signed LEB128. */
static inline igU8* writeSigned(igU8* p, igS32 v) {
    igS32 sign;
    signed char signBit;
    if (v < 0) {
        sign = -1;
        signBit = 0x40;
    } else {
        sign = 0;
        signBit = 0;
    }
    for (;;) {
        *p = v & 0x7F;
        v >>= 7;
        if (v == sign) {
            if ((*p & 0x40) != signBit) {
                *p |= 0x80;
                *++p = sign & 0x7F;
            }
            break;
        }
        *p |= 0x80;
        p++;
    }
    return p + 1;
}

static inline bool isSet(igU32 mask, igS32 bit) { return (mask & (1 << bit)) != 0; }

/* Appends one request to the stream; returns the offset it starts at, or -1. */
extern "C" igS32 fn_80032AF8(Recorder* self, Request* req, igS32 depth) {
    igU8 buf[0x20];
    if (!(self->typeMask & (1 << req->type)))
        return -1;
    switch (req->type) {
    case 0xD:
        if (!(self->kindMask & (1 << req->kind)))
            return -1;
        break;
    case 0xE:
        if (!isSet(self->indexMask, req->index20))
            return -1;
        if (!(self->indexMask & (1 << req->index24)))
            return -1;
        break;
    }
    igU32 state = self->state;
    if ((state >> 1) & 1)
        return -1;
    self->state = state | 2;

    igU32 flags = 0;
    igS32 name1 = -1;
    igS32 name2;
    igS32 name3 = -1;
    igS32 name4 = -1;
    igS32 name5 = -1;
    igS32 caller = -1;
    igS32 i = 0;
    igS32 offset = self->stream->count;
    igU8* p = writeUnsigned(buf, req->type);

    if (req->text2C && *req->text2C)
        name1 = fn_8006CD3C(self->names2C, req->text2C);
    if (req->text30 && *req->text30)
        name2 = fn_8006CD3C(self->names30, req->text30);
    else
        name2 = self->context2Index;
    if (req->text34 && *req->text34)
        name3 = fn_8006CD3C(self->names34, req->text34);
    if (req->text38 && *req->text38)
        name4 = fn_8006CD3C(self->names38, req->text38);
    if (req->text40 && *req->text40)
        name5 = fn_8006CD3C(self->names3C, req->text40);
    if (depth != -1) {
        caller = self->callers->indexOf(self->walker->caller(lbl_801F4A6C, depth + 1));
        if (caller != -1)
            flags |= 0x20;
    }
    if (name1 != -1)
        flags |= 0x2;
    if (name2 != -1)
        flags |= 0x40;
    if (name3 != -1)
        flags |= 0x80;
    if (name4 != -1)
        flags |= 0x4;
    if (self->context1Index != -1)
        flags |= 0x100;
    if (name5 != -1)
        flags |= 0x8;
    if (req->value44)
        flags |= 0x10;
    if (caller != -1)
        flags |= 0x20;
    if (req->channels)
        flags |= 0x8000;

    /* p[0] is the record length, patched at the end. */
    switch (req->type) {
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC: {
        p = writeUnsigned(p + 1, flags | 1);
        igU32 address = req->address;
        p[0] = address;
        p[1] = address >> 8;
        p[2] = address >> 16;
        p[3] = address >> 24;
        p += 4;
        igS32 line = req->line;
        if (line == 0 && (req->type == 3 || req->type == 8)) {
            igS32 index = self->indexOfAddress(req->address);
            if (index != -1)
                self->lineOf(index, &line);
        }
        p = writeSigned(p, line);
        p = writeSigned(p, req->value10);
        self->note(req->address, offset);
        break;
    }
    case 0xD: {
        igS32 text = -1;
        if (req->kind)
            flags |= 0x200;
        if (req->value18)
            flags |= 0x400;
        if (req->text1C && *req->text1C) {
            text = fn_8006CD3C(self->names38, req->text1C);
            if (text != -1)
                flags |= 0x800;
        }
        p = writeUnsigned(p + 1, flags);
        if (req->kind)
            p = writeUnsigned(p, req->kind);
        if (req->value18)
            p = writeSigned(p, req->value18);
        if (text != -1)
            p = writeSigned(p, text);
        break;
    }
    case 0xE: {
        igS32 text = -1;
        if (req->index20)
            flags |= 0x1000;
        if (req->index24)
            flags |= 0x2000;
        if (req->text28 && *req->text28) {
            text = fn_8006CD3C(self->names38, req->text28);
            if (text != -1)
                flags |= 0x4000;
        }
        p = writeUnsigned(p + 1, flags);
        if (req->index20)
            p = writeUnsigned(p, req->index20);
        if (req->index24)
            p = writeSigned(p, req->index24);
        if (text != -1)
            p = writeSigned(p, text);
        break;
    }
    case 0xF:
        p = writeUnsigned(p + 1, flags);
        break;
    default:
        p = writeUnsigned(p + 1, flags);
        break;
    }

    p = writeSigned(p, self->records);
    if (name1 != -1)
        p = writeSigned(p, name1);
    if (name2 != -1)
        p = writeSigned(p, name2);
    if (name3 != -1)
        p = writeSigned(p, name3);
    if (name4 != -1)
        p = writeSigned(p, name4);
    if (self->context1Index != -1)
        p = writeSigned(p, self->context1Index);
    if (name5 != -1)
        p = writeSigned(p, name5);
    if (req->value44)
        p = writeUnsigned(p, req->value44);
    if (caller != -1)
        p = writeSigned(p, caller);
    if (req->channels) {
        p = writeUnsigned(p, req->channels);
        igU32 kind;
        do {
            kind = fn_80036EF4(req, i);
            switch (kind) {
            case 1:
                p = writeSigned(p, fn_80036F18(req, i));
                break;
            case 2:
                p = writeUnsigned(p, fn_80036F74(req, i));
                break;
            case 3: {
                const char* s = fn_80036FD0(req, i);
                if (s && *s) {
                    igS32 text = fn_8006CD3C(self->names38, s);
                    if (text != -1)
                        p = writeSigned(p, text);
                }
                break;
            }
            }
            i++;
        } while (kind != 0);
    }

    igS32 length = p - buf;
    buf[1] = (signed char)length - 2;
    {
        Stream* s = self->stream;
        if (length + s->count > s->capacity) {
            igS32 capacity = s->capacity * 2;
            if (capacity >= s->count)
                fn_800281F0(s, capacity, 1);
        }
    }
    fn_80028424(self->stream, length, buf, 1);
    self->records++;
    self->state &= ~2;

    if (self->echo && (req->type == 1 || req->type == 6)) {
        Request copy;
        fn_80036D0C(&copy, req);
        copy.type = req->type == 1 ? 2 : 7;
        self->record(&copy, depth + 1);
        fn_80036E50(&copy, -1);
    }
    return offset;
}
