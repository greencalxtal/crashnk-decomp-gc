// REL unit .text 0x1D9614..0x1D9E90: refresh a scene object's collision
// and window, walk its entries into the pending list, and rebuild the
// global scene state.
// fn_1_1D9614(obj, flag): rebuilds obj+0x3C through fn_1_1D7844 when the
// +0x40 handle's count at +8 exceeds 1 (counted local), and when flag is
// 0 resets the +0x2C/+0x30/+0x34 window to the table count at +0x1C->+8.
// fn_1_1D9718(obj): when lbl_1_bss_53928 is present and empty, appends
// every window entry of each valid (lbl_1_bss_53260) table entry to it
// through fn_8005BE88, bracketed by fn_1_1DA200 calls.
// fn_1_1D9824(obj, flag): installs obj in the state at +0x380, recounts
// valid entries into +0x384 (flag 0), records the last lbl_1_bss_531D0 /
// lbl_1_bss_531CC entry indices at +0x6A4/+0x6A8, then reassigns the five
// handles at +0x660..+0x6A0 from fn_1_1D5654/fn_8002642C/fn_8005C2D4
// (current object from lbl_1_bss_730+0x60 when +0x6AC==1 and
// fn_1_1DA200()==1, else null). Type/member names are placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Table {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
};

struct Handle {
    u8 pad00[8];
    s32 count8;       // +0x08
};

struct Obj {
    u8 pad00[0x1C];
    Table* table;     // +0x1C
    u8 pad20[0x2C - 0x20];
    s32 win2C;        // +0x2C
    s32 win30;        // +0x30
    s32 win34;        // +0x34
    u8 pad38[4];
    void* collision;  // +0x3C
    Rt* handle40;     // +0x40 (count at +8 through Handle view)
};

struct Pending {
    u8 pad00[8];
    s32 count;        // +0x08
};

struct State {
    u8 pad000[0x380];
    Obj* field380;    // +0x380
    s32 count384;     // +0x384
    u8 pad388[0x660 - 0x388];
    Rt* f660;         // +0x660
    u8 pad664[0xC];
    Rt* f670;         // +0x670
    u8 pad674[0xC];
    Rt* f680;         // +0x680
    u8 pad684[0xC];
    Rt* f690;         // +0x690
    u8 pad694[0xC];
    Rt* f6A0;         // +0x6A0
    s32 f6A4;         // +0x6A4
    s32 f6A8;         // +0x6A8
    s32 f6AC;         // +0x6AC
};

struct Pool730 {
    u8 pad00[0x60];
    void* field60;    // +0x60
};

