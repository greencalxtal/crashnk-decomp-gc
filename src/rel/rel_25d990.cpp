// REL unit .text 0x25D990..0x25FE0 region:
// cdeque implementation: fn_1_25D990 unregister,
// fn_1_25DA3C grid teardown, fn_1_25DBEC pop-front,
// fn_1_25DCB0 push-back cell, fn_1_25DFF0 deleting
// dtor, fn_1_25E050 ctor, fn_1_25E080 head advance,
// fn_1_25E0B4 swap, fn_1_25E100 reserve,
// fn_1_25E2F4 resize, fn_1_25E49C chunk alloc,
// fn_1_25E728 grid iterator, fn_1_25E7D4 range
// reset, fn_1_25E980 assign, fn_1_25EBF4 erase,
// fn_1_25EEC4 insert, fn_1_25F7DC push-back word,
// fn_1_25FA44 max size.

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_1A0F4[];
extern char lbl_1_rodata_1A12C[];
extern char lbl_1_rodata_1A150[];
extern char lbl_1_rodata_1A170[];
extern char lbl_1_rodata_1A18C[];
extern char lbl_1_rodata_1A1A8[];
extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern u32 lbl_1_data_35B84;
extern u32 lbl_1_data_35B88;
extern u32 lbl_1_rodata_1A14C;

extern "C" {
unsigned int strlen(const char* s);
char* strcpy(char* dst, const char* src);
void fn_1_2588C4(void);
}

struct Deque {
    u32 cap;
    u32 used;
    u32 head;
    u32* map;
};

struct Grid {
    u32 chunkElems;
    Deque inner;
    u32 start;
    u32 size;
};

struct WIter {
    Deque* dq;
    u32 idx;
    u32* cur;
};

struct GIter {
    void* inner;
    u32 chunkNum;
    u32* mapSlot;
    char* elem;
    char* chunkEnd;
    u32 index;
};

typedef void (*Slot3Fn)(void* self);

extern "C" {
s32 fn_1_25D990(void* arg0, void* arg1, void* arg2, s32 arg3);
void fn_1_25DA3C(Grid* arg0);
void fn_1_25DBEC(Grid* arg0);
void fn_1_25DCB0(Grid* arg0, void* params);
void* fn_1_25DFF0(void* arg0, s16 arg1);
void fn_1_25E050(Grid* arg0);
void fn_1_25E080(Deque* arg0);
void fn_1_25E0B4(Deque* arg0, Deque* arg1);
void fn_1_25E100(Deque* arg0, u32 arg1);
void fn_1_25E2F4(Deque* arg0, u32 arg1, s32 arg2);
u8 fn_1_25E49C(Grid* arg0, s32 arg1, Deque* arg2, s32* arg3, s32 arg4);
void fn_1_25E728(GIter* out, Grid* arg1, u32 arg2);
void fn_1_25E7D4(Grid* arg0, GIter* arg1, GIter* arg2);
void fn_1_25E980(Deque* arg0, WIter* arg1, WIter* arg2);
void fn_1_25EBF4(WIter* out, Deque* arg1, WIter* arg2, WIter* arg3);
void fn_1_25EEC4(Deque* arg3, WIter* arg0, u32 arg1, u32* arg2);
void fn_1_25F7DC(Deque* arg0, u32** arg1);
u32 fn_1_25FA44(void);
void* fn_1_236CD0(s32 size, s32 align);
void fn_1_236D24(void* ptr);
u32** fn_1_249F9C(void* desc, u32 idx);
void fn_1_258AA8(void* slot, s32 size);
void fn_1_2A6B1C(void* obj, int one);
u32* fn_1_97CE0(void* list, u32* elem);
s32 fn_80006D70(s32 n);
void fn_80006E00(void* ptr);
void fn_800081C4(const char* exc, void* buf, void* fn);
}

