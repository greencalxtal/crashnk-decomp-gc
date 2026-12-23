// REL unit .text 0x2153D4..0x215618: GameCube sound manager, set-up and
// shutdown.
//   fn_1_2153D4: sizes the stream list like the channel list, inits a stream.
//   fn_1_21545C: starts ARAM, AI, AX and MIX, uploads a silent 0x100 byte ARAM
//     block and starts the effects and the stream thread.
//   fn_1_2155B8: undoes all of it.
//
// Names are local placeholders except the SDK ones: only offsets, slots and
// call targets are verified from retail.

#include "ig/ig_object.h"

extern "C" void fn_800282F4(void* list, igS32 count, igS32 elementSize);

struct Stream {
    igU8 _00[0x17C];
};

class StreamList : public igContainer {
public:
    void setCount(igS32 n) {
        if (n < 0)
            return;
        if (n <= _0C)
            _08 = n;
        else
            fn_800282F4(this, n, sizeof(Stream));
    }

    Stream* items;          // 0x10
};

struct AramHeap {
    igU32 cur;
    igU32 end;
};

class MemPool : public igObject {
public:
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void vB0(); virtual void vB4();
    virtual void* allocAligned(igU32 size, igU32 align);    // 0xB8
    virtual void vBC(); virtual void vC0(); virtual void vC4(); virtual void vC8();
    virtual void vCC(); virtual void vD0(); virtual void vD4(); virtual void vD8();
    virtual void vDC(); virtual void vE0();
    virtual void free(void* p);                             // 0xE4
};

class Manager : public igObject {
public:
    igU32 flags;            // 0x08, bit 0: running
    igU32 _0C;
    void* effects;          // 0x10
    igU8 _14[0x8];
    igContainer* channels;  // 0x1C
    MemPool* pool;          // 0x20
    igU32 _24;
    igU32 silence;          // 0x28, ARAM address
    AramHeap heap;          // 0x2C
    igObject* thread;       // 0x34
    StreamList* streams;    // 0x38
};

extern "C" {
extern Manager* lbl_1_bss_5D550;
extern igU32 lbl_1_bss_5D570[4];        // ARAM allocator stack

igU32 ARInit(igU32* stack, igU32 entries);
void ARQInit();
void ARReset();
void AIInit(igU8* stack);
void MIXInit();
void MIXSetSoundMode(igU32 mode);
void AXRegisterCallback(void (*callback)());
void AXSetCompressor(igU32 on);
void AXSetMode(igU32 mode);
igU32 OSGetSoundMode();
void* memset(void* dst, int value, igSize size);
void fn_80177E28();                     // AXInit
void fn_8016B44C();                     // MIXQuit
void fn_80177E64();                     // AXQuit
void fn_80175B58();                     // AIReset
void fn_80177CC0();                     // ARQReset

bool fn_1_213220(Manager* self);
void fn_1_213380(Manager* self);
void fn_1_2152B0();
bool fn_1_2156E8(Manager* self);
void fn_1_21584C(Manager* self);
igU32 fn_1_215A04(AramHeap* heap, igU32 size);
void fn_1_215A34(AramHeap* heap, igU32 aram, igU32 size);
void fn_1_215A44(AramHeap* heap, igU32 dst, void* src, igU32 size);
void fn_1_215E24(Stream* stream, bool loop, bool stereo);
bool fn_1_216F14(void* effects);
void fn_1_216FA4(void* effects);

void fn_1_2153D4(Manager* self, igS32 index, bool loop, bool stereo) {
    self->streams->setCount(self->channels->_08);
    fn_1_215E24(&self->streams->items[index], loop, stereo);
}

bool fn_1_21545C(Manager* self) {
    if (!fn_1_213220(self))
        return false;
    self->flags &= ~1;
    Manager* core = lbl_1_bss_5D550;
    ARInit(lbl_1_bss_5D570, 4);
    ARQInit();
    AIInit(0);
    fn_80177E28();
    MIXInit();
    AXRegisterCallback(fn_1_2152B0);
    AXSetCompressor(0);
    AXSetMode(2);
    MIXSetSoundMode(OSGetSoundMode() == 0 ? 0 : 3);
    self->silence = fn_1_215A04(&self->heap, 0x100);
    void* zeros = core->pool->allocAligned(0x100, 0x20);
    memset(zeros, 0, 0x100);
    fn_1_215A44(&self->heap, self->silence, zeros, 0x100);
    core->pool->free(zeros);
    if (!fn_1_216F14(self->effects))
        return false;
    if (!fn_1_2156E8(self))
        return false;
    self->flags = (self->flags & ~1) | 1;
    return true;
}

void fn_1_2155B8(Manager* self) {
    fn_1_21584C(self);
    fn_1_216FA4(self->effects);
    fn_1_215A34(&self->heap, self->silence, 0x100);
    fn_8016B44C();
    fn_80177E64();
    fn_80175B58();
    fn_80177CC0();
    ARReset();
    fn_1_213380(self);
}

}
