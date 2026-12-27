// REL unit .text 0x1F0BD8..0x1F1348: build the seven-object list
// through fn_800F5AD0/fn_80089F80/fn_80089144/fn_8009ACD8/
// fn_8008CC54/fn_8008C8E0/fn_800924F0/fn_8009A8B4 (each preceded by
// fn_8005A8B4(arg0)), configure them through slots
// 0x58/0x74/0x78, append them to the head's +0x20 list and release
// the locals; then the fn_1_1F0EE8 two-record registration loop.
// Verified against the retail disassembly. Type and member names
// are placeholders.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and
// arguments; one dead conditional release site of the retail RefT
// assignment is optimized away by GC/2.7 here.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
};

struct HeadObj {
    u8 pad000[0x20];
    void* f20;        // +0x20
};

struct MidObj {
    u8 pad000[0x3C];
    s32 f3C;          // +0x3C
};

struct Rec10 {
    u8 pad000[0x2C];
    Rt* f2C;          // +0x2C
    u32 f30;          // +0x30
};

struct SelfBD8 {
    u8 pad000[0x24];
    void* slots24[2]; // +0x24
};

struct Vt74 {
    u8 pad000[0x58];
    void (*slot58)(void* self, s32 a);        // +0x58
    u8 pad5C[0x74 - 0x5C];
    void (*slot74)(void* self, s32 a);        // +0x74
    void (*slot78)(void* self, s32 a);        // +0x78
};

struct Vt74R {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a);        // +0x74
    void* (*slot78)(void* self, void* a);     // +0x78
};

struct Vt7C {
    u8 pad000[0x7C];
    void (*slot7C)(void* self, void* a);      // +0x7C
    void (*slot80)(void* self, void* a);      // +0x80
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* item);
HeadObj* fn_800F5AD0(void* a);
Rt* fn_80089F80(void* a);
Rt* fn_80089144(void* a);
Rt* fn_8009ACD8(void* a);
Rt* fn_8008CC54(void* a);
Rt* fn_8008C8E0(void* a);
Rt* fn_800924F0(void* a);
Rt* fn_8009A8B4(void* a);
MidObj* fn_80097A64(void* a);
Rt* fn_800CC6E4(int pool);
void fn_80097578(void* self, void* arg1, s32 index);
Rt* fn_80098284(int pool);
Rt* fn_8009A3FC(void* a);
void fn_800A66FC(void* a);
void fn_80112E94(void* a, void* b);
Rt* fn_1_1F00D4(void* a);
void fn_1_1F20A4(void* a, void* b, void* c, s32 d);
extern void* lbl_8023973C;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

extern "C" HeadObj* fn_1_1F0BD8(void* arg0) {
    HeadObj* head = fn_800F5AD0(fn_8005A8B4(arg0));
    Rt* sp20 = fn_80089F80(fn_8005A8B4(arg0));
    Rt* sp1C = fn_80089144(fn_8005A8B4(arg0));
    Rt* sp18 = fn_8009ACD8(fn_8005A8B4(arg0));
    Rt* sp14 = fn_8008CC54(fn_8005A8B4(arg0));
    Rt* sp10 = fn_8008C8E0(fn_8005A8B4(arg0));
    Rt* spC = fn_800924F0(fn_8005A8B4(arg0));
    Rt* sp8 = fn_8009A8B4(fn_8005A8B4(arg0));
    ((Vt74*)*(void***)spC)->slot74(spC, 0);
    ((Vt74*)*(void***)sp20)->slot74(sp20, 1);
    ((Vt74*)*(void***)sp18)->slot58(sp18, 0);
    ((Vt74*)*(void***)sp18)->slot74(sp18, 1);
    ((Vt74*)*(void***)sp14)->slot74(sp14, 0);
    ((Vt74*)*(void***)sp10)->slot74(sp10, 0);
    ((Vt74*)*(void***)sp1C)->slot74(sp1C, 4);
    ((Vt74*)*(void***)sp1C)->slot78(sp1C, 5);
    ((Vt74*)*(void***)sp8)->slot74(sp8, 1);
    ((Vt74*)*(void***)sp8)->slot58(sp8, 0);
    fn_8005B9F8(head->f20, sp20);
    fn_8005B9F8(head->f20, sp18);
    fn_8005B9F8(head->f20, sp14);
    fn_8005B9F8(head->f20, sp10);
    fn_8005B9F8(head->f20, sp1C);
    fn_8005B9F8(head->f20, spC);
    fn_8005B9F8(head->f20, sp8);
    releaseRef(sp8);
    releaseRef(spC);
    releaseRef(sp10);
    releaseRef(sp14);
    releaseRef(sp18);
    releaseRef(sp1C);
    releaseRef(sp20);
    return head;
}

