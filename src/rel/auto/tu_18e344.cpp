// REL unit .text 0x18E344..0x18E5F8 (Level data and scene object classes):
// fn_1_18E344 (self = list). Three blocks, each: take a node from the engine
// (fn_8004E1C0 then fn_800ADCB4 / fn_800AEF70 / fn_80045AE0), give it a name
// string from the cached string pool, set its kind at +0x8 and register it in
// the list. The `addic.` tests in retail compare a link-time address with 0,
// so their not-taken branches (return 0) are dead and omitted.
// EQUIVALENT, not matching: same calls, string offsets and kinds; the register
// allocation and the inlined string-pool setup differ.
//
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern u8 lbl_1_data_20160[];
extern void* lbl_802333A8;
extern void* lbl_802329D0;
extern void* fn_8004E1C0(void);
extern void* fn_800ADCB4(void* a);
extern void* fn_800AEF70(void* a);
extern void* fn_80045AE0(void* a);
extern u32 fn_80046988(s32 size);
extern void* fn_8004679C(void* memory);
extern void* fn_800468DC(void* pool, const char* text);
extern void fn_80054CEC(void* obj, void** name);
extern void fn_80054E54(void* obj);
extern void fn_8005B9F8(void* list, void* value);
extern void fn_800590E4(void* p);
extern void fn_8006BD54(void* block, void* chunk);
}

static void str_release(u8* s) {
    if (s) {
        u32 rc = *(u32*)(s - 4) - 1;
        *(u32*)(s - 4) = rc;
        if (rc == 0) fn_8006BD54(*(void**)(s - 8), s - 8);
    }
}

static void ref_dec(void* p) {
    if (p) {
        u32* rc = (u32*)((u8*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

// One block of fn_1_18E344: name `node` from the string pool, set its kind and
// register it in `list`.
static void name_node(void* list, void* node, const char* text, s32 kind) {
    if (!lbl_802333A8) {
        void* m = (void*)fn_80046988(0x10);
        if (m) m = fn_8004679C(m);
        lbl_802333A8 = m;
    }
    void* s = fn_800468DC(lbl_802333A8, text);
    fn_80054CEC(node, &s);
    str_release((u8*)s);
    *(s32*)((u8*)node + 8) = kind;
    fn_80054E54(node);
    fn_8005B9F8(list, node);
    ref_dec(node);
}

extern "C" void fn_1_18E344(void* self) {
    u8* base = lbl_1_data_20160;

    void* n1 = fn_800ADCB4(fn_8004E1C0());
    name_node(self, n1, (const char*)(base + 0x21C), 0);

    void* n2 = fn_800AEF70(fn_8004E1C0());
    name_node(self, n2, (const char*)(base + 0x230), 0xC);

    void* n3 = fn_80045AE0(fn_8004E1C0());
    name_node(self, n3, (const char*)(base + 0x8A4), 0x1C);
}
