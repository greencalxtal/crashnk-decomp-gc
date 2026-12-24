// ig unit .text 0x8004C3E8-0x8004C668: copies the self->+0x18 stream into the chunked buffer of obj (+0xE8..+0xF8),
// refilling through the handler at obj+0x5C. Equivalent: the retail register order is not kept.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8003DA40();
extern "C" void fn_80073644(void* self);
extern "C" igU8 fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void fn_8005BAB8(void* list, igS32 newCount);
extern "C" void* fn_8005C2D4(void* owner);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* lbl_80233B78;
extern "C" void* lbl_80233940;
extern "C" void* lbl_802335F0;
extern "C" void* lbl_80233838;
extern "C" void* lbl_80233850;

static igS32 refill(void* obj, void* buf, igS32 chunk, igS32* cursor) {
    void* h = FLD(void*, obj, 0x5C);
    igS32 got = ((igS32 (*)(void*, void*, igS32, igS32))VFN(h, 0x68))(h, buf, chunk, 1);
    *cursor += chunk * got;
    igS32 rest = FLD(igS32, obj, 0x88) - *cursor;
    return rest < chunk ? rest : chunk;
}

extern "C" void fn_8004C3E8(void* self, void* obj) {
    void* src = FLD(void*, self, 0x24);
    igS32 n = FLD(igS32, self, 0x1C);
    igS32 esz = FLD(igU16, src, 0x14);
    igS32 total = n / esz;
    igS32 cursor = FLD(igS32, obj, 0xF4);
    igS32 room = FLD(igS32, obj, 0xF8);
    igS32 chunk = FLD(igS32, obj, 0xEC);
    igS32 pos = FLD(igS32, obj, 0xE8);
    igU8* buf = FLD(igU8*, obj, 0xF0);
    igU8* base0 = FLD(igU8*, self, 0x18);
    igU8* base = base0;
    igS32 done = 0;
    igS32 elems = 0;
    igU8 flag = FLD(igU8, obj, 0x94);

    if (!fn_8005A5AC(src, lbl_80233940) && flag)
        ((void (*)(void*, void*, igS32))VFN(src, 0xC4))(src, base0, total);

    while (done < n) {
        igS32 take = n - done < room ? n - done : room;
        if (fn_8005A5AC(src, lbl_80233940)) {
            igS32 cnt = take / esz;
            if (total - elems < cnt)
                cnt = total - elems;
            igU8* dst = buf + pos;
            for (igS32 k = 0; k < cnt; k++) {
                ((void (*)(void*, void*, void*, void*, igU8))VFN(src, 0xBC))(src, base + k * esz, dst + k * esz, obj, flag);
            }
            elems = cnt;
        } else {
            memcpy(buf + pos, base, take);
        }
        igS32 newPos = pos + take;
        room -= take;
        pos = newPos % chunk;
        base += take;
        done += take;
        if (room == 0) {
            chunk = room = refill(obj, buf, chunk, &cursor);
        }
    }

    if (chunk != 0) {
        igS32 aligned = (pos + 3) & ~3;
        igS32 newPos = aligned % chunk;
        room -= newPos - pos;
        if (newPos < pos) {
            chunk = room = refill(obj, buf, chunk, &cursor);
        }
        if (!fn_8005A5AC(src, lbl_80233940) && flag)
            ((void (*)(void*, void*, igS32))VFN(src, 0xC4))(src, base0, total);
        FLD(igS32, obj, 0xF4) = cursor;
        FLD(igS32, obj, 0xF8) = room;
        FLD(igS32, obj, 0xE8) = newPos;
        FLD(igS32, obj, 0xEC) = chunk;
    }
}
