// MetroTRK nubinit.c (TRKInitializeNub), msg.c (fn_8000999C) and msgbuf.c,
// .text 0x80009864..0x8000A588. Functions are listed last-to-first
// (-inline auto,deferred reverses them).

#include "types.h"

#define kMessageBufferSize 0x880

typedef struct TRKBuffer {
    u32 mutex;    // 0x00
    u32 isInUse;  // 0x04
    u32 length;   // 0x08
    u32 position; // 0x0C
    u8 data[kMessageBufferSize];
} TRKBuffer;

extern "C" {
extern int gTRKBigEndian;
extern void* gTRKInputPendingPtr;
void* fn_80003238(void* dst, int c, u32 n);           // TRK_memset
void* fn_80003268(void* dst, const void* src, u32 n); // TRK_memcpy
int fn_80010258(int c);                                // put a byte on the debug link
int fn_80010280(void);                                 // flush the debug link
void usr_put_initialize(void);
int TRKInitializeEventQueue(void);
int TRKInitializeMessageBuffers(void);
int TRKInitializeDispatcher(void);
int InitializeProgramEndTrap(void);
int TRKInitializeIntDrivenUART(u32 baud, u32 a, u32 b, void** inputPending);
void TRKTargetSetInputPendingPtr(void* ptr);
int TRKInitializeSerialHandler(void);
int TRKInitializeTarget(void);

int TRKInitializeNub(void);
int fn_8000999C(TRKBuffer* msg);
int fn_80009B78(TRKBuffer* buffer, u32* data, int count);
int fn_80009C68(TRKBuffer* buffer, u8* data, int count);
int fn_80009D00(TRKBuffer* buffer, u64* data);
int fn_80009DE8(TRKBuffer* buffer, u32* data);
int fn_80009EB0(TRKBuffer* buffer, u16* data);
int fn_80009F68(TRKBuffer* buffer, u8* data);
int fn_80009FE8(TRKBuffer* buffer, const u32* data, int count);
int fn_8000A0E4(TRKBuffer* buffer, const u8* data, int count);
int fn_8000A14C(TRKBuffer* buffer, u64 data);
int fn_8000A248(TRKBuffer* buffer, u32 data);
int fn_8000A320(TRKBuffer* buffer, u16 data);
int fn_8000A3E8(TRKBuffer* buffer, void* data, u32 length);
int fn_8000A474(TRKBuffer* buffer, const void* data, u32 length);
int fn_8000A518(TRKBuffer* buffer, u32 position);
void fn_8000A548(TRKBuffer* buffer, u8 keepData);
}

// TRKResetBuffer
extern "C" void fn_8000A548(TRKBuffer* buffer, u8 keepData) {
    buffer->length = 0;
    buffer->position = 0;
    if (!keepData) {
        fn_80003238(buffer->data, 0, kMessageBufferSize);
    }
}

// TRKSetBufferPosition
extern "C" int fn_8000A518(TRKBuffer* buffer, u32 position) {
    int err = 0;

    if (position > kMessageBufferSize) {
        err = 0x301;
    } else {
        buffer->position = position;
        if (position > buffer->length) {
            buffer->length = position;
        }
    }
    return err;
}

// TRKAppendBuffer
extern "C" int fn_8000A474(TRKBuffer* buffer, const void* data, u32 length) {
    int err = 0;
    u32 bytesLeft;

    if (length == 0) {
        return 0;
    }
    bytesLeft = kMessageBufferSize - buffer->position;
    if (bytesLeft < length) {
        err = 0x301;
        length = bytesLeft;
    }
    if (length == 1) {
        buffer->data[buffer->position] = *(const u8*)data;
    } else {
        fn_80003268(buffer->data + buffer->position, data, length);
    }
    buffer->position += length;
    buffer->length = buffer->position;
    return err;
}

// TRKReadBuffer
extern "C" int fn_8000A3E8(TRKBuffer* buffer, void* data, u32 length) {
    int err = 0;
    u32 bytesLeft;

    if (length == 0) {
        return 0;
    }
    bytesLeft = buffer->length - buffer->position;
    if (length > bytesLeft) {
        err = 0x302;
        length = bytesLeft;
    }
    fn_80003268(data, buffer->data + buffer->position, length);
    buffer->position += length;
    return err;
}

// Copies the value in wire (big-endian) order, whatever the host order is.
static inline void SwapBytes(u8* dst, const u8* src, int size) {
    int i;
    for (i = 0; i < size; i++) {
        dst[i] = src[size - 1 - i];
    }
}

// TRKAppendBuffer1_ui16
extern "C" int fn_8000A320(TRKBuffer* buffer, u16 data) {
    u8* src;
    u8 swapped[2];

    if (gTRKBigEndian) {
        src = (u8*)&data;
    } else {
        src = swapped;
        SwapBytes(swapped, (u8*)&data, sizeof(data));
    }
    return fn_8000A474(buffer, src, sizeof(data));
}

// TRKAppendBuffer1_ui32
extern "C" int fn_8000A248(TRKBuffer* buffer, u32 data) {
    u8* src;
    u8 swapped[4];

    if (gTRKBigEndian) {
        src = (u8*)&data;
    } else {
        src = swapped;
        SwapBytes(swapped, (u8*)&data, sizeof(data));
    }
    return fn_8000A474(buffer, src, sizeof(data));
}

// TRKAppendBuffer1_ui64
extern "C" int fn_8000A14C(TRKBuffer* buffer, u64 data) {
    u8* src;
    u8 swapped[8];

    if (gTRKBigEndian) {
        src = (u8*)&data;
    } else {
        src = swapped;
        SwapBytes(swapped, (u8*)&data, sizeof(data));
    }
    return fn_8000A474(buffer, src, sizeof(data));
}

