// Engine unit .text 0x800731B0..0x800740C0: the engine heap allocator over the
// 0x378-byte state at lbl_80233D68 - bin index (fn_800731B0), state init
// (fn_80073224), segment grow (fn_800732B4), trim (fn_80073580), malloc
// (fn_80073644), free, consolidate (fn_80073C2C), realloc (fn_80073DA4) and
// calloc (fn_80074008). Reconstructed from the retail disassembly; every
// call's arguments were traced in the asm.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

struct Chunk {
    igU32 prev_foot;  // 0
    igU32 head;       // 4
    Chunk* fd;        // 8
    Chunk* bk;        // C
};

struct Heap {
    igU32 unk0;          // 0: max fast size | flags
    void* fastbins[10];  // 4..2C
    Chunk* top;          // 2C
    Chunk* dv;           // 30
    igU32 bins[0xC0];    // 34..334: sentinel i sits at 2C + i * 8 (fd/bk at +8/+C)
    igU32 unk334[3];     // 334..340
    igU32 unk340;
    igU32 unk344;
    igU32 unk348;
    igU32 unk34C;
    igU32 unk350;
    igU32 unk354;
    igU32 unk358;
    igU32 unk35C;
    igU32 unk360;
    igU32 unk364;
    igU32 unk368;
    igU32 unk36C;
    igU32 unk370;
    igU32 unk374;
};

extern "C" {
extern Heap lbl_80233D68;
extern igU8 lbl_802340E0;
extern igU8 lbl_802340E1;

void fn_8006F920();
igS32 fn_8006F980();
void* fn_8006F9DC(igS32);
void* memcpy(void*, const void*, igU32);
void* memset(void*, int, igU32);

void fn_80073224(Heap*);
void* fn_800732B4(igU32, Heap*);
igS32 fn_80073580(igS32, Heap*);
void* fn_80073644(igU32);
void fn_80073C2C(Heap*);
void free(void*);
}

static inline igU32& word(void* base, igU32 off) {
    return *(igU32*)((char*)base + off);
}

static inline Chunk* bin_head(Heap* h, igU32 i) {
    return (Chunk*)((char*)h + 0x2C + i * 8);
}

extern "C" igS32 fn_800731B0(igU32 size) {
    igU32 x = size >> 8;
    if (x >= 0x10000)
        return 0x5F;
    igU32 s1 = ((x - 0x100) >> 16) & 8;
    x <<= s1;
    igU32 s2 = ((x - 0x1000) >> 16) & 4;
    x <<= s2;
    igU32 s3 = ((x - 0x4000) >> 16) & 2;
    igU32 y = x << s3;
    igS32 k = (0xD - (igS32)(s1 + s2 + s3)) + (igS32)((y >> 14) & ~(y >> 15));
    return k * 4 + (igS32)((size >> (k + 6)) & 3) + 0x20;
}

extern "C" void fn_80073224(Heap* h) {
    igU32 off = 8;
    for (igS32 n = 0x5F; n != 0; n--) {
        Chunk* c = (Chunk*)((char*)h + off + 0x2C);
        off += 8;
        c->bk = c;
        c->fd = c;
    }
    h->unk348 = 0;
    h->unk354 = 0;
    h->unk34C = 0x40000;
    h->unk344 = 0x40000;
    h->unk360 |= 1;
    h->unk0 = (h->unk0 & 3) | 0x48;
    h->top = (Chunk*)((char*)h + 0x34);
    h->unk35C = (igU32)fn_8006F980();
}

