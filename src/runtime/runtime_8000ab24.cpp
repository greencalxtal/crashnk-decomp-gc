// runtime unit .text 0x8000AB24-0x8000C41C
// MetroTRK console output, message dispatch and command handlers.
// Replies are 0x80 followed by an error code, sent with up to three tries.
// As in retail, a failed read leaves the destination uninitialised.

#include "PowerPC_EABI_Support/MetroTRK/trk_buf.h"

extern "C" {
u32 fn_8000D498();
void fn_8000D48C(u32);
void OSReport(const char*); // no varargs setup in retail
int TRKTargetStopped();
int TRKTargetContinue(void);
int fn_80009DE8(TrkBuf*, u32*);
int fn_80009EB0(TrkBuf*, u16*);
int fn_8000A320(TrkBuf*, u16);
int fn_8000A3E8(TrkBuf*, u8*, u32);
int fn_8000E2EC(TrkBuf*);
int fn_8000E324(u8, u32, u32);
u32 fn_8000E568();
void fn_8000E578(u32, u32, int);
void fn_8000E5F4(u8, int);
int fn_8000EB10(u32, u32, TrkBuf*, u32*, int);
int fn_8000EF48(u32, u32, TrkBuf*, u32*, int);
int fn_8000F0B8(u32, u32, TrkBuf*, u32*, int);
int fn_8000F584(u32, u32, TrkBuf*, u32*, int);
int fn_8000F6C4(u8*, u32, u32*, int, int);
void fn_80010548(u8);

typedef int (*TrkHandler)(TrkBuf*);
extern TrkHandler lbl_801EEA48[];
extern u32 lbl_802300C8[];

void fn_8000AB24(const char*);
int TRKDispatchMessage(TrkBuf*);
int TRKInitializeDispatcher();
void fn_8000AC48(TrkBuf*);
void fn_8000ADEC(TrkBuf*);
void fn_8000AEEC(TrkBuf*);
void fn_8000B41C(TrkBuf*);
void fn_8000B570(TrkBuf*);
void fn_8000B868(TrkBuf*);
void fn_8000BC30(TrkBuf*);
void fn_8000BFFC(TrkBuf*);
}

static inline void Append(TrkBuf* buf, u8 value) {
    u32 pos = buf->position;
    if (pos < 0x880) {
        buf->position = pos + 1;
        buf->data[pos] = value;
        buf->length++;
    }
}

static inline void Prepare(TrkBuf* buf, u8 code) {
    fn_8000A548(buf, 1);
    Append(buf, 0x80);
    Append(buf, code);
}

static inline int Send(TrkBuf* buf) {
    int tries = 3;
    int err;
    do {
        err = fn_8000999C(buf);
        tries--;
    } while (err != 0 && tries > 0);
    return err;
}

static inline int Reply(TrkBuf* buf, u8 code) {
    Prepare(buf, code);
    return Send(buf);
}

static inline int PutChar(char c) {
    char str[2];
    u32 msr = fn_8000D498();
    str[0] = c;
    str[1] = 0;
    fn_8000D48C(0);
    OSReport(str);
    fn_8000D48C(msr);
    return 0;
}

extern "C" void fn_8000AB24(const char* msg) {
    int err = 0;
    char c;
    while (err == 0 && (c = *msg++) != 0) {
        err = PutChar(c);
    }
}

extern "C" int TRKDispatchMessage(TrkBuf* buf) {
    int err = 0x500;
    u8 cmd;
    fn_8000A518(buf, 0);
    fn_80009F68(buf, &cmd);
    if (cmd < lbl_802300C8[0]) {
        err = lbl_801EEA48[cmd](buf);
    }
    return err;
}

extern "C" int TRKInitializeDispatcher() {
    lbl_802300C8[0] = 0x20;
    return 0;
}

extern "C" void fn_8000AC48(TrkBuf* buf) {
    u8 cmd = 0;
    u8 type = 0;
    u8 value = 0;
    int err;
    fn_8000A518(buf, 0);
    err = fn_80009F68(buf, &cmd);
    if (err == 0) {
        err = fn_80009F68(buf, &type);
    }
    if (err == 0) {
        err = fn_80009F68(buf, &value);
    }
    if (err != 0) {
        Reply(buf, 1);
    } else if (type == 1) {
        fn_80010548(value);
    }
    Reply(buf, 0);
}