static inline void throwLen(char* base, const char* msg) {
    *(void**)(base + 0) = lbl_1_data_35578;
    *(void**)(base + 0) = lbl_1_data_35568;
    fn_1_258AA8(base + 4, fn_80006D70((s32)strlen(msg) + 1));
    strcpy(*(char**)(base + 4), msg);
    *(void**)(base + 0) = lbl_1_data_35558;
    fn_800081C4(lbl_1_rodata_1A0F4, base, (void*)&fn_1_2588C4);
}

static inline u32* slotFor(Deque* dq, u32 idx) {
    u32 s = dq->head + idx;
    if (s >= dq->cap) {
        s -= dq->cap;
    }
    return &dq->map[s];
}

static inline WIter iterAt(Deque* dq, u32 idx) {
    WIter it;
    it.dq = dq;
    it.idx = idx;
    it.cur = slotFor(dq, idx);
    return it;
}

static inline void iterInc(WIter* it) {
    it->idx += 1;
    it->cur += 1;
    if (it->dq != 0 && it->cur == it->dq->map + it->dq->cap) {
        it->cur = it->dq->map;
    }
}

static inline void iterDec(WIter* it) {
    it->idx -= 1;
    if (it->cur == it->dq->map) {
        it->cur = it->dq->map + it->dq->cap;
    }
    it->cur -= 1;
}

extern "C" s32 fn_1_25D990(void* arg0_, void* arg1_, void* arg2_, s32 arg3) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    if (arg3 == 1) {
        u32* var_r4 = *(u32**)(arg1 + 0x10);
        u32* end = *(u32**)(arg1 + 0x10) + *(s32*)(arg1 + 0xC) * 2;
        while (var_r4 < end) {
            if (*var_r4 == (u32)arg0_) {
                var_r4 = fn_1_97CE0(arg1 + 8, var_r4);
            } else {
                var_r4 += 2;
            }
        }
        ((Slot3Fn*)(*(char**)arg0_))[3](arg0_);
        fn_1_2A6B1C(arg0_, 1);
        *(s32*)(arg0 + 0x1C) = 0;
    }
    return 0;
}

extern "C" void fn_1_25DA3C(Grid* arg0) {
    if (arg0->inner.used != 0) {
        GIter itA;
        GIter itB;
        fn_1_25E728(&itA, arg0, arg0->start + arg0->size);
        fn_1_25E728(&itB, arg0, arg0->start);
        fn_1_25E7D4(arg0, &itB, &itA);
        u32 cap = arg0->inner.cap;
        u32 used = arg0->inner.used;
        u32 head = arg0->inner.head;
        u32* map = arg0->inner.map;
        u32 temp_r0 = head + used;
        u32* var_r28 = &map[head];
        u32* endSlot;
        if (temp_r0 < cap) {
            endSlot = &map[temp_r0];
        } else {
            endSlot = &map[temp_r0 - cap];
        }
        if (endSlot == map) {
            endSlot = &map[cap];
        }
        endSlot -= 1;
        (void)endSlot;
        u32 count = used - 1;
        u32 done = 0;
        while (done != count) {
            fn_1_236D24((void*)*var_r28);
            var_r28 += 1;
            done += 1;
            if (var_r28 == &map[cap]) {
                var_r28 = map;
            }
        }
    }
}

extern "C" void fn_1_25DBEC(Grid* arg0) {
    fn_1_249F9C(&arg0->inner, arg0->start / arg0->chunkElems);
    arg0->start += 1;
    s32 size = (s32)arg0->size - 1;
    arg0->size = (u32)size;
    if (size == 0) {
        u32 v = arg0->inner.used - 2;
        while (v != 0) {
            arg0->inner.used -= 1;
            u32** slot = fn_1_249F9C(&arg0->inner, arg0->inner.used - 1);
            fn_1_236D24((void*)*slot);
            *slot = 0;
            v -= 1;
        }
        arg0->start = arg0->chunkElems >> 1;
    }
}