extern "C" s32 fn_1_1F0EE8(SelfBD8* arg0, Rec10* arg1) {
    Rt* sp14 = 0;
    Rt* sp10 = 0;
    HeadObj* head = fn_1_1F0BD8(arg0);
    fn_80112E94(arg0, head);
    for (int iter = 0; iter < 2; iter++) {
        releaseRef(sp14);
        sp14 = 0;
        Rec10* rec = (Rec10*)((char*)arg1 + iter * 0x3C);
        Rt* var;
        if (rec->f2C != 0) {
            var = rec->f2C;
        } else if (rec->f30 != 0) {
            void* created = fn_8005A8B4(arg0);
            Rt* pool = fn_800CC6E4((int)created);
            if (((Vt74R*)*(void***)pool)->slot78(pool, (void*)rec->f30) != 0) {
                MidObj* mid = fn_80097A64(created);
                mid->f3C = 1;
                var = (Rt*)mid;
                fn_80097578(mid, pool, 0);
                releaseRef(pool);
            } else {
                releaseRef(pool);
                var = 0;
            }
        } else {
            var = 0;
        }
        Rt* listHead = (Rt*)fn_800F5AD0(fn_8005A8B4(arg0));
        Rt* sp8 = fn_80098284((int)fn_8005A8B4(arg0));
        Rt* mid = fn_8009A3FC(fn_8005A8B4(arg0));
        releaseRef(sp14);
        sp14 = mid;
        if (var != 0) {
            ((Vt74*)*(void***)var)->slot74(var, 0);
            ((Vt74*)*(void***)var)->slot78(var, 2);
            ((Vt7C*)*(void***)var)->slot7C(var, (void*)1);
            ((Vt7C*)*(void***)var)->slot80(var, (void*)1);
            ((MidObj*)var)->f3C = 0;
            ((Vt74*)*(void***)var)->slot74(var, 1);
            ((Vt74*)*(void***)var)->slot78(var, 1);
        }
        ((Vt74*)*(void***)sp8)->slot58(sp8, 0);
        ((Vt74*)*(void***)sp8)->slot78(sp8, (s32)var);
        ((Vt74*)*(void***)sp14)->slot58(sp14, 0);
        s32 globOff = *(s32*)((char*)lbl_8023973C + 8);
        fn_800A66FC((char*)sp14 + globOff);
        fn_8005B9F8(((HeadObj*)listHead)->f20, sp8);
        fn_8005B9F8(((HeadObj*)listHead)->f20, sp14);
        releaseRef(sp8);
        void* created2 = fn_8005A8B4(arg0);
        releaseRef(sp10);
        sp10 = fn_1_1F00D4(created2);
        fn_80112E94(head, listHead);
        fn_80112E94(listHead, sp10);
        arg0->slots24[iter] = sp10;
        fn_1_1F20A4(sp10, (char*)rec + 4, (char*)sp14 + globOff + 0x30, iter * 4 + 0x24);
        releaseRef(listHead);
        releaseRef(var);
    }
    releaseRef((Rt*)head);
    releaseRef(sp10);
    releaseRef(sp14);
    return 1;
}
