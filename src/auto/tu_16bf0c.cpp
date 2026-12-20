// REL unit .text 0x16BF0C..0x16C1C8 (auto carve). MATCHING.
//
// fn_1_16BF0C is the remove-first-match sibling of the append at 0x16BEF0
// (src/rel/rel_16bef0.cpp) and of fn_1_172D70 (src/rel/rel_172d70.cpp, whose
// retail instructions are identical with +0x40/+0x44 instead of +0x30/+0x34).
//
// fn_1_16BF90 is a per-frame worker of the VV event/file system, the sibling
// of fn_1_172DF4 (src/rel/rel_172df4.cpp): it pulls the iterator range of the
// list at self+0x10, takes the first entry, pumps the event stream through
// fn_1_16C1C8, then runs one event entry through its state machine against
// the millisecond clock at lbl_1_bss_49064+0x9E8. State at self+0x04:
// 0 idle, 2 pre-run, 4 running (2/4 are the only states that reach the
// per-entry logic), and self+0x20 caches the last clock stamp against the
// per-frame budget 1000/self+0x1C.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.
//
// Matching notes (each one flips bytes):
//  - `cur` must be declared at the top, not where it is first assigned:
//    mwcc's register allocator then gives the list head r31 and the global
//    base r30, as retail does.
//  - the iterator comparison goes through a u8-returning operator== and an
//    inline u8 pass-through; with a plain pointer compare mwcc emits
//    `cmplw` instead of retail's `subf, cntlzw, extrwi.` (same trick as
//    src/rel/rel_a451c.cpp).
//  - the entry is dereferenced by re-reading the list head, and the slot
//    table is indexed through a `char**` at +0x40: both make mwcc pick
//    retail's addressing form.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern "C" {
extern void* lbl_1_bss_49064;

void* memmove(void* dst, const void* src, unsigned int size);

void fn_1_169A54(void** out, void* owner);
void fn_1_169A60(void** out, void* owner);
void fn_1_16B2A4(void* p);
void fn_1_16B4CC(void* p);
void fn_1_16BA30(void* p, int a);
bool fn_1_16C1C8(void* p);
void fn_1_16C6B0(void* p);
void fn_1_16C764(void* p, void* q);
void fn_1_16E650(void* p);
void fn_1_170B24(void* a, void* b, u8 c, int d);
void fn_1_171094(void* a, void* b);
u8 fn_1_171680(void* p);
void fn_1_171868(void* p, u8 a);
void fn_1_171908(void* p);
}

// The extra u8 layer around a comparison is what makes mwcc materialise the
// boolean (subf, cntlzw, extrwi.) before branching (see src/rel/rel_a451c.cpp).
struct NodeRef {
    void* node;
};

static inline u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }

static inline u8 Test(u8 value) { return value; }

// Remove the first word equal to `key` from the array at +0x30 (count +0x34).
extern "C" void fn_1_16BF0C(char* self, unsigned int key) {
    unsigned int n = *(unsigned int*)(self + 0x34);
    for (unsigned int i = 0; i < n; i++) {
        char* p = *(char**)(self + 0x30) + i * 4;
        if (*(unsigned int*)p == key) {
            memmove(p, p + 4, (n - i - 1) * 4);
            (*(int*)(self + 0x34))--;
            break;
        }
    }
}

extern "C" int fn_1_16BF90(char* self) {
    char* p = self;
    void* cur;
    char* g = (char*)lbl_1_bss_49064;

    char* lst = *(char**)(p + 0x10);
    void* end;
    void* it;
    fn_1_169A60(&it, *(void**)(lst + 4));
    *(void**)(lst + 8) = it;
    fn_1_169A54(&end, *(void**)(lst + 4));
    NodeRef first;
    first.node = *(void**)(lst + 8);
    NodeRef limit;
    limit.node = end;
    if (Test(first == limit)) {
        cur = 0;
    } else {
        cur = *(void**)(*(char**)(lst + 8) + 8);
    }

    u32 now = *(u32*)(g + 0x9E8);
    if (*(int*)(p + 4) == 0) {
        return 0;
    }
    if (fn_1_16C1C8(p) == 0) {
        fn_1_16BA30(p, *(int*)(p + 8));
        return 0;
    }
    if (cur == 0) {
        if (*(void**)(g + 0x10) != 0) {
            fn_1_16E650(*(void**)(g + 0x10));
        }
        return 0;
    }
    if (*(int*)(p + 4) == 2 && now - *(u32*)(p + 0x20) > 1000) {
        fn_1_16B2A4(p);
        *(u32*)(p + 0x20) = now;
    }
    fn_1_171868(cur, *(u8*)(p + 0x28));
    if (*(int*)(p + 4) >= 2 && now - *(u32*)((char*)cur + 0x14) > 60000) {
        fn_1_16BA30(p, 1);
        return 0;
    }
    if (*(int*)(p + 4) != 4) {
        fn_1_171908(cur);
        return 1;
    }
    if (now - *(u32*)((char*)cur + 0x14) < 1000) {
        fn_1_16C6B0(p);
    }
    if (*(u8*)((char*)cur + 0x10) != 0 ||
        now - *(u32*)(p + 0x20) < 1000u / *(u32*)(p + 0x1C)) {
        fn_1_171908(cur);
        return 1;
    }
    *(u32*)(p + 0x20) = now;
    fn_1_16B4CC(*(void**)(g + 0x18));
    u16 n = *(u16*)((char*)cur + 0x82);
    char** arr = (char**)((char*)cur + 0x40);
    char* v = arr[n % 16];
    *(int*)(v + 0x10) = 0;
    *(int*)(v + 0x0C) = 0;
    fn_1_16C764(p, cur);
    if (fn_1_171680(cur) == 0) {
        fn_1_16BA30(p, 2);
        return 0;
    }
    fn_1_171094(cur, *(void**)(g + 0x18));
    fn_1_170B24(cur, *(void**)(g + 0x18), *(u8*)(p + 0x28), 1);
    return 1;
}