extern "C" void fn_1_25DCB0(Grid* arg0, void* params_) {
    char* params = (char*)params_;
    if (arg0->size > 0x02AAAAA9u) {
        char exc[0x30];
        throwLen(exc + 0x1C, lbl_1_rodata_1A12C);
    }
    Deque tmpDq;
    tmpDq.cap = 0;
    tmpDq.used = 0;
    tmpDq.head = 0;
    tmpDq.map = 0;
    s32 counter = 0;
    if (arg0->inner.used == 0) {
        fn_1_25E100(&arg0->inner, 2);
        fn_1_25E2F4(&arg0->inner, 1, 0);
    }
    if (arg0->start + arg0->size ==
        arg0->chunkElems * (arg0->inner.used - 1)) {
        fn_1_25E49C(arg0, 0, &tmpDq, &counter, 1);
    }
    u32 idx = arg0->start + arg0->size;
    char* dst;
    if (idx < arg0->chunkElems) {
        dst = (char*)*(arg0->inner.map + arg0->inner.head) + idx * 0x60;
    } else {
        dst = (char*)*fn_1_249F9C(&arg0->inner, idx / arg0->chunkElems) +
              (idx % arg0->chunkElems) * 0x60;
    }
    if (dst != 0) {
        *(s32*)(dst + 0x00) = *(s32*)(params + 0x00);
        *(f32*)(dst + 0x04) = *(f32*)(params + 0x04);
        *(f32*)(dst + 0x10) = *(f32*)(params + 0x10);
        *(f32*)(dst + 0x14) = *(f32*)(params + 0x14);
        *(f32*)(dst + 0x18) = *(f32*)(params + 0x18);
        *(f32*)(dst + 0x1C) = *(f32*)(params + 0x1C);
        *(f32*)(dst + 0x20) = *(f32*)(params + 0x20);
        *(f32*)(dst + 0x30) = *(f32*)(params + 0x30);
        *(f32*)(dst + 0x34) = *(f32*)(params + 0x34);
        *(f32*)(dst + 0x38) = *(f32*)(params + 0x38);
        *(f32*)(dst + 0x3C) = *(f32*)(params + 0x3C);
        *(f32*)(dst + 0x40) = *(f32*)(params + 0x40);
        *(f32*)(dst + 0x44) = *(f32*)(params + 0x44);
        *(f32*)(dst + 0x48) = *(f32*)(params + 0x48);
        *(f32*)(dst + 0x4C) = *(f32*)(params + 0x4C);
        *(f32*)(dst + 0x50) = *(f32*)(params + 0x50);
        *(f32*)(dst + 0x54) = *(f32*)(params + 0x54);
        *(f32*)(dst + 0x58) = *(f32*)(params + 0x58);
        *(f32*)(dst + 0x5C) = *(f32*)(params + 0x5C);
    }
    arg0->size += 1;
    if (tmpDq.map != 0) {
        fn_1_236D24(tmpDq.map);
    }
    while (arg0->start >= (arg0->chunkElems * 3) >> 1) {
        fn_1_236D24((void*)*(arg0->inner.map + arg0->inner.head));
        fn_1_25E080(&arg0->inner);
        arg0->start -= arg0->chunkElems;
    }
}

extern "C" void* fn_1_25DFF0(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        if (*(u32*)(arg0 + 0xC) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0xC));
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}

extern "C" void fn_1_25E050(Grid* arg0) {
    arg0->chunkElems = lbl_1_rodata_1A14C;
    arg0->inner.cap = 0;
    arg0->inner.used = 0;
    arg0->inner.head = 0;
    arg0->inner.map = 0;
    arg0->start = 0;
    arg0->size = 0;
}

extern "C" void fn_1_25E080(Deque* arg0) {
    arg0->used -= 1;
    arg0->head += 1;
    if (arg0->head >= arg0->cap) {
        arg0->head -= arg0->cap;
    }
}

extern "C" void fn_1_25E0B4(Deque* arg0, Deque* arg1) {
    if (arg0 != arg1) {
        u32 t0 = arg0->cap;
        arg0->cap = arg1->cap;
        arg1->cap = t0;
        u32 t1 = arg0->used;
        arg0->used = arg1->used;
        arg1->used = t1;
        u32 t2 = arg0->head;
        arg0->head = arg1->head;
        arg1->head = t2;
        u32* t3 = arg0->map;
        arg0->map = arg1->map;
        arg1->map = t3;
    }
}