extern "C" void fn_8000ADEC(TrkBuf* buf) {
    u8 code;
    switch (fn_8000E2EC(buf)) {
    case 0:
        code = 0;
        break;
    case 0x704:
        code = 0x21;
        break;
    case 0x705:
        code = 0x22;
        break;
    case 0x706:
        code = 0x20;
        break;
    default:
        code = 1;
        break;
    }
    Reply(buf, code);
}

extern "C" void fn_8000AEEC(TrkBuf* buf) {
    u8 cmd;
    u8 type;
    u8 option;
    u32 start;
    u32 end;
    int err;

    if (buf->length < 3) {
        Reply(buf, 2);
        return;
    }
    fn_8000A518(buf, 0);
    err = fn_80009F68(buf, &cmd);
    if (err == 0) {
        err = fn_80009F68(buf, &type);
    }
    switch (type) {
    case 0:
    case 0x10:
        if (err == 0) {
            err = fn_80009F68(buf, &option);
        }
        if (option < 1) {
            Reply(buf, 0x11);
            return;
        }
        break;
    case 1:
    case 0x11: {
        u32 pc;
        if (buf->length != 0xa) {
            Reply(buf, 2);
            return;
        }
        if (err == 0) {
            err = fn_80009DE8(buf, &start);
        }
        if (err == 0) {
            err = fn_80009DE8(buf, &end);
        }
        pc = fn_8000E568();
        if (pc < start || pc > end) {
            Reply(buf, 0x11);
            return;
        }
        break;
    }
    default:
        Reply(buf, 0x12);
        return;
    }
    if (!TRKTargetStopped()) {
        Reply(buf, 0x16);
        return;
    }
    if (Reply(buf, 0) == 0) {
        switch (type) {
        case 0:
        case 0x10:
            fn_8000E5F4(option, type == 0x10);
            break;
        case 1:
        case 0x11:
            fn_8000E578(start, end, type == 0x11);
            break;
        }
    }
}

extern "C" void fn_8000B41C(TrkBuf* buf) {
    if (!TRKTargetStopped()) {
        Reply(buf, 0x16);
    } else if (Reply(buf, 0) == 0) {
        TRKTargetContinue();
    }
}

extern "C" void fn_8000B570(TrkBuf* buf) {
    int err;
    u8 cmd;
    u8 type;
    u32 first;
    u32 last;

    if (buf->length != 0xa) {
        Reply(buf, 2);
        return;
    }
    fn_8000A518(buf, 0);
    err = fn_80009F68(buf, &cmd);
    if (err == 0) {
        err = fn_80009F68(buf, &type);
    }
    if (err == 0) {
        err = fn_80009DE8(buf, &first);
    }
    if (err == 0) {
        err = fn_80009DE8(buf, &last);
    }
    if (first > last) {
        Reply(buf, 0x13);
        return;
    }
    if (err == 0) {
        err = fn_8000E324(type, first, last);
    }
    if (err == 0) {
        Prepare(buf, 0);
    }
    if (err != 0) {
        Reply(buf, err == 0x703 ? 0x12 : 3);
    } else {
        Send(buf);
    }
}

extern "C" void fn_8000B868(TrkBuf* buf) {
    u8 cmd;
    u8 type;
    u16 first;
    u16 last;
    u32 count;
    int err;

    if (buf->length <= 6) {
        Reply(buf, 2);
        return;
    }
    fn_8000A518(buf, 0);
    err = fn_80009F68(buf, &cmd);
    if (err == 0) {
        err = fn_80009F68(buf, &type);
    }
    if (err == 0) {
        err = fn_80009EB0(buf, &first);
    }
    if (err == 0) {
        err = fn_80009EB0(buf, &last);
    }
    if (first > last) {
        Reply(buf, 0x14);
        return;
    }
    switch (type) {
    case 0:
        err = fn_8000F584(first, last, buf, &count, 0);
        break;
    case 1:
        err = fn_8000F0B8(first, last, buf, &count, 0);
        break;
    case 2:
        err = fn_8000EF48(first, last, buf, &count, 0);
        break;
    case 3:
        err = fn_8000EB10(first, last, buf, &count, 0);
        break;
    default:
        err = 0x703;
        break;
    }
    if (err == 0) {
        Prepare(buf, 0);
    }
    if (err != 0) {
        u8 code;
        switch (err) {
        case 0x703:
            code = 0x12;
            break;
        case 0x701:
            code = 0x14;
            break;
        case 0x302:
            code = 2;
            break;
        case 0x702:
            code = 0x15;
            break;
        case 0x704:
            code = 0x21;
            break;
        case 0x705:
            code = 0x22;
            break;
        case 0x706:
            code = 0x20;
            break;
        default:
            code = 3;
            break;
        }
        Reply(buf, code);
    } else {
        Send(buf);
    }
}