extern "C" {
void fn_80058A2C(void* obj);
void* fn_1_1D7844(Rt** h, int* arg);
s32 fn_1_1DA200();
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
void fn_8005BE88(void* list, void* item);
void* fn_1_1D5654(void* obj);
void* fn_8002642C(void* obj);
void* fn_8005C2D4(void* obj);
extern State lbl_1_bss_53298;
extern void* lbl_1_bss_53260;
extern void* lbl_1_bss_531CC;
extern void* lbl_1_bss_531D0;
extern s32 lbl_1_bss_5361C;
extern Pending* lbl_1_bss_53928;
extern Pool730* lbl_1_bss_730;
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void assign660(Rt** slot, Rt* value) {
    keepRef(value);
    releaseRef(*slot);
    *slot = value;
}

extern "C" void fn_1_1D9614(Obj* arg0, u8 arg1) {
    fn_80058A2C(arg0);
    Rt* h = arg0->handle40;
    if (h && ((Handle*)h)->count8 > 1) {
        Rt* sp8 = h;
        keepRef(sp8);
        arg0->collision = fn_1_1D7844(&sp8, 0);
        releaseRef(sp8);
    }
    if (arg1 == 0) {
        s32 cnt = arg0->table ? arg0->table->count : 0;
        if (cnt != arg0->win34 + arg0->win30 + arg0->win2C) {
            fn_1_1DA200();
            arg0->win34 = 0;
            arg0->win30 = 0;
            s32 cnt2 = arg0->table ? arg0->table->count : 0;
            arg0->win2C = cnt2;
        }
    }
}

extern "C" void fn_1_1D9718(Obj* arg0) {
    if (lbl_1_bss_53928 != 0 && lbl_1_bss_53928->count <= 0) {
        for (int i = 0; i < lbl_1_bss_5361C; i++) {
            void* entry = arg0->table->items[i];
            if (entry && fn_8005A5AC(entry, lbl_1_bss_53260) != 0) {
            } else {
                entry = 0;
            }
            fn_1_1DA200();
            if (entry) {
                fn_1_1DA200();
                Obj* e = (Obj*)entry;
                for (int j = 0; j < e->win34 + e->win30 + e->win2C; j++)
                    fn_8005BE88(lbl_1_bss_53928, e->table->items[j]);
            }
        }
    }
}

extern "C" void fn_1_1D9824(Obj* arg0, u8 arg1) {
    fn_80058A2C(arg0);
    State* state = &lbl_1_bss_53298;
    state->field380 = arg0;
    state->count384 = 0;
    if (arg1 == 0) {
        for (int i = 0; i < arg0->table->count; i++) {
            void* entry = arg0->table->items[i];
            if (entry && fn_8005A5AC(entry, lbl_1_bss_53260) != 0) {
            } else {
                entry = 0;
            }
            Rt* tmp = (Rt*)entry;
            keepRef(tmp);
            if (tmp)
                state->count384 = state->count384 + 1;
            releaseRef(tmp);
        }
    }
    for (int i = 0; i < arg0->table->count; i++) {
        void* entry = arg0->table->items[i];
        if (entry && fn_8005A5AC(entry, lbl_1_bss_531D0) != 0)
            state->f6A4 = i;
        entry = arg0->table->items[i];
        if (entry && fn_8005A5AC(entry, lbl_1_bss_531CC) != 0)
            state->f6A8 = i;
    }
    void* current;
    if (state->f6AC == 1) {
        current = lbl_1_bss_730->field60;
    } else {
        current = 0;
    }
    {
        Rt* spC = 0;
        Rt* sp10 = 0;
        int haveC = 0;
        int have10 = 0;
        Rt* value;
        if (fn_1_1DA200() == 1) {
            sp10 = (Rt*)fn_1_1D5654(current);
            value = sp10;
            have10 = 1;
        } else {
            spC = (Rt*)fn_1_1D5654(0);
            value = spC;
            haveC = 1;
        }
        assign660(&state->f660, value);
        if (haveC)
            releaseRef(spC);
        if (have10)
            releaseRef(sp10);
    }
    {
        Rt* spC = 0;
        Rt* sp10 = 0;
        int haveC = 0;
        int have10 = 0;
        Rt* value;
        if (fn_1_1DA200() == 1) {
            sp10 = (Rt*)fn_8002642C(current);
            value = sp10;
            have10 = 1;
        } else {
            spC = (Rt*)fn_8002642C(0);
            value = spC;
            haveC = 1;
        }
        assign660(&state->f670, value);
        if (haveC)
            releaseRef(spC);
        if (have10)
            releaseRef(sp10);
    }
    {
        Rt* spC = 0;
        Rt* sp10 = 0;
        int haveC = 0;
        int have10 = 0;
        Rt* value;
        if (fn_1_1DA200() == 1) {
            sp10 = (Rt*)fn_8005C2D4(current);
            value = sp10;
            have10 = 1;
        } else {
            spC = (Rt*)fn_8005C2D4(0);
            value = spC;
            haveC = 1;
        }
        assign660(&state->f680, value);
        if (haveC)
            releaseRef(spC);
        if (have10)
            releaseRef(sp10);
    }
    {
        Rt* spC = 0;
        Rt* sp10 = 0;
        int haveC = 0;
        int have10 = 0;
        Rt* value;
        if (fn_1_1DA200() == 1) {
            sp10 = (Rt*)fn_8005C2D4(current);
            value = sp10;
            have10 = 1;
        } else {
            spC = (Rt*)fn_8005C2D4(0);
            value = spC;
            haveC = 1;
        }
        assign660(&state->f690, value);
        if (haveC)
            releaseRef(spC);
        if (have10)
            releaseRef(sp10);
    }
    {
        Rt* spC = 0;
        Rt* sp10 = 0;
        int haveC = 0;
        int have10 = 0;
        Rt* value;
        if (fn_1_1DA200() == 1) {
            sp10 = (Rt*)fn_8005C2D4(current);
            value = sp10;
            have10 = 1;
        } else {
            spC = (Rt*)fn_8005C2D4(0);
            value = spC;
            haveC = 1;
        }
        assign660(&state->f6A0, value);
        if (haveC)
            releaseRef(spC);
        if (have10)
            releaseRef(sp10);
    }
}