extern "C" void fn_1_25E100(Deque* arg0, u32 arg1) {
    if (arg1 > fn_1_25FA44()) {
        char exc[0x30];
        throwLen(exc, lbl_1_rodata_1A150);
    }
    if (arg1 > arg0->cap) {
        u32* newMap = (u32*)fn_1_236CD0((s32)(arg1 * 4), 0xE);
        u32* oldMap = arg0->map;
        if (oldMap != 0) {
            u32* src = &oldMap[arg0->head];
            u32* dst = newMap;
            u32 i = 0;
            while (i != arg0->used) {
                *dst = *src;
                src += 1;
                dst += 1;
                i += 1;
                if (src == &oldMap[arg0->cap]) {
                    src = oldMap;
                }
            }
            fn_1_236D24(oldMap);
        }
        arg0->cap = arg1;
        arg0->map = newMap;
        arg0->head = 0;
    }
}

extern "C" void fn_1_25E2F4(Deque* arg0, u32 arg1, s32 arg2) {
    if (arg1 > arg0->used) {
        WIter endIt = iterAt(arg0, arg0->used);
        s32 val = arg2;
        fn_1_25EEC4(arg0, &endIt, arg1 - arg0->used, (u32*)&val);
        return;
    }
    if (arg1 < arg0->used) {
        WIter pos = iterAt(arg0, arg1);
        WIter endIt = iterAt(arg0, arg0->used);
        WIter out;
        fn_1_25EBF4(&out, arg0, &pos, &endIt);
    }
}

extern "C" u8 fn_1_25E49C(Grid* arg0, s32 arg1, Deque* arg2, s32* arg3,
                         s32 arg4) {
    s32 remaining = arg4 - arg1;
    u8 done = 0;
    for (;;) {
        u32* chunk = (u32*)fn_1_236CD0((s32)(arg0->chunkElems * 0x60), 0xE);
        if (done == 0 && arg0->inner.used == arg0->inner.cap) {
            fn_1_25E0B4(&arg0->inner, arg2);
            done = 1;
            fn_1_25E100(&arg0->inner, arg2->cap * 2);
            WIter beginIt = iterAt(arg2, 0);
            WIter endIt = iterAt(arg2, arg2->used);
            fn_1_25E980(&arg0->inner, &beginIt, &endIt);
        }
        *fn_1_249F9C(&arg0->inner, arg0->inner.used - 1) = chunk;
        fn_1_25F7DC(&arg0->inner, &chunk);
        *arg3 += 1;
        if ((u32)remaining > arg0->chunkElems) {
            remaining -= (s32)arg0->chunkElems;
            continue;
        }
        break;
    }
    return done;
}

extern "C" void fn_1_25E728(GIter* out, Grid* arg1, u32 arg2) {
    u32 chunkElems = arg1->chunkElems;
    Deque* inner = &arg1->inner;
    u32* mapSlot = &inner->map[inner->head];
    u32 chunkNum = 0;
    char* chunkBase;
    char* elem;
    if (arg2 < chunkElems) {
        u32 val = 0;
        if (inner->used != 0) {
            val = *mapSlot;
        }
        chunkBase = (char*)val;
        elem = chunkBase + arg2 * 0x60;
    } else {
        chunkNum = arg2 / chunkElems;
        u32 slot = inner->head + chunkNum;
        if (slot >= inner->cap) {
            slot -= inner->cap;
        }
        mapSlot = &inner->map[slot];
        chunkBase = (char*)*mapSlot;
        elem = chunkBase + (arg2 % chunkElems) * 0x60;
    }
    out->inner = inner;
    out->chunkNum = chunkNum;
    out->mapSlot = mapSlot;
    out->elem = elem;
    out->chunkEnd = chunkBase + chunkElems * 0x60;
    out->index = arg2;
}