// TRKAppendBuffer_ui8
extern "C" int fn_8000A0E4(TRKBuffer* buffer, const u8* data, int count) {
    int err = 0;
    int i;

    for (i = 0; err == 0 && i < count; i++) {
        u8 c = data[i];
        if (buffer->position >= kMessageBufferSize) {
            err = 0x301;
        } else {
            buffer->data[buffer->position++] = c;
            buffer->length++;
            err = 0;
        }
    }
    return err;
}

// TRKAppendBuffer_ui32
extern "C" int fn_80009FE8(TRKBuffer* buffer, const u32* data, int count) {
    int err = 0;
    int i;

    for (i = 0; err == 0 && i < count; i++) {
        err = fn_8000A248(buffer, data[i]);
    }
    return err;
}

// TRKReadBuffer1_ui8
extern "C" int fn_80009F68(TRKBuffer* buffer, u8* data) {
    return fn_8000A3E8(buffer, data, 1);
}

// TRKReadBuffer1_ui16
extern "C" int fn_80009EB0(TRKBuffer* buffer, u16* data) {
    int err;
    u8* dst;
    u8 swapped[2];

    if (gTRKBigEndian) {
        dst = (u8*)data;
    } else {
        dst = swapped;
    }
    err = fn_8000A3E8(buffer, dst, sizeof(*data));
    if (!gTRKBigEndian && err == 0) {
        SwapBytes((u8*)data, dst, sizeof(*data));
    }
    return err;
}

// TRKReadBuffer1_ui32
extern "C" int fn_80009DE8(TRKBuffer* buffer, u32* data) {
    int err;
    u8* dst;
    u8 swapped[4];

    if (gTRKBigEndian) {
        dst = (u8*)data;
    } else {
        dst = swapped;
    }
    err = fn_8000A3E8(buffer, dst, sizeof(*data));
    if (!gTRKBigEndian && err == 0) {
        SwapBytes((u8*)data, dst, sizeof(*data));
    }
    return err;
}

// TRKReadBuffer1_ui64
extern "C" int fn_80009D00(TRKBuffer* buffer, u64* data) {
    int err;
    u8* dst;
    u8 swapped[8];

    if (gTRKBigEndian) {
        dst = (u8*)data;
    } else {
        dst = swapped;
    }
    err = fn_8000A3E8(buffer, dst, sizeof(*data));
    if (!gTRKBigEndian && err == 0) {
        SwapBytes((u8*)data, dst, sizeof(*data));
    }
    return err;
}

// TRKReadBuffer_ui8
extern "C" int fn_80009C68(TRKBuffer* buffer, u8* data, int count) {
    int err = 0;
    int i;

    for (i = 0; err == 0 && i < count; i++) {
        err = fn_8000A3E8(buffer, &data[i], 1);
    }
    return err;
}

// TRKReadBuffer_ui32
extern "C" int fn_80009B78(TRKBuffer* buffer, u32* data, int count) {
    int err = 0;
    int i;

    for (i = 0; err == 0 && i < count; i++) {
        err = fn_80009DE8(buffer, &data[i]);
    }
    return err;
}

// Writes one byte of a frame, escaping the flag (0x7E) and escape (0x7D) bytes.
static inline int PutEscaped(u8 c) {
    int err;

    if (c == 0x7E || c == 0x7D) {
        err = fn_80010258(0x7D);
        c ^= 0x20;
        if (err != 0) {
            return err;
        }
    }
    return fn_80010258((s8)c);
}

// TRKMessageSend: HDLC-like frame 7E, data, inverted byte sum, 7E.
extern "C" int fn_8000999C(TRKBuffer* msg) {
    u8 sum = 0;
    u32 i;
    int err;

    for (i = 0; i < msg->length; i++) {
        sum += msg->data[i];
    }
    sum ^= 0xFF;

    err = fn_80010258(0x7E);
    if (err == 0) {
        for (i = 0; i < msg->length; i++) {
            err = PutEscaped(msg->data[i]);
            if (err != 0) {
                break;
            }
        }
    }
    if (err == 0) {
        err = PutEscaped(sum);
    }
    if (err == 0) {
        err = fn_80010258(0x7E);
    }
    if (err == 0) {
        err = fn_80010280();
    }
    return err;
}

extern "C" int TRKInitializeNub(void) {
    int ret = 0;
    union {
        u8 bytes[4];
        u32 word;
    } test;
    int uartErr;

    // Host byte order probe: this is the one place that depends on it on purpose.
    test.bytes[0] = 0x12;
    test.bytes[1] = 0x34;
    test.bytes[2] = 0x56;
    test.bytes[3] = 0x78;
    gTRKBigEndian = 1;
    if (test.word == 0x12345678) {
        gTRKBigEndian = 1;
    } else if (test.word == 0x78563412) {
        gTRKBigEndian = 0;
    } else {
        ret = 1;
    }

    if (ret == 0) usr_put_initialize();
    if (ret == 0) ret = TRKInitializeEventQueue();
    if (ret == 0) ret = TRKInitializeMessageBuffers();
    if (ret == 0) ret = TRKInitializeDispatcher();
    InitializeProgramEndTrap();
    if (ret == 0) {
        uartErr = TRKInitializeIntDrivenUART(0xE100, 1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (uartErr != 0) ret = uartErr;
    }
    if (ret == 0) ret = TRKInitializeSerialHandler();
    if (ret == 0) ret = TRKInitializeTarget();
    return ret;
}
