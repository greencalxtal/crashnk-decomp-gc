// REL unit .text 0x171F98..0x1724B0 (whole auto/tu_171f98).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Two functions of the event pump:
//
// fn_1_171F98 (332 B): searches the event list at list->f04 for the entry
// whose +4 word equals the key of a 6-byte header. The header comes from
// fn_1_16E18C over the stream's remaining bytes (it must report more than 10
// bytes, otherwise the call returns 0). The stream end grows by that many
// bytes (clamped to the limit at +8), and the stream position advances by 24
// bits when it still fits. A hit copies the header's halfword to the entry's
// +8 and returns it; a miss runs fn_1_1720E4 and tries again.
//
// fn_1_1720E4 (972 B): reads an 8-bit command from the stream (a
// bit-reader copied from rel_1730e0). Only command 1 continues: it skips 48
// bits when they fit at +8 and reads a second command, which selects a
// handler in the global object (lbl_1_bss_49064 at +8/+0C) or resets the
// stream (+0C/+10 to 0). The list and arg parameters are never read on this
// path; retail copies them into registers and leaves them alone.
//
// fn_1_1789D0 takes one argument (the header) and writes 0 to its key and a
// halfword constant to +4; the second argument the caller sets up is ignored.
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct ListOwner;

struct Node {
    Node* next;   // 0x00
    Node* prev;   // 0x04
    void* event;  // 0x08
};

struct Holder {
    u8 pad00[4];
    ListOwner* f04;  // 0x04
};

// Bit-reader state: buffer at +4, limit and position in bits at +8/+0C,
// end (valid bits) at +10.  (Offsets: buffer 0x04, limit 0x08, pos 0x0C,
// end 0x10.)
struct Stream {
    u8 pad00[4];
    u8* buffer;  // 0x04
    u32 limit;   // 0x08
    u32 pos;     // 0x0C
    u32 end;     // 0x10
};

// Header filled by fn_1_1789D0 and fn_1_16E18C.
struct Hdr {
    u32 key;  // 0x00
    u16 f04;  // 0x04
    u16 f06;  // 0x06
};

// Entry found in the list: key compared against +4, halfword stored at +8.
struct Entry {
    u8 pad00[4];
    u32 f04;  // 0x04
    u16 f08;  // 0x08
};

struct Global {
    u8 pad00[8];
    void* f08;  // 0x08
    void* f0C;  // 0x0C
    u8 pad10[4];
    Stream* f14;  // 0x14
};

extern "C" {
void fn_1_1789D0(void* hdr);
u32 fn_1_16E18C(void* arg, u8* buf, u32 avail, void* hdr);
void fn_1_169A60(void* out, void* owner);
void fn_1_169A54(void* out, void* owner);
void fn_1_16F29C(void* a, void* stream, void* out);
void fn_1_16F5EC(void* a, void* out);
void fn_1_173BA8(void* a, void* stream);
void fn_1_1720E4(Holder* list, void* arg, Stream* stream, Hdr* out);
void* fn_1_171F98(Holder* list, void* arg, Stream* stream);
}

extern Global* lbl_1_bss_49064;

// Copy `count` bits from the stream buffer to the low bits of a word.
// Same helper as rel_1730e0.cpp; inline so mwcc inlines it at both sites like
// retail does.
static inline u32 readBits(Stream* stream, u32 count) {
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
            src = ((1 << n) - 1) & ((int)stream->buffer[inBits >> 3] >> inOff);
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

extern "C" void fn_1_1720E4(Holder* list, void* arg, Stream* stream, Hdr* out) {
    u32 cmd;
    u32 cmd2;
    Global* g;

    (void)list;
    (void)arg;

    if (stream->pos + 8 > stream->end) {
        cmd = 0;
    } else {
        cmd = readBits(stream, 8);
    }
    if (cmd != 1) {
        stream->end = 0;
        stream->pos = 0;
        return;
    }
    if (stream->pos + 48 <= stream->limit) {
        stream->pos += 48;
    }
    if (stream->pos + 8 > stream->end) {
        cmd2 = 0;
    } else {
        cmd2 = readBits(stream, 8);
    }

    g = lbl_1_bss_49064;
    switch (cmd2) {
    case 0:
        if (g->f08 != 0) {
            fn_1_16F29C(g->f08, stream, out);
            stream->end = 0;
            stream->pos = 0;
        }
        return;
    case 1:
        if (g->f0C != 0) {
            fn_1_173BA8(g->f0C, stream);
            stream->end = 0;
            stream->pos = 0;
        }
        return;
    case 12:
        if (g->f08 != 0) {
            fn_1_16F5EC(g->f08, out);
        }
        return;
    default:
        stream->end = 0;
        stream->pos = 0;
        return;
    }
}

extern "C" void* fn_1_171F98(Holder* list, void* arg, Stream* stream) {
    if (arg == 0) {
        return 0;
    }
    for (;;) {
        Hdr hdr;
        ListOwner* owner;
        Node* cur;
        Node* lim;
        Entry* found;
        u32 n;
        u32 newEnd;
        u32 newPos;

        fn_1_1789D0(&hdr);
        stream->end = 0;
        stream->pos = 0;
        n = fn_1_16E18C(arg, stream->buffer + (stream->pos >> 3), stream->limit >> 3,
                        &hdr);
        if (n <= 10) {
            return 0;
        }
        newEnd = stream->end + n * 8;
        if (newEnd <= stream->limit) {
            stream->end = newEnd;
        }

        owner = list->f04;
        fn_1_169A60(&cur, owner);
        found = 0;
        for (;;) {
            fn_1_169A54(&lim, owner);
            if (cur == lim) {
                break;
            }
            {
                Entry* ev = (Entry*)cur->event;
                if (hdr.key == ev->f04) {
                    found = ev;
                    break;
                }
            }
            cur = cur->next;
        }

        newPos = stream->pos + 24;
        if (newPos <= stream->limit) {
            stream->pos = newPos;
        }
        if (found != 0) {
            found->f08 = hdr.f04;
            return found;
        }
        fn_1_1720E4(list, arg, stream, &hdr);
    }
}
