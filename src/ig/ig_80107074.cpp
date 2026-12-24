// ig unit .text 0x80107074-0x801079B0
// Field registration of the transform-sequence class, its two enum getters,
// and the loader that fills a sequence from a source track.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"
#include "ig/igA_801079C0.h"

extern "C" {
extern igMetaObject* lbl_8023F840;
extern char lbl_80217170[];
extern char lbl_802173F0[];
extern char lbl_80217440[];
extern void* lbl_8023F880;
extern void* lbl_8023F888;
extern void* lbl_802392D0;
extern void* lbl_80232AF8;
extern void* lbl_8023F838;
extern void* lbl_802392C8;
extern void* lbl_80239598;
extern void* lbl_8023F7E8;
extern void* lbl_80239578;
extern void* lbl_80240380;
extern f32 lbl_801E7B88;
extern f32 lbl_801E7B8C;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
void fn_80031D30(void* field, const char* name);
void* fn_80054328(void* a, void* b, void* c, igS32 n);
void fn_800281F0(void* list, s32 count, s32 elemSize);
void fn_800282F4(void* list, s32 count, s32 elemSize);
void* fn_800275C0(void* pool);
void* fn_8005A8B4(void* self);
void fn_8013CB60(void* src, void* dst, f32* bias, f32* scale);
void fn_8013CCE4(void* src, void* dst, f32* bias, f32* scale);
void fn_801079CC(IgSequence* self, s32 index, s64 time);
void* fn_8010756C();
void* fn_801075C8();
}

extern "C" void fn_80107074() {
    igMetaObject* meta = lbl_8023F840;
    char* base = lbl_80217170;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x34, 15);

    char* f;
    f = (char*)fn_80056674(meta, n);
    if (lbl_802392D0 == 0)
        lbl_802392D0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392D0;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80232AF8;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 2);
    if (lbl_802392D0 == 0)
        lbl_802392D0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392D0;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 3);
    if (lbl_802392D0 == 0)
        lbl_802392D0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392D0;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 4);
    if (lbl_8023F838 == 0)
        lbl_8023F838 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_8023F838;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 5);
    fn_80031D30(f, base + 0x224);
    *(void**)(f + 0x34) = (void*)fn_8010756C;

    f = (char*)fn_80056674(meta, n + 6);
    if (lbl_802392D0 == 0)
        lbl_802392D0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392D0;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 7);
    if (lbl_802392D0 == 0)
        lbl_802392D0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392D0;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 8);
    if (lbl_802392C8 == 0)
        lbl_802392C8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392C8;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 9);
    if (lbl_80239598 == 0)
        lbl_80239598 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80239598;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 10);
    if (lbl_8023F7E8 == 0)
        lbl_8023F7E8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_8023F7E8;
    f[0x34] = 1;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 11);
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 12);
    fn_80031D30(f, base + 0x228);
    f[0x26] = 0;
    *(void**)(f + 0x34) = (void*)fn_801075C8;

    f = (char*)fn_80056674(meta, n + 13);
    if (lbl_80239578 == 0)
        lbl_80239578 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80239578;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 14);
    if (lbl_80240380 == 0)
        lbl_80240380 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80240380;
    f[0x34] = 1;
    f[0x26] = 0;

    fn_80056738(meta, base + 0x170, base + 0x1AC, base + 0x1E8, n);
}

extern "C" void* fn_8010756C() {
    char* tbl = lbl_802173F0;
    if (lbl_8023F880 == 0)
        lbl_8023F880 = fn_80054328(tbl + 0x40, tbl + 0x28, tbl + 0x34, 3);
    return lbl_8023F880;
}

extern "C" void* fn_801075C8() {
    char* tbl = lbl_80217440;
    if (lbl_8023F888 == 0)
        lbl_8023F888 = fn_80054328(tbl + 0xB8, tbl + 0x88, tbl + 0xA0, 6);
    return lbl_8023F888;
}

#define VT(obj, off) ((*(void***)(obj))[(off) / 4])

typedef s32 (*SrcCount)(void* self);
typedef s64 (*SrcDuration)(void* self);
typedef s32 (*SrcInterp)(void* self, s32 channel);
typedef void* (*SrcData)(void* self);
typedef s64 (*SrcKeyTime)(void* self, s32 index);

struct SeqList {
    u8 _00[4];
    u32 refCount;
    s32 count;
    s32 capacity;
    void* data;
};

struct SeqSource {
    u8 _00[0x24];
    s32 _24;
};

static inline void releaseList(SeqList* list) {
    if (list) {
        list->refCount -= 1;
        if ((list->refCount & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)list);
    }
}

static inline void createList(void* self, SeqList** slot) {
    if (*slot == 0) {
        void* pool = fn_8005A8B4(self);
        releaseList(*slot);
        *slot = (SeqList*)fn_800275C0(pool);
    }
}

static inline void resizeList(SeqList* list, s32 n) {
    if (n >= 0) {
        if (n <= list->capacity)
            list->count = n;
        else
            fn_800282F4(list, n, 2);
    }
    if (list->capacity > list->count)
        fn_800281F0(list, list->count, 2);
}

extern "C" void fn_80107624(IgSequence* self, SeqSource* src) {
    u8* s = (u8*)self;
    s32 count = ((SrcCount)VT(src, 0x90))(src);
    s32 flags = ((SrcCount)VT(src, 0xE4))(src);
    f32 bias = lbl_801E7B88;
    f32 scale = lbl_801E7B88;
    self->duration = ((SrcDuration)VT(src, 0xF8))(src);
    self->wrapMode = src->_24;
    self->flags = (u8)flags;
    if (flags & 1)
        self->positionInterp = (u8)((SrcInterp)VT(src, 0xE0))(src, 1);
    if (flags & 2)
        self->rotationInterp = (u8)((SrcInterp)VT(src, 0xE0))(src, 2);

    if (flags & 1) {
        createList(self, (SeqList**)(s + 0x8));
        resizeList(*(SeqList**)(s + 0x8), count * 3);
        void* data = ((SrcData)VT(src, 0xA0))(src);
        fn_8013CB60(data, (*(SeqList**)(s + 0x8))->data, &bias, &scale);
        self->positionBias = bias;
        self->positionScale = lbl_801E7B8C * scale;
    }
    if (flags & 2) {
        createList(self, (SeqList**)(s + 0xC));
        resizeList(*(SeqList**)(s + 0xC), count << 2);
        void* data = ((SrcData)VT(src, 0xAC))(src);
        fn_8013CCE4(data, (*(SeqList**)(s + 0xC))->data, &bias, &scale);
        self->rotationBias = bias;
        self->rotationScale = lbl_801E7B8C * scale;
    }

    createList(self, (SeqList**)(s + 0x10));
    resizeList(*(SeqList**)(s + 0x10), count);
    for (s32 i = 0; i < count; i++) {
        fn_801079CC(self, i, ((SrcKeyTime)VT(src, 0xD4))(src, i));
    }
}
