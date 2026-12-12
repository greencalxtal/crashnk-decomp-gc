// REL unit .text 0x16CDCC..0x16E18C: stream packet dispatch.
// fn_1_16CDCC drains the list at self->0x2C through slots 0x20/0x18
// of self->0xC, relinking each node to the front. fn_1_16CF00 reads
// a 16/8/16-bit header from the stream arg1 (failed reads yield 0),
// looks the id up with fn_1_16E020, creates through slot 0x14 or
// updates through slot 0xC, and inserts new nodes into the list.
// fn_1_16D458 handles a ready-made record arg1 the same way via
// slot 0x14/slot 0x10. fn_1_16D574 reads a count byte then that many
// 16-bit ids, touching slots 0x20/0x18 for found entries.
// fn_1_16D984 reads a 16/8-bit header and creates through slot 0x28
// or skips the packet. Bit reads assemble big-endian through a local
// word and byte-swap, exactly as in the retail inlined reader.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed char s8;

extern "C" {
extern void fn_1_16AFA4(void** out, void* list);
extern void fn_1_16AF98(void** out, void* list);
extern void* fn_1_16E020(void* self, u16 id);
}

struct Rel16CDCCStream {
    u8 pad0[4];
    u8* f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

struct Rel16CDCCNode {
    Rel16CDCCNode* next;
    Rel16CDCCNode* prev;
    void* f8;
};

struct Rel16CDCCList {
    u8 pad0[8];
    Rel16CDCCNode* f8;
    Rel16CDCCNode* fC;
    u8 pad10[4];
    s32 f14;
};

struct Rel16CDCCObj {
    u8 pad0[0xC];
    void* fC;
    u8 pad10[0x1C];
    Rel16CDCCList* f2C;
};

struct Rel16CDCCRecord {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    u16 fA;
};

typedef void (*Rel16CDCCSlot20)(void* obj, void* arg);
typedef void (*Rel16CDCCSlot18)(void* obj, void* arg);
typedef void* (*Rel16CDCCSlot14)(void* obj, u32 a, u32 b);
typedef void (*Rel16CDCCSlot10)(void* obj, void* arg);
typedef void (*Rel16CDCCSlotC)(void* obj, void* arg);
typedef void (*Rel16CDCCSlot1C5)(void* obj, void* a, void* b, void* c, void* d);
typedef void* (*Rel16CDCCSlot28)(void* obj, u32 arg);
typedef void (*Rel16CDCCSlot2C)(void* obj, void* arg);

#define REL16CDCC_READBITS(stream, nbits, out) do { \
    u32 dstPos_ = 0;\
    u32 srcPos_ = (stream)->fC;\
    u32 remaining_ = (nbits);\
    u32 local_ = 0;\
    u8* dstBytes_ = (u8*)&local_;\
    if (srcPos_ + nbits > (stream)->f10) {\
        (out) = 0; break;\
    }\
    if ((srcPos_ & 7) == 0 && (nbits >> 3) != 0) {\
        u32 nbytes = nbits >> 3;\
        u32 i;\
        for (i = 0; i < nbytes; i++) {\
            dstBytes_[i] = (stream)->f4[(srcPos_ >> 3) + i];\
        }\
        srcPos_ += nbytes * 8;\
        dstPos_ += nbytes * 8;\
        remaining_ = nbits & 7;\
    }\
    while (remaining_ != 0) {\
        u32 srcOff = srcPos_ & 7;\
        u32 dstOff = dstPos_ & 7;\
        u32 srcRoom = 8 - srcOff;\
        u32 dstRoom = 8 - dstOff;\
        u32 chunk = dstRoom;\
        u32 dstIdx = dstPos_ >> 3;\
        u8 byte;\
        if (remaining_ < srcRoom) {\
            srcRoom = remaining_;\
        }\
        if (srcRoom < chunk) {\
            chunk = srcRoom;\
        }\
        if (chunk == 8) {\
            dstBytes_[dstIdx] = 0;\
        } else {\
            dstBytes_[dstIdx] = (u8)(dstBytes_[dstIdx] & ~(((1 << chunk) - 1) << dstOff));\
        }\
        if (chunk == 8) {\
            byte = (stream)->f4[srcPos_ >> 3];\
        } else {\
            byte = (u8)(((1 << chunk) - 1) & ((stream)->f4[srcPos_ >> 3] >> srcOff));\
        }\
        srcPos_ += chunk;\
        dstPos_ += chunk;\
        dstBytes_[dstIdx] = (u8)(dstBytes_[dstIdx] | (byte << dstOff));\
        remaining_ -= chunk;\
    }\
    (stream)->fC += nbits;\
    (out) = (local_ >> 24) + (((local_ >> 8) & 0xFF00) + ((local_ << 8) & 0xFF0000) + (local_ << 24)); \
} while (0)



extern "C" void fn_1_16CDCC(Rel16CDCCObj* self) {
    void* first;
    void* end;
    void* end2;
    Rel16CDCCList* list = self->f2C;
    Rel16CDCCNode* cur;
    fn_1_16AFA4(&first, list);
    cur = (Rel16CDCCNode*)first;
    for (;;) {
        fn_1_16AF98(&end, list);
        if (cur == (Rel16CDCCNode*)end) {
            break;
        }
        ((Rel16CDCCSlot20)(*(void***)self->fC)[0x20 / 4])(self->fC, cur->f8);
        ((Rel16CDCCSlot18)(*(void***)self->fC)[0x18 / 4])(self->fC, cur->f8);
        fn_1_16AF98(&end2, list);
        if (cur != (Rel16CDCCNode*)end2) {
            Rel16CDCCNode* tmp = cur;
            Rel16CDCCNode* next = tmp->next;
            if (tmp == list->f8) {
                list->f8 = next;
            }
            tmp->next->prev = tmp->prev;
            tmp->prev->next = tmp->next;
            tmp->next = list->fC;
            tmp->prev = list->fC->prev;
            list->fC->prev->next = tmp;
            list->fC->prev = tmp;
            list->fC = tmp;
            list->f14 -= 1;
            cur = next;
        }
    }
}

