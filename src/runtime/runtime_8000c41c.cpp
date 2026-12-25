// runtime unit .text 0x8000C41C-0x8000D48C
// MetroTRK msghndlr: the debugger command handlers and their replies.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct TRKBuffer {
    u32 mutex;
    u32 inUse;
    u32 length;
    u32 position;
    u8 data[0x880];
};

struct TRKEvent {
    u8 type;
    u32 id;
    int msgBufID;
};

extern "C" {
int fn_8000999C(TRKBuffer* b);                       // send message
void fn_8000A518(TRKBuffer* b, u32 pos);             // set position
void fn_8000A548(TRKBuffer* b, int keepData);        // reset buffer
int fn_80009F68(TRKBuffer* b, u8* out);              // read u8
int fn_80009EB0(TRKBuffer* b, u16* out);             // read u16
int fn_80009DE8(TRKBuffer* b, u32* out);             // read u32
int fn_8000A320(TRKBuffer* b, u16 val);              // append u16
int fn_8000A474(TRKBuffer* b, const u8* data, int n);  // append bytes
int fn_8000F6C4(void* data, u32 start, u32* length, int accessType, int read);
int fn_8000E9E4(u8* versions);
int fn_8000EA44(u8* supportMask);
int fn_8000EAE8(u8* cpuType);
void fn_800051C0(void);
void fn_80009614(TRKEvent* event, int type);
void fn_8000962C(TRKEvent* event);
extern u32 lbl_802300D0[];  // TRK connected flag
}

static inline int Append1(TRKBuffer* b, u8 val) {
    if (b->position >= 0x880) {
        return 0x301;
    }
    b->data[b->position++] = val;
    b->length++;
    return 0;
}

static inline int Send(TRKBuffer* b) {
    int err;
    int tries = 3;
    do {
        err = fn_8000999C(b);
        tries--;
    } while (err != 0 && tries > 0);
    return err;
}

static inline int Reply(TRKBuffer* b, u8 error) {
    fn_8000A548(b, 1);
    Append1(b, 0x80);
    Append1(b, error);
    return Send(b);
}

// read memory
extern "C" int fn_8000C41C(TRKBuffer* b) {
    u8 data[0x800];
    u32 start;
    u32 tempLength;
    u16 length;
    u8 command;
    u8 options;
    u8 error;
    int err;

    if (b->length != 8) {
        fn_8000A548(b, 1);
        Append1(b, 0x80);
        Append1(b, 2);
        return Send(b);
    }
    fn_8000A518(b, 0);
    err = fn_80009F68(b, &command);
    if (err == 0) {
        err = fn_80009F68(b, &options);
    }
    if (err == 0) {
        err = fn_80009EB0(b, &length);
    }
    if (err == 0) {
        err = fn_80009DE8(b, &start);
    }
    if (options & 2) {
        return Reply(b, 0x12);
    }
    if (length > 0x800) {
        return Reply(b, 0x11);
    }
    fn_8000A548(b, 1);
    Append1(b, 0x80);
    Append1(b, 0);
    if (err == 0) {
        tempLength = length;
        err = fn_8000F6C4(data, start, &tempLength, (options & 8) ? 0 : 1, 1);
        length = tempLength;
        if (err == 0) {
            err = fn_8000A320(b, length);
        }
        if (err == 0) {
            err = fn_8000A474(b, data, tempLength);
        }
    }
    if (err == 0) {
        return Send(b);
    }
    switch (err) {
    case 0x702:
        error = 0x15;
        break;
    case 0x700:
        error = 0x13;
        break;
    case 0x704:
        error = 0x21;
        break;
    case 0x705:
        error = 0x22;
        break;
    case 0x706:
        error = 0x20;
        break;
    default:
        error = 3;
        break;
    }
    return Reply(b, error);
}

// versions
extern "C" int fn_8000C82C(TRKBuffer* b) {
    u8 v[8];
    int err;

    if (b->length != 1) {
        return Reply(b, 2);
    }
    fn_8000A548(b, 1);
    Append1(b, 0x80);
    Append1(b, 0);
    err = fn_8000E9E4(v);
    if (err == 0) {
        err = Append1(b, v[0]);
    }
    if (err == 0) {
        err = Append1(b, v[1]);
    }
    if (err == 0) {
        err = Append1(b, v[2]);
    }
    if (err == 0) {
        err = Append1(b, v[3]);
    }
    if (err == 0) {
        err = Append1(b, v[4]);
    }
    if (err == 0) {
        err = Append1(b, v[5]);
    }
    if (err == 0) {
        err = Append1(b, v[6]);
    }
    if (err != 0) {
        return Reply(b, 3);
    }
    return Send(b);
}

// support mask
extern "C" int fn_8000CBC4(TRKBuffer* b) {
    u8 mask[0x20];
    int err;

    if (b->length != 1) {
        return Reply(b, 2);
    }
    fn_8000A548(b, 1);
    Append1(b, 0x80);
    Append1(b, 0);
    err = fn_8000EA44(mask);
    if (err == 0) {
        err = fn_8000A474(b, mask, 0x20);
    }
    if (err == 0) {
        err = Append1(b, 2);
    }
    if (err != 0) {
        return Reply(b, 3);
    }
    return Send(b);
}

// CPU type
extern "C" int fn_8000CDF4(TRKBuffer* b) {
    u8 type[8];
    int err;

    if (b->length != 1) {
        return Reply(b, 2);
    }
    fn_8000A548(b, 1);
    Append1(b, 0x80);
    Append1(b, 0);
    err = fn_8000EAE8(type);
    if (err == 0) {
        err = Append1(b, type[0]);
    }
    if (err == 0) {
        err = Append1(b, type[1]);
    }
    if (err == 0) {
        err = Append1(b, type[2]);
    }
    if (err == 0) {
        err = Append1(b, type[3]);
    }
    if (err != 0) {
        return Reply(b, 3);
    }
    return Send(b);
}

extern "C" int fn_8000D0CC(TRKBuffer* b) {
    Reply(b, 0);
    fn_800051C0();
    return 0;
}

// connect
extern "C" int fn_8000D184(TRKBuffer* b) {
    int err;
    TRKEvent event;

    lbl_802300D0[0] = 0;
    err = Reply(b, 0);
    if (err == 0) {
        fn_80009614(&event, 1);
        fn_8000962C(&event);
    }
    return err;
}

// disconnect
extern "C" int fn_8000D268(TRKBuffer* b) {
    lbl_802300D0[0] = 1;
    return Reply(b, 0);
}

extern "C" int fn_8000D324(TRKBuffer* b) {
    fn_8000A548(b, 1);
    Append1(b, 0x80);
    Append1(b, 0x10);
    return Send(b);
}

extern "C" int fn_8000D3D4(TRKBuffer* b, u8 command, u8 error) {
    fn_8000A548(b, 1);
    Append1(b, command);
    Append1(b, error);
    return Send(b);
}
