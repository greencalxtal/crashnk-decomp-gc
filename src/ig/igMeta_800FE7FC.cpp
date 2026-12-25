// Engine unit .text 0x800FE7FC..0x800FFC70: a scene/transform object's
// registration helpers around the slot manager at host+0x34 (the
// "simpleLightManagementState" manager of igMeta_800F61A8). The host
// carries a +0x40 output array, a +0x44 list object, three wrapper pools
// (+0x48/+0x58/+0x5C), a local matrix at +0x64 and another at +0xA4.
// EQUIVALENT, not matching: the vtable +0x5C/+0x90 pair returns a word
// pair in r3:r4 that retail forwards in registers (spelled with an
// explicit 64-bit capture here), and the pool/entry helpers are spelled
// out instead of retail's inlines. Flags: cflags_engine (GC/2.7).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Meta {
    u8 _00[8];
    s32 _08;
};

struct Arr {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
};

struct Entry {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
    void* _14;
    s32 _18;
    void (*_1C)(void* value, void* context);
};

struct Mgr {
    u8 _00[0x10];
    Arr* _10;
    u8 _14[0x30 - 0x14];
    void* _30;
    u8 _34[0x44 - 0x34];
    s32* _44;
};

struct Pool {
    u8 _00[8];
    s32 _08;
    s32 _0C;
    void** _10;
    s32 _14;
};

struct RefObj {
    u8 _00[4];
    s32 _04;
    u8 _08[4];
    s32 _0C;
    u8 _10[0x74 - 0x10];
    f32 _74;
    f32 _78;
    f32 _7C;
    f32 _80;
    f32 _84;
    f32 _88;
};

struct Ref {
    u8 _00[8];
    s16 _08;
    s16 _0A;
    u8 _0C[4];
    void* _10;
};

struct Host {
    u8 _00[0x34];
    Mgr* _34;
    u8 _38[0x40 - 0x38];
    Arr* _40;
    void* _44;
    Pool* _48;
    u8 _4C[0x58 - 0x4C];
    Pool* _58;
    Pool* _5C;
    u8 _60[0xA4 - 0x60];
    u8 _A4[0x40];
    u8 _E4[0xF8 - 0xE4];
    Arr* _F8;
};

struct Wrap58 {
    u8 _00[0x10];
    void* _10;
    s32 _14;
    Arr* _18;
};

struct SrcVal {
    u8 _00[0x18];
    Arr* _18;
};

struct Byte0C {
    u8 _00[0x0C];
    u8 _0C;
};

extern "C" {
extern Meta* lbl_80239590;
extern Meta* lbl_802397C0;
extern Meta* lbl_802397C8;
extern Meta* lbl_802397CC;
extern Meta* lbl_802397E0;
extern Meta* lbl_8024091C;
extern Meta* lbl_80240924;
extern Meta* lbl_80242554;
extern Meta* lbl_802394EC;
extern Meta* lbl_802394FC;
extern u8 lbl_802399F0[];

void fn_80093924();
void fn_8009C80C();
void fn_8013E608();
void fn_8012E2EC(void* pool, void* callback);
void fn_800590E4(void* object);
void fn_800282F4(void* array, s32 count, s32 elementSize);
void fn_800281F0(void* array, s32 count, s32 elementSize);
void* fn_8004B244(void* ptr, s32 bytes, s32 align);
void fn_8005BAB8(void* array, s32 count);
void* fn_800936D8();
void fn_8009C258(void* wrap, void* a, void* b);
void fn_800A66FC(void* mat);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A6E3C(void* dst, void* src);
void fn_800AD880(void* out, void* a, void* b);
void fn_800AD8E4(void* out, void* a, void* b);
void fn_800F6D10(Mgr* mgr, Arr* out);
void fn_800F6FB0(Mgr* mgr, Ref* ref, u8 flag);
void fn_800F72C8(Mgr* mgr, Ref* ref, u8 flag);
void fn_800F77D4(Mgr* mgr, void* ref);
void fn_800F787C(Mgr* mgr, void* ref);
void fn_800F7BCC(Mgr* mgr, Entry* entry, s32 index);
void fn_800F9738(void* object, void* out, void* a, void* b);
void* fn_800FE118(void* a, void* b);
s32 fn_800FE6E4(void* a, void* b, void* c);
s32 fn_80105698(void* a, void* b);
void* fn_80114EC4(void* a, s32 b);
void fn_801167A4(void* a, void* b, void* c, void* d, void* e, void* f);
void* fn_801173DC(void* a, f32 total, f32 partial);
void* fn_80125294(void* a, s32 index);
void* fn_801252A8(void* a, s32 index);
u8 fn_801252BC(void* a, s32 index);
void fn_8012973C(void* a, void* b);
void fn_8012AF7C(void* list, void* a, Mgr* mgr);
void fn_8012B714(void* a, void* arg, Mgr* mgr);
s32 fn_80136080(void* a, void* b);
s32 fn_801362B8(void* a, void* b);
void fn_8002878C(void* a, s32 count, void* data);
s32 fn_800FE834(Host* host, void* arg);
s32 fn_800FE98C(Host* host, void* arg);
}