extern "C" void fn_1_16CF00(Rel16CDCCObj* self, Rel16CDCCStream* stream) {
    u32 first; REL16CDCC_READBITS(stream, 16, first);
    u32 second; REL16CDCC_READBITS(stream, 8, second);
    u32 third; REL16CDCC_READBITS(stream, 16, third);
    void* found = fn_1_16E020(self, (u16)third);
    if (found == 0) {
        void* created = ((Rel16CDCCSlot14)(*(void***)self->fC)[0x14 / 4])(self->fC, (u8)second, (u16)third);
        if (created == 0) {
            if (stream->fC + first <= stream->f8) {
                stream->fC += first;
            }
        } else {
            Rel16CDCCList* list;
            Rel16CDCCNode* node;
            Rel16CDCCNode* newC;
            ((Rel16CDCCSlotC)(*(void***)((char*)created + 4))[0xC / 4])(created, stream);
            list = self->f2C;
            node = list->fC;
            list->fC = node->next;
            list->fC->prev = node->prev;
            list->fC->prev->next = list->fC;
            node->f8 = created;
            node->next = list->f8;
            node->prev = list->f8->prev;
            list->f8->prev->next = node;
            list->f8->prev = node;
            list->f8 = node;
            list->f14 += 1;
            newC = list->fC;
            ((Rel16CDCCSlot1C5)(*(void***)self->fC)[0x1C / 4])(self->fC, created, list, node, newC);
        }
    } else {
        ((Rel16CDCCSlotC)(*(void***)((char*)found + 4))[0xC / 4])(found, stream);
    }
}

extern "C" void fn_1_16D458(Rel16CDCCObj* self, Rel16CDCCRecord* record, u8 arg2) {
    void* found = fn_1_16E020(self, record->fA);
    if (found == 0) {
        if (arg2 != 0) {
            void* created = ((Rel16CDCCSlot14)(*(void***)self->fC)[0x14 / 4])(self->fC, record->f8, record->fA);
            if (created != 0) {
                Rel16CDCCList* list;
                Rel16CDCCNode* node;
                Rel16CDCCNode* newC;
                ((Rel16CDCCSlot10)(*(void***)((char*)created + 4))[0x10 / 4])(created, record);
                list = self->f2C;
                node = list->fC;
                list->fC = node->next;
                list->fC->prev = node->prev;
                list->fC->prev->next = list->fC;
                node->f8 = created;
                node->next = list->f8;
                node->prev = list->f8->prev;
                list->f8->prev->next = node;
                list->f8->prev = node;
                list->f8 = node;
                list->f14 += 1;
                newC = list->fC;
                ((Rel16CDCCSlot1C5)(*(void***)self->fC)[0x1C / 4])(self->fC, created, list, node, newC);
            }
        }
    } else {
        ((Rel16CDCCSlot10)(*(void***)((char*)found + 4))[0x10 / 4])(found, record);
    }
}

extern "C" void fn_1_16D574(Rel16CDCCObj* self, Rel16CDCCStream* stream) {
    u32 count; REL16CDCC_READBITS(stream, 8, count);
    u32 i;
    for (i = 0; i < count; i++) {
        u32 id; REL16CDCC_READBITS(stream, 16, id);
        void* found = fn_1_16E020(self, (u16)id);
        if (found != 0) {
            Rel16CDCCList* list = self->f2C;
            void* first;
            void* end;
            void* end2;
            Rel16CDCCNode* cur;
            fn_1_16AFA4(&first, list);
            cur = (Rel16CDCCNode*)first;
            for (;;) {
                fn_1_16AF98(&end, list);
                if (cur == (Rel16CDCCNode*)end) {
                    break;
                }
                if (cur->f8 == found) {
                    Rel16CDCCNode* tmp;
                    fn_1_16AF98(&end2, list);
                    tmp = cur;
                    if (tmp != (Rel16CDCCNode*)end2) {
                        Rel16CDCCNode* next = tmp->next;
                        if (tmp == list->f8) {
                            list->f8 = next;
                        }
                        tmp->next->prev = tmp->prev;
                        tmp->prev->next = tmp->next;
                        tmp->next = list->fC;
                        tmp->prev = list->fC->prev;
                        list->fC->prev->next = tmp;
                        list->fC->prev = tmp;
                        list->fC = tmp;
                        list->f14 -= 1;
                        cur = next;
                    }
                } else {
                    cur = cur->next;
                }
            }
            ((Rel16CDCCSlot20)(*(void***)self->fC)[0x20 / 4])(self->fC, found);
            ((Rel16CDCCSlot18)(*(void***)self->fC)[0x18 / 4])(self->fC, found);
        }
    }
}

extern "C" void fn_1_16D984(Rel16CDCCObj* self, Rel16CDCCStream* stream) {
    u32 first; REL16CDCC_READBITS(stream, 16, first);
    u32 second; REL16CDCC_READBITS(stream, 8, second);
    void* created = ((Rel16CDCCSlot28)(*(void***)self->fC)[0x28 / 4])(self->fC, (u8)second);
    if (created == 0) {
        if (stream->fC + first <= stream->f8) {
            stream->fC += first;
        }
    } else {
        ((Rel16CDCCSlotC)(*(void***)((char*)created + 4))[0xC / 4])(created, stream);
        ((Rel16CDCCSlot2C)(*(void***)self->fC)[0x2C / 4])(self->fC, created);
    }
}
