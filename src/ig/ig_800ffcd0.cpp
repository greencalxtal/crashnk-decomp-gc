// Engine unit .text 0x800FFCD0..0x800FFEC4 (retail fn_800FFCD0, 1 function).
// Pushes each ref list of the argument into the slot manager at host+0x34
// around the fn_801362B8 traversal, then pops them again in reverse order.
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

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
    u8 _14[8];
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

struct Ref {
    u8 _00[8];
    s16 _08;
    s16 _0A;
};

class Query {
public:
    virtual void d08(); virtual void d0C(); virtual void d10(); virtual void d14();
    virtual void d18(); virtual void d1C(); virtual void d20(); virtual void d24();
    virtual void d28(); virtual void d2C(); virtual void d30(); virtual void d34();
    virtual void d38(); virtual void d3C(); virtual void d40(); virtual void d44();
    virtual void d48(); virtual void d4C();
    virtual s32 v50(s32 kind); // +0x50
};

struct Host {
    u8 _00[0x20];
    Query* _20;
    u8 _24[0x10];
    Mgr* _34;
    u8 _38[0xC];
    void* _44;
};

struct Arg {
    u8 _00[0x3C];
    s16 _3C;
    u8 _3E[2];
    u8 _40;
    u8 _41[3];
    Arr* _44;
};

extern "C" {
void fn_800282F4(void* array, s32 count, s32 elementSize);
void fn_800F7BCC(Mgr* mgr, Entry* entry, s32 index);
void fn_8011C3FC(void* arg);
void fn_8012B7F0(void* a, void* b, s32 c);
void fn_8012B8F8(void* a);
s32 fn_801362B8(void* a, void* b);
}

static inline void appendEntry(Entry* entry, Ref* const& value) {
    s32 count = entry->_08;
    if (count >= entry->_0C)
        fn_800282F4(entry, count + 1, 4);
    else
        entry->_08 = count + 1;
    entry->_10[count] = value;
}

extern "C" s32 fn_800FFCD0(Host* host, Arg* arg) {
    Mgr* mgr = host->_34;
    if (arg->_40 == 0) {
        arg->_3C = host->_20->v50(8);
        fn_8011C3FC(arg);
    }
    s32 n = arg->_44->_08;
    fn_8012B7F0(host->_44, 0, 0);
    for (s32 i = 0; i < n; i++) {
        Arr* list = (Arr*)arg->_44->_10[i];
        void** refs = list->_10;
        for (s32 j = 0; j < list->_08; j++) {
            Ref* ref = (Ref*)refs[j];
            s32 slot = ref->_0A + mgr->_44[ref->_08];
            Entry* entry = (Entry*)mgr->_10->_10[slot];
            appendEntry(entry, (Ref*)refs[j]);
            fn_800F7BCC(mgr, entry, slot);
        }
        fn_801362B8(host, arg);
        for (s32 j = list->_08 - 1; j >= 0; j--) {
            Ref* ref = (Ref*)refs[j];
            s32 slot = ref->_0A + mgr->_44[ref->_08];
            Entry* entry = (Entry*)mgr->_10->_10[slot];
            if (entry->_1C)
                entry->_1C(entry->_10[entry->_08 - 1], mgr->_30);
            entry->_08--;
            fn_800F7BCC(mgr, entry, slot);
        }
    }
    fn_8012B8F8(host->_44);
    return 0;
}