extern "C" void fn_8000BC30(TrkBuf* buf) {
    u8 cmd;
    u8 type;
    u16 first;
    u16 last;
    u32 count;
    int err;

    if (buf->length != 6) {
        Reply(buf, 2);
        return;
    }
    fn_8000A518(buf, 0);
    err = fn_80009F68(buf, &cmd);
    if (err == 0) {
        err = fn_80009F68(buf, &type);
    }
    if (err == 0) {
        err = fn_80009EB0(buf, &first);
    }
    if (err == 0) {
        err = fn_80009EB0(buf, &last);
    }
    if (first > last) {
        Reply(buf, 0x14);
        return;
    }
    if (err == 0) {
        Prepare(buf, 0);
    }
    switch (type & 7) {
    case 0:
        err = fn_8000F584(first, last, buf, &count, 1);
        break;
    case 1:
        err = fn_8000F0B8(first, last, buf, &count, 1);
        break;
    case 2:
        err = fn_8000EF48(first, last, buf, &count, 1);
        break;
    case 3:
        err = fn_8000EB10(first, last, buf, &count, 1);
        break;
    default:
        err = 0x703;
        break;
    }
    if (err != 0) {
        u8 code;
        switch (err) {
        case 0x703:
            code = 0x12;
            break;
        case 0x701:
            code = 0x14;
            break;
        case 0x702:
            code = 0x15;
            break;
        case 0x704:
            code = 0x21;
            break;
        case 0x705:
            code = 0x22;
            break;
        case 0x706:
            code = 0x20;
            break;
        default:
            code = 3;
            break;
        }
        Reply(buf, code);
    } else {
        Send(buf);
    }
}

extern "C" void fn_8000BFFC(TrkBuf* buf) {
    int err;
    u8 cmd;
    u8 options;
    u16 length;
    u32 address;
    u32 count;
    u8 data[0x800];

    if (buf->length <= 8) {
        Reply(buf, 2);
        return;
    }
    fn_8000A518(buf, 0);
    err = fn_80009F68(buf, &cmd);
    if (err == 0) {
        err = fn_80009F68(buf, &options);
    }
    if (err == 0) {
        err = fn_80009EB0(buf, &length);
    }
    if (err == 0) {
        err = fn_80009DE8(buf, &address);
    }
    if (options & 2) {
        Reply(buf, 0x12);
        return;
    }
    if (buf->length != length + 8 || length > 0x800) {
        Reply(buf, 0x11);
        return;
    }
    if (err == 0) {
        count = length;
        err = fn_8000A3E8(buf, data, length);
        if (err == 0) {
            err = fn_8000F6C4(data, address, &count, ((options >> 3) & 1) ^ 1, 0);
        }
        length = count;
    }
    if (err == 0) {
        Prepare(buf, 0);
    }
    if (err == 0) {
        err = fn_8000A320(buf, length);
    }
    if (err != 0) {
        u8 code;
        switch (err) {
        case 0x702:
            code = 0x15;
            break;
        case 0x700:
            code = 0x13;
            break;
        case 0x704:
            code = 0x21;
            break;
        case 0x705:
            code = 0x22;
            break;
        case 0x706:
            code = 0x20;
            break;
        default:
            code = 3;
            break;
        }
        Reply(buf, code);
    } else {
        Send(buf);
    }
}
