// ig unit .text 0x8004C9C4-0x8004CAEC: the write side of the chunked stream (copies from the buffer at obj+0xF0
// into self->+0x18), refilling through the handler at obj+0x5C with its 0x60 slot.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igU8 fn_8005A5AC(void* obj, void* meta);
extern "C" void* lbl_80233940;
extern "C" void* lbl_80233850;

extern "C" void* memcpy(void*, const void*, unsigned long);

extern "C" void fn_8004C9C4(void* self, void* obj) {
    igS32 n = FLD(igS32, self, 0x1C);
    igU8* base = FLD(igU8*, self, 0x18);
    igU8* buf = FLD(igU8*, obj, 0xF0);
    igS32 chunk = FLD(igS32, obj, 0xEC);
    igS32 pos = FLD(igS32, obj, 0xE8);
    igS32 cursor = FLD(igS32, obj, 0xF4);
    igS32 room = FLD(igS32, obj, 0xF8);
    igS32 done = 0;
    while (done < n) {
        if (room == 0) {
            igS32 limit = FLD(igS32, obj, 0x88);
            if (cursor + chunk > limit)
                chunk = limit - cursor;
            void* h = FLD(void*, obj, 0x5C);
            igS32 got = ((igS32 (*)(void*, void*, igS32, igS32))VFN(h, 0x60))(h, buf, chunk, 1);
            room = chunk;
            cursor += chunk * got;
        }
        igS32 take = n - done < room ? n - done : room;
        memcpy(base, buf + pos, take);
        base += take;
        done += take;
        room -= take;
        pos = (pos + take) % chunk;
    }
    if (chunk > 0) {
        igS32 old = pos;
        pos = ((pos + 3) & ~3) % chunk;
        igS32 delta = pos - old;
        room -= delta;
        if (delta < 0)
            room = 0;
    }
    FLD(igS32, obj, 0xEC) = chunk;
    FLD(igS32, obj, 0xE8) = pos;
    FLD(igS32, obj, 0xF4) = cursor;
    FLD(igS32, obj, 0xF8) = room;
}
