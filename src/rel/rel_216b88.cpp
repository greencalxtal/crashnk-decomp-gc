// REL unit .text 0x216B88..0x216DDC: mutex-protected ring of 16 sound commands
// (queue constructed by fn_1_216B60). Command layout as in rel_215128.cpp.

typedef signed int s32;

struct Command {
    s32 type;               // 0x00
    s32 stream;             // 0x04
    struct Body {
        s32 arg;            // 0x08
        char name[0x400];   // 0x0C
    } body;
};

struct Queue {
    s32 read;               // 0x00
    s32 write;              // 0x04
    Command items[16];      // 0x08
    char mutex[0x18];       // 0x40C8 OSMutex
};

extern "C" {
void OSLockMutex(void* mutex);
void OSUnlockMutex(void* mutex);
}

extern "C" void fn_1_216B88(Queue* q) {
    OSLockMutex(q->mutex);
    q->read = 0;
    q->write = 0;
    OSUnlockMutex(q->mutex);
}

extern "C" bool fn_1_216BCC(Queue* q) {
    OSLockMutex(q->mutex);
    bool empty = q->read == q->write;
    OSUnlockMutex(q->mutex);
    return empty;
}

extern "C" bool fn_1_216C1C(Queue* q, const Command* cmd) {
    OSLockMutex(q->mutex);
    bool full = q->read == (q->write + 1) % 16;
    if (!full) {
        q->items[q->write] = *cmd;
        q->write = (q->write + 1) % 16;
    }
    OSUnlockMutex(q->mutex);
    return !full;
}

extern "C" bool fn_1_216D08(Queue* q, Command* out) {
    OSLockMutex(q->mutex);
    bool empty = q->write == q->read;
    if (!empty) {
        *out = q->items[q->read];
        q->read = (q->read + 1) % 16;
    }
    OSUnlockMutex(q->mutex);
    return !empty;
}
