// REL unit .text 0xA85C..0xA8F8 (from tu_00a85c). Equivalent, not byte-matched.
//
// Gets a manager from fn_1_9AB4 (a getter: returns the word at +0x148 of its
// first argument; the second register is never read), asks the manager's vtable
// slot at +0x1C for a 0x10-byte object (argument 0x10), and when that is non-null
// fills it in: +0 the manager, +4 a data label (stored three times, the last
// store wins and leaves lbl_1_data_1D38), +8 the short arg0, +0xC the word arg1.
// Then calls fn_1_1698D0 with the value of lbl_1_bss_48F78 read BEFORE the
// manager lookup and the object (null included).
//
// Matches retail in length, call sequence and every store offset. 12 words
// differ, all register choice in the store block: retail stores through r3 and
// keeps r4 as a copy for the call; mwcc here keeps the object in r4.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

// Five dummy virtuals put alloc at vtable slot 7 (offset 0x1C). Only the call
// is emitted; alloc has no body here, so no vtable is needed.
struct A85CMgr {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual void* alloc(s32 size);
};

struct A85CObject {
    void* unk0;
    void* unk4;
    s16 unk8;
    s16 unkA;
    s32 unkC;
};

extern "C" {
extern char lbl_1_data_1D38;
extern char lbl_1_data_1D54;
extern char lbl_1_data_1D70;
extern void* lbl_1_bss_48F78;
void* fn_1_9AB4(void* self);
void fn_1_1698D0(void* list, void* object);

void fn_1_A85C(s16 arg0, s32 arg1, void* arg2) {
    void* list = lbl_1_bss_48F78;
    A85CMgr* mgr = (A85CMgr*)fn_1_9AB4(arg2);
    void* ret = mgr->alloc(0x10);
    if (ret != 0) {
        A85CObject* p = (A85CObject*)ret;
        p->unk0 = mgr;
        p->unk4 = &lbl_1_data_1D70;
        p->unk8 = arg0;
        p->unk4 = &lbl_1_data_1D54;
        p->unk4 = &lbl_1_data_1D38;
        p->unkC = arg1;
    }
    fn_1_1698D0(list, ret);
}
}