#define VT(obj) (*(void***)(obj))

typedef unsigned long long (*FnLL)(void* self, void* arg);
typedef void (*FnV2)(void* self, void* arg);
typedef void (*FnV3)(void* self, void* a, void* b);
typedef void (*FnV4)(void* self, void* a, void* b, void* c);
typedef void (*FnV0)(void* self);

#define mgrEntry(mgr, meta) ((Entry*)(mgr)->_10->_10[(mgr)->_44[(meta)->_08]])

static inline void* entryValue(Entry* entry) {
    if (entry->_18 >= 0)
        return entry->_10[entry->_18];
    if (entry->_08 != 0)
        return entry->_10[entry->_08 - 1];
    return entry->_14;
}

static inline void* poolTake(Pool* pool, void* callback, s32* indexOut) {
    if (pool->_14 >= pool->_08)
        fn_8012E2EC(pool, callback);
    s32 index = pool->_14;
    pool->_14 = index + 1;
    if (indexOut)
        *indexOut = index;
    return pool->_10[index];
}

static inline void addRefObj(void* object) {
    if (object)
        ((RefObj*)object)->_04++;
}

static inline void releaseObj(void* object) {
    if (object) {
        ((RefObj*)object)->_04--;
        if ((((RefObj*)object)->_04 & 0x7FFFFF) == 0)
            fn_800590E4(object);
    }
}

/* Append to an entry's value array (resize-if-needed, 4-byte elements),
 * as retail spells it inline in fn_800FED3C/fn_800FEF38. */
static inline void appendEntry(Entry* entry, void* value) {
    s32 count = entry->_08;
    if (count >= entry->_0C)
        fn_800282F4(entry, count + 1, 4);
    else
        entry->_08 = count + 1;
    entry->_10[count] = value;
}

class Vt88 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void vf88(void* arg); // +0x88
};

class Vt5C {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual unsigned long long vf5C(void* arg); // +0x5C
};

class Vt90 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual void vf90(void* a, void* b, void* c); // +0x90
};

extern "C" void fn_800FE7FC(void* arg0, void* arg1) {
    ((Vt88*)arg1)->vf88(arg0);
}

#pragma dont_inline on
extern "C" s32 fn_800FE834(Host* host, void* arg) {
    Mgr* mgr = host->_34;
    s32 slot = mgr->_44[lbl_80239590->_08];
    Entry* entry = (Entry*)mgr->_10->_10[slot];
    u8 mat[0x40];
    void* matPtr;
    void* vcallArg;
    unsigned long long pair;
    if (entry->_08 != 0) {
        void* value = entry->_10[entry->_08 - 1];
        matPtr = (char*)value + 0xC;
        pair = ((Vt5C*)host)->vf5C(value);
    } else {
        fn_800A66FC(mat);
        matPtr = mat;
        /* Retail leaves the value register untouched here: r4 still holds
         * fn_800A66FC's leftover. Do not initialise vcallArg. */
        pair = ((Vt5C*)host)->vf5C(vcallArg);
    }
    /* Retail forwards the pair in r7:r8 and leaves r6 holding mgr. */
    fn_801167A4(arg, host, matPtr, mgr, (void*)(u32)(pair >> 32), (void*)(u32)pair);
    return 0;
}