extern "C" void* fn_800732B4(igU32 nb, Heap* h) {
    igU32 tsize = h->unk35C - 1;
    if (h->unk0 & 2) {
        fn_80073C2C(h);
        return fn_80073644(nb - 7);
    }
    Chunk* top = h->top;
    igU32 topsize = top->head & ~3;
    char* top_end = (char*)top + topsize;
    igU32 req = nb + (h->unk348 + 0x10);
    if (h->unk360 & 1)
        req -= topsize;
    igU32 asize = (~tsize) & (req + tsize);
    void* p1 = (void*)-1;
    if ((igS32)asize > 0)
        p1 = fn_8006F9DC((igS32)asize);
    if (p1 != (void*)-1) {
        h->unk368 += asize;
        if (p1 == (void*)top_end) {
            top->head = (asize + topsize) | 1;
        } else {
            void* p2 = (void*)-1;
            char* q = (char*)p1;
            igU32 pad = 0;
            if ((h->unk360 & 1) && topsize != 0 && p1 < (void*)top_end)
                h->unk360 &= ~1;
            if (h->unk360 & 1) {
                if (topsize != 0)
                    h->unk368 += (igU32)((char*)p1 - top_end);
                igU32 mis = ((igU32)p1 + 8) & 7;
                if (mis) {
                    pad = 8 - mis;
                    q += pad;
                }
                pad += topsize;
                char* seal = (char*)p1 + asize;
                char* end = seal + pad;
                pad += (~tsize & (igU32)(end + tsize)) - (igU32)end;
                p2 = fn_8006F9DC((igS32)pad);
                if (p2 == (void*)-1) {
                    pad = 0;
                    p2 = fn_8006F9DC(0);
                } else if (p2 < p1) {
                    p2 = seal;
                    pad = 0;
                    h->unk360 &= ~1;
                }
            } else {
                p2 = fn_8006F9DC(0);
                h->unk368 += (igU32)((char*)p2 - (char*)p1 - asize);
            }
            if (p2 != (void*)-1) {
                h->top = (Chunk*)q;
                ((Chunk*)q)->head = (pad + (igU32)((char*)p2 - q)) | 1;
                h->unk368 += pad;
                if (topsize != 0) {
                    igU32 sz = (topsize - 0xC) & ~7;
                    top->head = sz | 1;
                    word(top, sz + 4) = 5;
                    word(top, sz + 8) = 5;
                    if (sz >= 0x10) {
                        igU32 saved = h->unk344;
                        h->unk344 = (igU32)-1;
                        free((char*)top + 8);
                        h->unk344 = saved;
                    }
                }
            }
        }
        igU32 fp = h->unk368;
        if (fp > h->unk36C)
            h->unk36C = fp;
        igU32 fp2 = fp + h->unk364;
        if (fp2 > h->unk374)
            h->unk374 = fp2;
        Chunk* t = h->top;
        igU32 tsz = t->head & ~3;
        if (tsz >= nb + 0x10) {
            Chunk* rest = (Chunk*)((char*)t + nb);
            h->top = rest;
            t->head = nb | 1;
            rest->head = (tsz - nb) | 1;
            return (char*)t + 8;
        }
    }
    return 0;
}

