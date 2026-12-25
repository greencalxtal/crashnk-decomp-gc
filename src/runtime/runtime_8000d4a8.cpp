// runtime unit .text 0x8000D4A8-0x8000DD68
// MetroTRK support requests: file access on the host.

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

extern "C" {
int fn_8000999C(TRKBuffer* b);                       // send message
void fn_8000A518(TRKBuffer* b, u32 pos);             // set position
int fn_8000A618(int* id, TRKBuffer** out);           // get free buffer
void fn_8000A588(int id);                            // release buffer
void* TRKGetBuffer(int id);
int fn_8000A868(void);                               // test for packet
void fn_8000A780(int id);                            // process input
int fn_80009F68(TRKBuffer* b, u8* out);              // read u8
int fn_80009EB0(TRKBuffer* b, u16* out);             // read u16
int fn_80009DE8(TRKBuffer* b, u32* out);             // read u32
int fn_80009C68(TRKBuffer* b, u8* out, int n);       // read bytes
int fn_8000A248(TRKBuffer* b, u32 val);              // append u32
int fn_8000A320(TRKBuffer* b, u16 val);              // append u16
int fn_8000A0E4(TRKBuffer* b, const void* data, int n);  // append bytes
unsigned long strlen(const char*);
int fn_8000D900(TRKBuffer* b, int* replyId, u32 minLength, int retries, int timeout);
}

static inline int Append1(TRKBuffer* b, u8 val) {
    if (b->position >= 0x880) {
        return 0x301;
    }
    b->data[b->position++] = val;
    b->length++;
    return 0;
}

// position file
extern "C" int fn_8000D4A8(u32 handle, u32* position, u8 mode, u8* ioResult) {
    int replyId;
    int id;
    TRKBuffer* b;
    TRKBuffer* reply;
    int err;

    err = fn_8000A618(&id, &b);
    if (err == 0) {
        err = Append1(b, 0xD4);
    }
    if (err == 0) {
        err = fn_8000A248(b, handle);
    }
    if (err == 0) {
        err = fn_8000A248(b, *position);
    }
    if (err == 0) {
        err = Append1(b, mode);
    }
    if (err == 0) {
        *ioResult = 0;
        err = fn_8000D900(b, &replyId, 3, 3, 0);
        if (err == 0) {
            reply = (TRKBuffer*)TRKGetBuffer(replyId);
            fn_8000A518(reply, 2);
        }
        if (err == 0) {
            err = fn_80009F68(reply, ioResult);
        }
        if (err == 0) {
            err = fn_80009DE8(reply, position);
        } else {
            *position = 0xFFFFFFFF;
        }
        fn_8000A588(replyId);
    }
    fn_8000A588(id);
    return err;
}

// close file
extern "C" int fn_8000D638(u32 handle, u8* ioResult) {
    int replyId;
    int id;
    TRKBuffer* b;
    TRKBuffer* reply;
    int err;

    err = fn_8000A618(&id, &b);
    if (err == 0) {
        err = Append1(b, 0xD3);
    }
    if (err == 0) {
        err = fn_8000A248(b, handle);
    }
    if (err == 0) {
        *ioResult = 0;
        err = fn_8000D900(b, &replyId, 3, 3, 0);
        if (err == 0) {
            reply = (TRKBuffer*)TRKGetBuffer(replyId);
            fn_8000A518(reply, 2);
        }
        if (err == 0) {
            err = fn_80009F68(reply, ioResult);
        }
        fn_8000A588(replyId);
    }
    fn_8000A588(id);
    return err;
}

// open file
extern "C" int fn_8000D758(const char* path, u8 mode, u32* handle, u8* ioResult) {
    int replyId;
    int id;
    TRKBuffer* b;
    TRKBuffer* reply;
    int err;

    *handle = 0;
    err = fn_8000A618(&id, &b);
    if (err == 0) {
        err = Append1(b, 0xD2);
    }
    if (err == 0) {
        err = Append1(b, mode);
    }
    if (err == 0) {
        err = fn_8000A320(b, strlen(path) + 1);
    }
    if (err == 0) {
        err = fn_8000A0E4(b, path, strlen(path) + 1);
    }
    if (err == 0) {
        *ioResult = 0;
        err = fn_8000D900(b, &replyId, 7, 3, 0);
        if (err == 0) {
            reply = (TRKBuffer*)TRKGetBuffer(replyId);
            fn_8000A518(reply, 2);
        }
        if (err == 0) {
            err = fn_80009F68(reply, ioResult);
        }
        if (err == 0) {
            err = fn_80009DE8(reply, handle);
        }
        fn_8000A588(replyId);
    }
    fn_8000A588(id);
    return err;
}

