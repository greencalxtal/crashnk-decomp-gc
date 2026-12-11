// REL unit .text 0x16C1C8..0x16C620.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Event-list pump of the VV file/event system, a sibling of fn_1_1730E0
// (src/rel/rel_1730e0.cpp): it keeps a bit-reader over a byte buffer
// (position/end at +0xC/+0x10 of the stream), pulls 8-bit command codes
// (byte-swapped after the bit copy), and dispatches them through the jump
// table at jumptable_1_data_1E1D0: 0/12 reset the reader and fetch the next
// event, 1 and the out-of-range codes reset and return 0, 2/4/5/6/7..10 run
// the per-command handlers and then re-align the bit position, 3 reads one
// more code into self+8 and returns 0, 11 runs its handler without re-aligning.
// The global lbl_1_bss_49064 holds the object with the stream at +0x14 and a
// context word at +0x9EC. Names are local placeholders: only offsets, call
// targets and the jump-table mapping are verified from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

extern "C" {
void* fn_1_171F98(void* list, void* arg, void* stream);
u32 fn_1_170480(void* event, void* stream);
void fn_1_16C620(void* self, void* stream, void* event);
void fn_1_16CF00(void* self, void* stream, void* event, void* context);
void fn_1_16D574(void* self, void* stream);
void fn_1_16D984(void* self, void* stream);
void fn_1_16DCE0(void* self, void* event, void* stream);
void fn_1_1719B0(void* event, s32 command, u8 flag, void* stream);
}

struct Stream {
    u8 pad00[4];
    u8* buffer;  // 0x04
    u8 pad08[4];
    u32 pos;  // 0x0C
    u32 end;  // 0x10
};

struct Global {
    u8 pad00[0x14];
    Stream* f14;  // 0x14
    u8 pad18[0x9EC - 0x18];
    void* f9EC;  // 0x9EC
};

struct Event {
    u8 pad00[0x28];
    u8 f28;  // 0x28
};

struct Self {
    u8 pad00[4];
    s32 f04;  // 0x04
    u32 f08;  // 0x08
    void* f10;  // 0x10
    void* f14;  // 0x14
    u8 pad18[0x24 - 0x14];
    void* f24;  // 0x24
    u8 f28;     // 0x28
};

extern Global* lbl_1_bss_49064;

// Copy `count` bits from the stream buffer to the low bits of a word.
static __inline u32 readBits(Stream* stream, u32 count) {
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

extern "C" int fn_1_16C1C8(Self* self) {
    Stream* stream = lbl_1_bss_49064->f14;
    void* context = lbl_1_bss_49064->f9EC;
    for (;;) {
        void* event;
        stream->end = 0;
        stream->pos = 0;
        event = fn_1_171F98(self->f10, self->f14, stream);
        if (event == 0) {
            return 1;
        }
        if (fn_1_170480(event, stream) == 0) {
            continue;
        }
        for (;;) {
            u32 command;
            if (stream->end - stream->pos < 8) {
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
            case 0:
            case 12:
                stream->end = 0;
                stream->pos = 0;
                goto refill;
            case 1:
                stream->end = 0;
                stream->pos = 0;
                return 0;
            case 2:
                fn_1_16C620(self, stream, event);
                goto align;
            case 3:
                if (stream->pos + 8 > stream->end) {
                    self->f08 = 0;
                } else {
                    self->f08 = readBits(stream, 8);
                }
                return 0;
            case 4:
                fn_1_16CF00(self, stream, event, context);
                goto align;
            case 5:
                fn_1_16D574(self, stream);
                goto align;
            case 6:
                fn_1_16D984(self, stream);
                goto align;
            case 7:
            case 8:
            case 9:
            case 10: {
                Event* ev = (Event*)event;
                fn_1_1719B0(ev, command, self->f28, stream);
                if (ev->f28 != 0 && self->f04 == 3) {
                    self->f04 = 4;
                    self->f24 = context;
                }
                goto align;
            }
            case 11:
                fn_1_16DCE0(self, event, stream);
                goto refill;
            default:
                stream->end = 0;
                stream->pos = 0;
                return 0;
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
        }
        refill:;
        }
    }
}