#pragma dont_inline reset

extern "C" s32 fn_800FE920(void* arg0, Host* arg1) {
    void* tmp = fn_800FE118(arg1, arg0);
    fn_800A6E3C((char*)arg1 + lbl_8024091C->_08, tmp);
    return fn_800FE6E4(tmp, arg1, arg0);
}

#pragma dont_inline on
extern "C" s32 fn_800FE98C(Host* host, void* arg) {
    unsigned long long pair = ((Vt5C*)host)->vf5C(arg);
    ((Vt90*)arg)->vf90((void*)(u32)pair, (void*)(u32)(pair >> 32), (void*)(u32)pair);
    Mgr* mgr = host->_34;
    Entry* entry = mgrEntry(mgr, lbl_80239590);
    void* value = 0;
    u32 n = (u32)entry->_08;
    if (n)
        value = entry->_10[n - 1];
    void* matPtr = 0;
    if (value)
        matPtr = (char*)value + 0xC;
    void* dst = (char*)arg + lbl_80240924->_08;
    if (matPtr)
        fn_800A6E3C(dst, matPtr);
    else
        fn_800A66FC(dst);
    return fn_800FE834(host, arg);
}

#pragma dont_inline reset

class Vt80 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void vf80(); // +0x80
};

class Vt74 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void vf74(void* a, void* b); // +0x74
};

struct Arg1_1CList {
    u8 _00[0x1C];
    Arr* _1C;
};

extern "C" s32 fn_800FEA88(Host* host, void* arg) {
    ((Vt80*)arg)->vf80();
    Mgr* mgr = host->_34;
    Arr* list = ((Arg1_1CList*)arg)->_1C;
    for (s32 i = 0; i < list->_08; i++) {
        void* item = fn_80114EC4(list->_10[i], 0);
        s32 off = lbl_80240924->_08;
        s32 index;
        void* wrapper = poolTake(host->_48, (void*)fn_80093924, &index);
        ((Vt74*)wrapper)->vf74((char*)item + off, (void*)index);
        fn_800F77D4(mgr, wrapper);
        fn_800FE98C(host, item);
        fn_800F787C(mgr, wrapper);
    }
    return 0;
}

struct Arg1_3C {
    u8 _00[0x3C];
    RefObj* _3C;
};

extern "C" s32 fn_800FEBA0(Host* host, Arg1_3C* arg) {
    Mgr* mgr = host->_34;
    Entry* entry = mgrEntry(mgr, lbl_80239590);
    void* value = 0;
    if (entry->_08 != 0)
        value = entry->_10[entry->_08 - 1];
    u8 tmpMat[0x40];
    u8 outMat[0x40];
    void* hostA4 = (char*)host + 0xA4;
    if (value) {
        fn_800A67F4(tmpMat, (char*)value + 0xC, hostA4);
        fn_800F9738(arg, outMat, tmpMat, hostA4);
    } else {
        fn_800F9738(arg, outMat, lbl_802399F0, hostA4);
    }
    RefObj* wrapper = (RefObj*)poolTake(host->_48, (void*)fn_80093924, 0);
    addRefObj(wrapper);
    releaseObj(arg->_3C);
    arg->_3C = wrapper;
    fn_800A67F4((char*)wrapper + 0xC, outMat, (char*)host + 0x64);
    fn_800F77D4(mgr, wrapper);
    s32 result = fn_801362B8(host, arg);
    fn_800F787C(mgr, wrapper);
    return result == 2 ? 2 : 0;
}

struct Arg1_20_24 {
    u8 _00[0x20];
    Arr* _20;
    u8 _24;
};