// send a request and wait for its reply
extern "C" int fn_8000D900(TRKBuffer* b, int* replyId, u32 minLength, int retries, int timeout) {
    TRKBuffer* reply;
    u8 command;
    u8 error;
    int err = 0;
    int bad = 1;
    u32 count;
    int tries = retries + 1;

    *replyId = -1;
    while (tries != 0 && *replyId == -1 && err == 0) {
        err = fn_8000999C(b);
        if (err == 0) {
            if (timeout) {
                count = 0;
            }
            for (;;) {
                do {
                    *replyId = fn_8000A868();
                } while (*replyId == -1 && (!timeout || ++count < 0x4C4B3EC));
                if (*replyId == -1) {
                    break;
                }
                bad = 0;
                reply = (TRKBuffer*)TRKGetBuffer(*replyId);
                fn_8000A518(reply, 0);
                err = fn_80009F68(reply, &command);
                if (err != 0 || command >= 0x80) {
                    break;
                }
                fn_8000A780(*replyId);
                *replyId = -1;
            }
            if (*replyId != -1) {
                if (reply->length < minLength) {
                    bad = 1;
                }
                if (err == 0 && !bad) {
                    err = fn_80009F68(reply, &error);
                }
                if (err == 0 && !bad) {
                    if (command != 0x80 || error != 0) {
                        bad = 1;
                    }
                }
                if (err != 0 || bad) {
                    fn_8000A588(*replyId);
                    *replyId = -1;
                }
            }
        }
        tries--;
    }
    if (*replyId == -1) {
        err = 0x800;
    }
    return err;
}

// read or write a file in blocks of at most 0x800 bytes
extern "C" int fn_8000DAA4(u32 handle, u8* data, u32* count, u8* ioResult, int needReply, int read) {
    int replyId;
    int id;
    TRKBuffer* b;
    TRKBuffer* reply;
    u16 length;
    u8 io;
    u32 done;
    u32 n;
    int exit;
    int err;

    if (data == 0 || *count == 0) {
        return 2;
    }
    *ioResult = 0;
    exit = 0;
    done = 0;
    err = 0;
    while (!exit && done < *count && err == 0 && *ioResult == 0) {
        n = *count - done > 0x800 ? 0x800 : *count - done;
        err = fn_8000A618(&id, &b);
        if (err == 0) {
            err = Append1(b, read ? 0xD1 : 0xD0);
        }
        if (err == 0) {
            err = fn_8000A248(b, handle);
        }
        if (err == 0) {
            err = fn_8000A320(b, n);
        }
        if (!read && err == 0) {
            err = fn_8000A0E4(b, data + done, n);
        }
        if (err == 0) {
            if (needReply) {
                length = 0;
                io = 0;
                err = fn_8000D900(b, &replyId, 5, 3, !(read && handle == 0));
                if (err == 0) {
                    reply = (TRKBuffer*)TRKGetBuffer(replyId);
                    fn_8000A518(reply, 2);
                }
                if (err == 0) {
                    err = fn_80009F68(reply, &io);
                }
                if (err == 0) {
                    err = fn_80009EB0(reply, &length);
                }
                if (read && err == 0) {
                    if (reply->length != length + 5) {
                        length = reply->length - 5;
                        if (io == 0) {
                            io = 1;
                        }
                    }
                    if (length <= n) {
                        err = fn_80009C68(reply, data + done, length);
                    }
                }
                if (length != n) {
                    if (!read || length >= n) {
                        if (io == 0) {
                            io = 1;
                        }
                    }
                    n = length;
                    exit = 1;
                }
                *ioResult = io;
                fn_8000A588(replyId);
            } else {
                err = fn_8000999C(b);
            }
        }
        fn_8000A588(id);
        done += n;
    }
    *count = done;
    return err;
}