extern "C" igS32 fn_80073580(igS32 pad, Heap* h) {
    igU32 page = h->unk35C;
    igU32 topsize = h->top->head & ~3;
    igU32 avail = topsize - (igU32)pad;
    avail += page;
    igS32 excess = (igS32)(page * ((avail - 0x11) / page - 1));
    if (excess > 0) {
        char* cur = (char*)fn_8006F9DC(0);
        if (cur == (char*)h->top + topsize) {
            fn_8006F9DC(-excess);
            char* now = (char*)fn_8006F9DC(0);
            if (now != (char*)-1) {
                igS32 released = (igS32)(cur - now);
                if (released != 0) {
                    h->unk368 -= (igU32)released;
                    h->top->head = (topsize - (igU32)released) | 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern "C" void* fn_80073644(igU32 nb) {
    Heap* h = &lbl_80233D68;
    if (nb >= 0xFFFFFFE0)
        return 0;
    igU32 t = nb + 0xB;
    igU32 req = 0x10;
    if (t >= 0x10)
        req = t & ~7;
    if (!(h->unk0 & 1)) {
        if (h->unk0 == 0)
            fn_80073C2C(h);
        goto use_top;
    }
    if (req <= h->unk0) {
        igU32 off = ((req >> 3) - 2) * 4 + 4;
        Chunk* c = (Chunk*)word(h, off);
        if (c != 0) {
            word(h, off) = (igU32)c->fd;
            return (char*)c + 8;
        }
    }
    {
        igU32 binidx;
        if (req < 0x100) {
            binidx = req >> 3;
            Chunk* bin = (Chunk*)((char*)h + ((req & ~7) + 0x2C));
            Chunk* c = bin->bk;
            if (c != bin) {
                igU32 off = req + 4;
                Chunk* next = c->bk;
                word(c, off) |= 1;
                bin->bk = next;
                next->fd = bin;
                return (char*)c + 8;
            }
        } else {
            binidx = (igU32)fn_800731B0(req);
            if (h->unk0 & 2)
                fn_80073C2C(h);
        }
        Chunk* scan = (Chunk*)((char*)h + 0x34);
        for (;;) {
            Chunk* c = scan->bk;
            if (c == scan) {
                if (req >= 0x100) {
                    Chunk* tb = bin_head(h, binidx);
                    Chunk* q = tb->bk;
                    while (q != tb) {
                        igU32 qsize = q->head & ~3;
                        if (qsize >= req) {
                            Chunk* qf = q->fd;
                            igU32 rem = qsize - req;
                            Chunk* qb = q->bk;
                            qf->bk = qb;
                            qb->fd = qf;
                            if (rem < 0x10) {
                                word(q, qsize + 4) |= 1;
                                return (char*)q + 8;
                            }
                            Chunk* r = (Chunk*)((char*)q + req);
                            scan->fd = r;
                            scan->bk = r;
                            r->fd = scan;
                            r->bk = scan;
                            q->head = req | 1;
                            r->head = rem | 1;
                            word(r, rem) = rem;
                            return (char*)q + 8;
                        }
                        q = q->bk;
                    }
                }
                {
                    igU32 i = binidx + 1;
                    igU32 map = word(h, ((i >> 3) & 0x1FFFFFFC) + 0x334);
                    igU32 bitn = i >> 5;
                    igU32 bit = 1u << (i & 0x1F);
                    igU32 base = (i * 8) & 0xFFFFFF00;
                    Chunk* b = (Chunk*)((char*)h + (i * 8 + 0x2C));
                    igU32 mapoff = (i >> 3) & 0x1FFFFFFC;
                    for (;;) {
                        if (bit > map || bit == 0) {
                            igU32 moff = bitn * 4;
                            do {
                                bitn++;
                                base += 0x100;
                                moff += 4;
                                mapoff += 4;
                                if (bitn >= 3)
                                    goto use_top;
                                map = word(h, moff + 0x334);
                            } while (map == 0);
                            bit = 1;
                            b = (Chunk*)((char*)h + (base + 0x2C));
                        }
                        while (!(bit & map))
                            bit <<= 1, b = (Chunk*)((char*)b + 8);
                        {
                            Chunk* q = b->bk;
                            if (q == b) {
                                map &= ~bit;
                                word(h, mapoff + 0x334) = map;
                                bit <<= 1;
                                b = (Chunk*)((char*)b + 8);
                                continue;
                            }
                            {
                                Chunk* qb = q->bk;
                                igU32 qsize = q->head & ~3;
                                b->bk = qb;
                                igU32 rem = qsize - req;
                                qb->fd = b;
                                if (rem < 0x10) {
                                    word(q, qsize + 4) |= 1;
                                    return (char*)q + 8;
                                }
                                Chunk* r = (Chunk*)((char*)q + req);
                                scan->fd = r;
                                scan->bk = r;
                                r->fd = scan;
                                r->bk = scan;
                                if (req < 0x100)
                                    h->dv = r;
                                q->head = req | 1;
                                r->head = rem | 1;
                                word(r, rem) = rem;
                                return (char*)q + 8;
                            }
                        }
                    }
                }
            }
            {
                Chunk* next = c->bk;
                igU32 csize = c->head & ~3;
                if (req < 0x100 && next == scan && c == h->dv && csize > req + 0x10) {
                    Chunk* r = (Chunk*)((char*)c + req);
                    igU32 rem = csize - req;
                    scan->fd = r;
                    scan->bk = r;
                    h->dv = r;
                    r->fd = scan;
                    r->bk = scan;
                    c->head = req | 1;
                    r->head = rem | 1;
                    word(r, rem) = rem;
                    return (char*)c + 8;
                }
                scan->bk = next;
                next->fd = scan;
                if (csize == req) {
                    word(c, csize + 4) |= 1;
                    return (char*)c + 8;
                }
                Chunk* b;
                Chunk* q;
                igU32 idx;
                if (csize < 0x100) {
                    idx = csize >> 3;
                    b = (Chunk*)((char*)h + ((csize & ~7) + 0x2C));
                    q = b->fd;
                } else {
                    idx = (igU32)fn_800731B0(csize);
                    b = bin_head(h, idx);
                    q = b->fd;
                    if (q != b) {
                        Chunk* bb = b->bk;
                        if (csize < bb->head) {
                            q = b;
                            b = bb;
                        } else {
                            while ((csize | 1) < q->head)
                                q = q->fd;
                            b = q->bk;
                        }
                    }
                }
                word(h, ((igS32)idx >> 5) * 4 + 0x334) |= 1u << (idx & 0x1F);
                c->bk = b;
                c->fd = q;
                q->bk = c;
                b->fd = c;
            }
        }
    }
use_top:
    {
        Chunk* t2 = h->top;
        igU32 tsize = t2->head & ~3;
        if (tsize >= req + 0x10) {
            Chunk* r = (Chunk*)((char*)t2 + req);
            h->top = r;
            t2->head = req | 1;
            r->head = (tsize - req) | 1;
            return (char*)t2 + 8;
        }
        return fn_800732B4(req, h);
    }
}

extern "C" void free(void* mem) {
    Heap* h = &lbl_80233D68;
    if (mem != 0) {
        Chunk* c = (Chunk*)((char*)mem - 8);
        igU32 head = c->head;
        igU32 size = head & ~3;
        if (size <= h->unk0) {
            h->unk0 |= 3;
            igU32 off = ((size >> 3) - 2) * 4 + 4;
            c->fd = (Chunk*)word(h, off);
            word(h, off) = (igU32)c;
            return;
        }
        if (head & 2)
            return;
        h->unk0 |= 1;
        Chunk* next = (Chunk*)((char*)c + size);
        igU32 nsize = next->head & ~3;
        if (!(head & 1)) {
            igU32 psize = c->prev_foot;
            c = (Chunk*)((char*)c - psize);
            size += psize;
            Chunk* f = c->fd;
            Chunk* b = c->bk;
            f->bk = b;
            b->fd = f;
        }
        if (next != h->top) {
            // read first: with nsize 0 this word is next->head itself
            igU32 after = word(next, nsize + 4);
            next->head = nsize;
            if (!(after & 1)) {
                Chunk* f = next->fd;
                Chunk* b = next->bk;
                size += nsize;
                f->bk = b;
                b->fd = f;
            }
            Chunk* bin = (Chunk*)((char*)h + 0x34);
            Chunk* first = bin->fd;
            c->bk = bin;
            c->fd = first;
            bin->fd = c;
            first->bk = c;
            c->head = size | 1;
            word(c, size) = size;
        } else {
            size += nsize;
            c->head = size | 1;
            h->top = c;
        }
        if (size >= 0x20000) {
            if (h->unk0 & 2)
                fn_80073C2C(h);
            if ((h->top->head & ~3) >= h->unk344)
                fn_80073580((igS32)h->unk348, h);
        }
    }
}

extern "C" void fn_80073C2C(Heap* h) {
    if (lbl_802340E1 == 0) {
        lbl_802340E1 = 1;
        lbl_802340E0 = 1;
    }
    if (lbl_802340E0 != 0) {
        fn_8006F920();
        lbl_802340E0 = 0;
    }
    if (h->unk0 != 0) {
        Chunk* sentinel = (Chunk*)((char*)h + 0x34);
        h->unk0 &= ~2u;
        igU32 last = (h->unk0 >> 3) - 2;
        igU32 i = 0;
        do {
            Chunk* c = (Chunk*)h->fastbins[i];
            if (c != 0) {
                h->fastbins[i] = 0;
                while (c != 0) {
                    igU32 head = c->head;
                    Chunk* next = c->fd;
                    igU32 size = head & ~1u;
                    Chunk* n = (Chunk*)((char*)c + size);
                    igU32 nsize = n->head & ~3;
                    if (!(head & 1)) {
                        igU32 psize = c->prev_foot;
                        c = (Chunk*)((char*)c - psize);
                        size += psize;
                        Chunk* f = c->fd;
                        Chunk* b = c->bk;
                        f->bk = b;
                        b->fd = f;
                    }
                    if (n != h->top) {
                        // read first: with nsize 0 this word is n->head itself
                        igU32 after = word(n, nsize + 4);
                        n->head = nsize;
                        if (!(after & 1)) {
                            Chunk* f = n->fd;
                            size += nsize;
                            Chunk* b = n->bk;
                            f->bk = b;
                            b->fd = f;
                        }
                        Chunk* f = sentinel->fd;
                        sentinel->fd = c;
                        f->bk = c;
                        c->head = size | 1;
                        c->bk = sentinel;
                        c->fd = f;
                        word(c, size) = size;
                    } else {
                        c->head = (size + nsize) | 1;
                        h->top = c;
                    }
                    c = next;
                }
            }
        } while (i++ != last);
    } else {
        fn_80073224(h);
    }
}

extern "C" void* fn_80073DA4(void* mem, igU32 nb) {
    Heap* h = &lbl_80233D68;
    igU32 avail;
    Chunk* n;
    Chunk* np;
    void* p;
    if (mem == 0)
        return fn_80073644(nb);
    if (nb >= 0xFFFFFFE0)
        return 0;
    igU32 t = nb + 0xB;
    igU32 req = 0x10;
    if (t >= 0x10)
        req = t & ~7;
    Chunk* c = (Chunk*)((char*)mem - 8);
    igU32 head = c->head;
    igU32 csize = head & ~3;
    if (!(head & 2)) {
        if (csize >= req) {
            avail = csize;
            goto split;
        }
        n = (Chunk*)((char*)c + csize);
        if (n == h->top) {
            igU32 nsize = csize + (n->head & ~3);
            if (nsize >= req + 0x10) {
                Chunk* r = (Chunk*)((char*)c + req);
                c->head = (head & 1) | req;
                h->top = r;
                r->head = (nsize - req) | 1;
                return (char*)c + 8;
            }
        }
        if (n != h->top) {
            igU32 nhead = n->head;
            if (!(word(n, (nhead & ~1u) + 4) & 1)) {
                igU32 merged = csize + (nhead & ~3);
                if (merged >= req) {
                    Chunk* f = n->fd;
                    Chunk* b = n->bk;
                    f->bk = b;
                    b->fd = f;
                    avail = merged;
                    goto split;
                }
            }
        }
        p = fn_80073644(req - 7);
        if (p == 0)
            return 0;
        np = (Chunk*)((char*)p - 8);
        if (np == n) {
            avail = (np->head & ~3) + csize;
            goto split;
        }
        igU32 words = (csize - 4) >> 2;
        if (words > 9) {
            memcpy(p, mem, csize - 4);
        } else {
            word(p, 0) = word(mem, 0);
            word(p, 4) = word(mem, 4);
            word(p, 8) = word(mem, 8);
            if (words > 4) {
                word(p, 0xC) = word(mem, 0xC);
                word(p, 0x10) = word(mem, 0x10);
                if (words > 6) {
                    word(p, 0x14) = word(mem, 0x14);
                    word(p, 0x18) = word(mem, 0x18);
                    if (words > 8) {
                        word(p, 0x1C) = word(mem, 0x1C);
                        word(p, 0x20) = word(mem, 0x20);
                    }
                }
            }
        }
        free(mem);
        return (char*)np + 8;
    }
    return 0;
split:
    {
        igU32 rem = avail - req;
        if (rem < 0x10) {
            c->head = (c->head & 1) | avail;
            word(c, avail + 4) |= 1;
        } else {
            Chunk* r = (Chunk*)((char*)c + req);
            igU32 hw = (c->head & 1) | req;
            c->head = hw;
            r->head = rem | 1;
            word(r, rem + 4) |= 1;
            free((char*)r + 8);
        }
        return (char*)c + 8;
    }
}

extern "C" void* fn_80074008(igS32 n, igS32 size) {
    void* p = fn_80073644((igU32)(n * size));
    if (p != 0) {
        igU32 head = word(p, -4);
        if (!(head & 2)) {
            igU32 words = ((head & ~3) - 4) >> 2;
            if (words > 9) {
                memset(p, 0, (head & ~3) - 8);
            } else {
                word(p, 0) = 0;
                word(p, 4) = 0;
                word(p, 8) = 0;
                if (words > 4) {
                    word(p, 0xC) = 0;
                    word(p, 0x10) = 0;
                    if (words > 6) {
                        word(p, 0x14) = 0;
                        word(p, 0x18) = 0;
                        if (words > 8) {
                            word(p, 0x1C) = 0;
                            word(p, 0x20) = 0;
                        }
                    }
                }
            }
        } else {
            memset(p, 0, (head & ~3) - 8);
        }
    }
    return p;
}