extern "C" s32 fn_800FED3C(Host* host, Arg1_20_24* arg) {
    Arr* list = arg->_20;
    Mgr* mgr = host->_34;
    for (s32 i = 0; i < list->_08; i++) {
        Ref* ref = (Ref*)list->_10[i];
        s32 slot = ref->_0A + mgr->_44[ref->_08];
        Entry* entry = (Entry*)mgr->_10->_10[slot];
        if (entry->_18 < 0)
            entry->_18 = entry->_08;
        appendEntry(entry, ref);
        fn_800F7BCC(mgr, entry, slot);
    }
    if (arg->_24 != 0) {
        fn_800F6D10(mgr, host->_40);
        void* first = *(void**)((char*)host->_44 + 8);
        fn_8002878C(*(void**)((char*)first + 0xC), host->_40->_08, host->_40->_10);
    }
    s32 result = fn_801362B8(host, arg);
    for (s32 i = list->_08 - 1; i >= 0; i--) {
        Ref* ref = (Ref*)list->_10[i];
        s32 slot = ref->_0A + mgr->_44[ref->_08];
        Entry* entry = (Entry*)mgr->_10->_10[slot];
        if (entry->_1C) {
            void* last = entry->_10[entry->_08 - 1];
            if (last == ref)
                entry->_1C(last, mgr->_30);
        }
        entry->_08--;
        if (entry->_08 == entry->_18)
            entry->_18 = -1;
        fn_800F7BCC(mgr, entry, slot);
    }
    return result == 2 ? 2 : 0;
}

extern "C" s32 fn_800FEF38(Host* host, Arg1_20_24* arg) {
    Arr* list = arg->_20;
    Mgr* mgr = host->_34;
    for (s32 i = 0; i < list->_08; i++) {
        Ref* ref = (Ref*)list->_10[i];
        s32 slot = ref->_0A + mgr->_44[ref->_08];
        Entry* entry = (Entry*)mgr->_10->_10[slot];
        appendEntry(entry, ref);
        fn_800F7BCC(mgr, entry, slot);
    }
    if (arg->_24 != 0) {
        fn_800F6D10(mgr, host->_40);
        void* first = *(void**)((char*)host->_44 + 8);
        fn_8002878C(*(void**)((char*)first + 0xC), host->_40->_08, host->_40->_10);
    }
    s32 result = fn_801362B8(host, arg);
    for (s32 i = list->_08 - 1; i >= 0; i--) {
        Ref* ref = (Ref*)list->_10[i];
        s32 slot = ref->_0A + mgr->_44[ref->_08];
        Entry* entry = (Entry*)mgr->_10->_10[slot];
        if (entry->_1C)
            entry->_1C(entry->_10[entry->_08 - 1], mgr->_30);
        entry->_08--;
        fn_800F7BCC(mgr, entry, slot);
    }
    return result == 2 ? 2 : 0;
}

struct Arg1_Flags {
    u8 _00[0x14];
    s32 _14;
    u8 _18[0x24 - 0x18];
    u8 _24;
};

