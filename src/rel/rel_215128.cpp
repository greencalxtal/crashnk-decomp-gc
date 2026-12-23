// REL unit .text 0x215128..0x2152B0: entry point of the music stream thread.
// Until lbl_1_bss_5D568 is set it polls every stream (fn_1_215FF8), runs the
// queued commands and sleeps 0.1 s; then it ends its own thread.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

#include "ig/ig_object.h"

struct Stream {
    igU8 _00[0x17C];
};

class StreamList : public igContainer {
public:
    Stream* items;          // 0x10
};

struct AramHeap {
    igU32 cur;
    igU32 end;
};

enum { CMD_OPEN, CMD_CLOSE, CMD_PLAY, CMD_STOP, CMD_VOLUME };

struct Command {
    igS32 type;             // 0x00
    igS32 stream;           // 0x04
    igS32 arg;              // 0x08 owner, or volume
    char name[0x400];       // 0x0C
};

struct Manager {
    igU8 _00[0x2C];
    AramHeap heap;          // 0x2C
    igObject* thread;       // 0x34
    StreamList* streams;    // 0x38
    igU8 queue[4];          // 0x3C
};

class Thread : public igObject {
public:
    virtual void v50();
    virtual igResult join(igObject* thread);            // 0x54
    virtual igResult sleep(igS32 sec, igS32 nsec);      // 0x58
    virtual void exit(igS32 code);                      // 0x5C
};

class ThreadManager : public igObject {
public:
    virtual Thread* current();                          // 0x50
};

struct ThreadManagerRef {
    ThreadManager* _p;
};

extern "C" {
extern ThreadManagerRef lbl_80233C80;
extern Manager* lbl_1_bss_5D550;
extern volatile igU8 lbl_1_bss_5D568;   // stop request

void fn_1_215FF8(Stream* stream, AramHeap* heap);
void fn_1_2161DC(Stream* stream, const char* name, igS32 owner, AramHeap* heap);
void fn_1_216860(Stream* stream);
void fn_1_21690C(Stream* stream, igS32 volume);
void fn_1_2169C4(Stream* stream);
void fn_1_216AE8(Stream* stream, igS32 volume);
bool fn_1_216D08(void* queue, Command* out);

static inline void execute(Manager* self, StreamList* streams, const Command& cmd) {
    Stream* stream = &streams->items[cmd.stream];
    switch (cmd.type) {
    case CMD_OPEN:
        fn_1_2161DC(stream, cmd.name, cmd.arg, &self->heap);
        break;
    case CMD_CLOSE:
        fn_1_216860(stream);
        break;
    case CMD_PLAY:
        fn_1_21690C(stream, cmd.arg);
        break;
    case CMD_STOP:
        fn_1_2169C4(stream);
        break;
    case CMD_VOLUME:
        fn_1_216AE8(stream, cmd.arg);
        break;
    }
}

int fn_1_215128() {
    Manager* self = lbl_1_bss_5D550;
    StreamList* streams = self->streams;
    Command cmd;
    while (!lbl_1_bss_5D568) {
        igS32 n = streams->_08;
        for (igS32 i = 0; i < n; i++)
            fn_1_215FF8(&streams->items[i], &self->heap);
        while (fn_1_216D08(self->queue, &cmd)) {
            execute(self, streams, cmd);
        }
        lbl_80233C80._p->current()->sleep(0, 100000000);
    }
    lbl_80233C80._p->current()->exit(0);
    return 0;
}

}