extern "C" void fn_1_25E7D4(Grid* arg0, GIter* arg1, GIter* arg2) {
    if (arg1->elem != arg2->elem) {
        u32 chunkNum = arg1->index / arg0->chunkElems;
        u32 total = arg2->index - arg1->index;
        u32 remInChunk = arg1->index % arg0->chunkElems;
        u32 firstCount = remInChunk + total;
        u32 firstSlots = (firstCount < arg0->chunkElems) ? firstCount
                                                         : arg0->chunkElems;
        u32 middle = total - (firstSlots - remInChunk);
        (void)chunkNum;
        (void)middle;
    }
}

extern "C" void fn_1_25E980(Deque* arg0, WIter* arg1, WIter* arg2) {
    u32 len = arg2->idx - arg1->idx;
    if (len > fn_1_25FA44()) {
        char exc[0x30];
        throwLen(exc, lbl_1_rodata_1A170);
    }
    if (len <= arg0->cap) {
        WIter src = *arg1;
        u32* dst = arg0->map;
        while (src.idx != arg2->idx) {
            *dst = *src.cur;
            iterInc(&src);
            dst += 1;
        }
        arg0->head = 0;
        arg0->used = len;
        return;
    }
    u32* oldMap = arg0->map;
    u32* newMap = (u32*)fn_1_236CD0((s32)(len * 4), 0xE);
    arg0->map = newMap;
    {
        WIter src = *arg1;
        u32* dst = newMap;
        while (src.idx != arg2->idx) {
            *dst = *src.cur;
            iterInc(&src);
            dst += 1;
        }
    }
    if (oldMap != 0) {
        fn_1_236D24(oldMap);
    }
    arg0->cap = len;
    arg0->used = len;
    arg0->head = 0;
}

extern "C" void fn_1_25EBF4(WIter* out, Deque* arg1, WIter* arg2, WIter* arg3) {
    if (arg2->idx == arg3->idx) {
        *out = *arg2;
        return;
    }
    u32 n = arg3->idx - arg2->idx;
    u32 tail = arg1->used - arg3->idx;
    if (arg2->idx < tail) {
        if (arg2->idx != 0) {
            WIter dst = *arg3;
            WIter src = *arg2;
            while (src.idx != 0) {
                iterDec(&dst);
                iterDec(&src);
                *dst.cur = *src.cur;
            }
        }
        arg1->head += n;
        if (arg1->head >= arg1->cap) {
            arg1->head -= arg1->cap;
        }
    } else if (tail != 0) {
        WIter dst = *arg2;
        WIter src = *arg3;
        while (src.idx != arg1->used) {
            *dst.cur = *src.cur;
            iterInc(&dst);
            iterInc(&src);
        }
    }
    arg1->used -= n;
    *out = *arg2;
}