extern "C" s32 fn_800FF100(Host* host, Arg1_Flags* arg) {
    if (arg->_24 == 0)
        return 0;
    if (arg->_14 & 0x20)
        return 0;
    Mgr* mgr = host->_34;
    Meta* metaC0 = lbl_802397C0;
    Wrap58* wrap25 = 0;
    void* var29 = 0;
    u8 flag30 = 0;
    Entry* entry = mgrEntry(mgr, metaC0);
    s32 has = (u32)entry->_08 != 0;
    if (has) {
        var29 = fn_800936D8();
        fn_800F77D4(mgr, var29);
        Entry* entry2 = mgrEntry(mgr, metaC0);
        void* src = 0;
        if (entry2->_08 != 0)
            src = entry2->_10[entry2->_08 - 1];
        wrap25 = (Wrap58*)poolTake(host->_58, (void*)fn_8009C80C, 0);
        s32 count = ((SrcVal*)src)->_18->_08;
        fn_8005BAB8(wrap25->_18, count);
        if (wrap25->_18->_0C > wrap25->_18->_08)
            fn_800281F0(wrap25->_18, wrap25->_18->_08, 4);
        if (wrap25->_14 < count) {
            wrap25->_10 = fn_8004B244(wrap25->_10, count << 6, 0x10);
            wrap25->_14 = count;
        }
        fn_8009C258(wrap25, (char*)src + lbl_802397C8->_08, (char*)src + lbl_802397CC->_08);
        for (s32 i = 0; i < count; i++) {
            RefObj* item = (RefObj*)poolTake(host->_5C, (void*)fn_8013E608, 0);
            void* srcElem = ((SrcVal*)src)->_18->_10[i];
            fn_800A6E3C((char*)item + 8, (char*)srcElem + lbl_80242554->_08);
            addRefObj(item);
            releaseObj(wrap25->_18->_10[i]);
            if (wrap25->_18->_08 != 0 && i >= 0 && i < wrap25->_18->_08)
                wrap25->_18->_10[i] = item;
        }
        fn_800F77D4(mgr, wrap25);
    } else {
        Entry* entryE0 = mgrEntry(mgr, lbl_802397E0);
        void* value = entryValue(entryE0);
        if (((Byte0C*)value)->_0C != 0) {
            Arr* lst = host->_F8;
            void* item18 = 0;
            if (lst->_08 > 0)
                item18 = lst->_10[lst->_08 - 1];
            if (item18) {
                s32 index;
                var29 = poolTake(host->_48, (void*)fn_80093924, &index);
                ((FnV3)VT(var29)[0x74 / 4])(var29, item18, (void*)index);
                fn_800F77D4(mgr, var29);
                flag30 = 1;
            }
        }
    }
    fn_8012AF7C(host->_44, arg, mgr);
    if (has) {
        fn_800F787C(mgr, wrap25);
        fn_800F787C(mgr, var29);
    } else if (flag30) {
        fn_800F787C(mgr, var29);
    }
    return 0;
}

struct Arg1_514 {
    u8 _00[0x1C];
    Arr* _1C;
    Arr* _20;
    u8 _24[0x28 - 0x24];
    u8 _28;
    u8 _29[0x38 - 0x29];
    s32 _38;
};

extern "C" s32 fn_800FF514(Host* host, Arg1_514* arg) {
    s32 count31 = arg->_1C ? arg->_1C->_08 : 0;
    if (count31 == 0)
        return 0;
    Mgr* mgr = host->_34;
    Entry* entry = mgrEntry(mgr, lbl_80239590);
    void* value = entryValue(entry);
    void* matPtr = (char*)value + 0xC;
    Arr* list20 = arg->_20;
    for (s32 i = 0; i < list20->_08; i++) {
        void* obj23 = 0;
        if (fn_801252BC(arg, i) != 0) {
            obj23 = fn_801252A8(arg, i);
            if (obj23) {
                void* src = fn_80125294(arg, i);
                if (matPtr) {
                    u8 buf[0x40];
                    fn_800A66FC(buf);
                    fn_800A67F4(buf, src, matPtr);
                    ((FnV2)VT(obj23)[0x74 / 4])(obj23, buf);
                } else {
                    ((FnV2)VT(obj23)[0x74 / 4])(obj23, src);
                }
                fn_800F77D4(mgr, obj23);
            }
            Arr* node = (Arr*)list20->_10[i];
            for (s32 j = 0; j < node->_08; j++)
                fn_800F77D4(mgr, node->_10[j]);
            if (arg->_38 == 0) {
                fn_80136080(host, arg->_1C->_10[i % count31]);
            } else if (arg->_38 == 1) {
                for (s32 k = 0; k < count31; k++)
                    fn_80136080(host, arg->_1C->_10[k]);
            }
            if (arg->_28 == 0) {
                for (s32 j = node->_08 - 1; j >= 0; j--)
                    fn_800F787C(mgr, node->_10[j]);
                if (obj23)
                    fn_800F787C(mgr, obj23);
            }
        }
    }
    if (arg->_28 == 0)
        return 0;
    for (s32 i = list20->_08 - 1; i >= 0; i--) {
        if (fn_801252BC(arg, i) != 0) {
            Arr* node = (Arr*)list20->_10[i];
            for (s32 j = node->_08 - 1; j >= 0; j--)
                fn_800F787C(mgr, node->_10[j]);
            void* obj = fn_801252A8(arg, i);
            if (obj)
                fn_800F787C(mgr, obj);
        }
    }
    return 0;
}