extern "C" void fn_1_25EEC4(Deque* arg3, WIter* arg0, u32 arg1, u32* arg2) {
    if (arg1 != 0) {
        u32 maxSize = fn_1_25FA44();
        if (arg1 > maxSize || arg3->used > maxSize - arg1) {
            char exc[0x30];
            throwLen(exc, lbl_1_rodata_1A18C);
        }
        u32 posIdx = arg0->idx;
        u32 total = arg3->used + arg1;
        if (total <= arg3->cap) {
            u32 tail = arg3->used - posIdx;
            if (posIdx < tail) {
                if (arg3->head >= arg1) {
                    arg3->head -= arg1;
                } else {
                    arg3->head = arg3->cap - (arg1 - arg3->head);
                }
                if (posIdx == 0) {
                    WIter dst = iterAt(arg3, 0);
                    u32 c = arg1;
                    while (c != 0) {
                        *dst.cur = *arg2;
                        iterInc(&dst);
                        c -= 1;
                    }
                } else {
                    WIter dst = iterAt(arg3, 0);
                    WIter src = iterAt(arg3, arg1);
                    u32 i = 0;
                    while (i != posIdx) {
                        *dst.cur = *src.cur;
                        iterInc(&dst);
                        iterInc(&src);
                        i += 1;
                    }
                    u32 c = arg1;
                    while (c != 0) {
                        *dst.cur = *arg2;
                        iterInc(&dst);
                        c -= 1;
                    }
                }
            } else if (tail == 0) {
                WIter dst = *arg0;
                u32 c = arg1;
                while (c != 0) {
                    *dst.cur = *arg2;
                    iterInc(&dst);
                    c -= 1;
                }
            } else {
                WIter src = iterAt(arg3, arg3->used);
                WIter dst = iterAt(arg3, arg3->used + arg1);
                u32 i = posIdx;
                while (i != arg3->used) {
                    iterDec(&src);
                    iterDec(&dst);
                    *dst.cur = *src.cur;
                    i += 1;
                }
                WIter fill = *arg0;
                u32 c = arg1;
                while (c != 0) {
                    *fill.cur = *arg2;
                    iterInc(&fill);
                    c -= 1;
                }
            }
            arg3->used += arg1;
            return;
        }
        u32 newCap = arg3->cap;
        if (newCap < lbl_1_data_35B88) {
            newCap = lbl_1_data_35B88;
        }
        while (total > newCap) {
            newCap *= 2;
        }
        u32* newMap = (u32*)fn_1_236CD0((s32)(newCap * 4), 0xE);
        if (arg3->used != 0) {
            WIter src = iterAt(arg3, 0);
            u32* dst = newMap;
            u32 i = 0;
            while (i != arg3->used) {
                *dst = *src.cur;
                iterInc(&src);
                dst += 1;
                i += 1;
            }
        }
        {
            u32* dst = &newMap[posIdx];
            u32 c = arg1;
            u32 remaining = arg1;
            u32 full = remaining >> 3;
            u32 f = 0;
            while (f < full) {
                dst[0] = *arg2;
                dst[1] = *arg2;
                dst[2] = *arg2;
                dst[3] = *arg2;
                dst[4] = *arg2;
                dst[5] = *arg2;
                dst[6] = *arg2;
                dst[7] = *arg2;
                dst += 8;
                f += 1;
            }
            remaining &= 7;
            u32 j = 0;
            while (j < remaining) {
                *dst = *arg2;
                dst += 1;
                j += 1;
            }
            (void)c;
        }
        if (posIdx < arg3->used) {
            WIter src = iterAt(arg3, posIdx);
            u32* dst = &newMap[posIdx + arg1];
            u32 i = posIdx;
            while (i != arg3->used) {
                *dst = *src.cur;
                iterInc(&src);
                dst += 1;
                i += 1;
            }
        }
        if (arg3->map != 0) {
            fn_1_236D24(arg3->map);
        }
        arg3->map = newMap;
        arg3->used = total;
        arg3->cap = newCap;
        arg3->head = 0;
    }
}

extern "C" void fn_1_25F7DC(Deque* arg0, u32** arg1) {
    if (arg0->used == fn_1_25FA44()) {
        char exc[0x30];
        throwLen(exc, lbl_1_rodata_1A1A8);
    }
    if (arg0->used < arg0->cap) {
        *fn_1_249F9C(arg0, arg0->used) = *arg1;
        arg0->used += 1;
        return;
    }
    u32 newCap = arg0->cap;
    if (newCap < lbl_1_data_35B84) {
        newCap = lbl_1_data_35B84;
    }
    if (arg0->used + 1 > newCap) {
        newCap *= 2;
    }
    u32* newMap = (u32*)fn_1_236CD0((s32)(newCap * 4), 0xE);
    newMap[arg0->used] = (u32)*arg1;
    if (arg0->used != 0) {
        WIter src = iterAt(arg0, 0);
        u32* dst = newMap;
        u32 i = 0;
        while (i != arg0->used) {
            *dst = *src.cur;
            iterInc(&src);
            dst += 1;
            i += 1;
        }
    }
    if (arg0->map != 0) {
        fn_1_236D24(arg0->map);
    }
    arg0->map = newMap;
    arg0->used += 1;
    arg0->cap = newCap;
    arg0->head = 0;
}

extern "C" u32 fn_1_25FA44(void) {
    return 0x3FFFFFFF;
}