extern "C" s32 fn_800FF834(void* arg0, void* arg1) {
    void* tmp = fn_800FE118(arg1, arg0);
    return fn_800FE6E4(tmp, arg1, arg0);
}

extern "C" s32 fn_800FF880(Host* host, Arg1_1CList* arg) {
    fn_8012B714(host->_44, arg, host->_34);
    Mgr* mgr = host->_34;
    Entry* entry = mgrEntry(mgr, lbl_80239590);
    void* value = entryValue(entry);
    u8 mat[0x40];
    fn_800A67F4(mat, (char*)value + 0xC, (char*)host + 0xA4);
    Arr* list = arg->_1C;
    for (s32 i = 0; i < list->_08; i++) {
        RefObj* item = (RefObj*)list->_10[i];
        f32 outVec[3];
        fn_800AD8E4(outVec, (char*)item + lbl_802394EC->_08, mat);
        item->_74 = outVec[0];
        item->_78 = outVec[1];
        item->_7C = outVec[2];
        if (item->_0C == 0 || item->_0C == 2) {
            f32 outVec2[3];
            fn_800AD880(outVec2, (char*)item + lbl_802394FC->_08, mat);
            item->_80 = outVec2[0];
            item->_84 = outVec2[1];
            item->_88 = outVec2[2];
        }
    }
    return 0;
}

extern "C" s32 fn_800FF9F4(Host* host, Arg1_20_24* arg) {
    void* list44 = host->_44;
    fn_8012973C(list44, host->_34);
    s32 state = fn_80105698(arg, host);
    if (state == 0) {
        void* first = *(void**)((char*)list44 + 8);
        fn_8002878C(*(void**)((char*)first + 0xC), arg->_20->_08, arg->_20->_10);
        return 0;
    }
    if (state == 4 || state == 1)
        return 0;
    return fn_801362B8(host, arg) == 2 ? 2 : 0;
}

extern "C" s32 fn_800FFAA4(Host* host, Arg1_20_24* arg) {
    Arr* list = arg->_20;
    for (s32 i = 0; i < list->_08; i++)
        fn_800F6FB0(host->_34, (Ref*)list->_10[i], 0);
    fn_801362B8(host, arg);
    for (s32 i = list->_08 - 1; i >= 0; i--)
        fn_800F72C8(host->_34, (Ref*)list->_10[i], 0);
    return 0;
}

struct ArgFloat {
    u8 _00[0x34];
    f32 _34;
    f32 _38;
    f32 _3C;
};

extern "C" s32 fn_800FFB58(Host* host, ArgFloat* arg) {
    f32 vec[3];
    vec[0] = arg->_34;
    vec[1] = arg->_38;
    vec[2] = arg->_3C;
    Mgr* mgr = host->_34;
    Entry* entry = mgrEntry(mgr, lbl_80239590);
    void* value = entryValue(entry);
    f32 outVec[3];
    fn_800AD8E4(outVec, vec, (char*)value + 0xC);
    f32 xx = outVec[0] * outVec[0];
    f32 yy = outVec[1] * outVec[1];
    f32 zz = outVec[2] * outVec[2];
    /* Retail leaves zz in f2 at the call, so it is the second float arg. */
    void* result = fn_801173DC(arg, zz + (xx + yy), zz);
    if (result)
        return fn_80136080(host, result) == 2 ? 2 : 0;
    return 0;
}
