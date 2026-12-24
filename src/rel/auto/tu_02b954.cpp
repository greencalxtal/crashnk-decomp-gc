// main_rel unit .text 0x2B954-0x2BED0
// fn_1_2BAA4: builds one 0x41-byte record from the caller's 0x40-byte block (s),
// fixes up its fields from the object at lbl_1_bss_1ED2C and the state at
// lbl_1_bss_27C0, stores it at state+0x90 and queues block state+0x48 on the queue at state+0x118.
// fn_1_2BD40: dispatch on the u16 type at obj+8 (types 6..20); each case calls the
// virtual at vtable slot 3 of the vtable at obj+4, except type 7 (fn_1_3416C) and
// type 15 (clears obj+0x10).

extern "C" void* lbl_1_bss_27C0;   // state pointer
extern "C" void* lbl_1_bss_1ED2C;  // object pointer

extern "C" int fn_1_80310(void* obj, void* a);
extern "C" void fn_1_80894(void* obj);
extern "C" void fn_1_80B18(void* manager);
extern "C" unsigned char fn_1_80D80(void* obj, int a, int b);
extern "C" void* fn_1_81200(void* obj);
extern "C" void fn_1_9550(void* queue, void* block);
extern "C" void fn_1_3416C(void* self);

#define SW(p, o) (*(unsigned int*)((unsigned char*)(p) + (o)))
#define SB(p, o) (*(unsigned char*)((unsigned char*)(p) + (o)))

// record, at block+0x48 (block = state+0x48, passed to fn_1_9550)
struct Rec {
    unsigned int kind;    // 0x00  r31
    unsigned int arg;     // 0x04  a, or fn_1_81200 result
    unsigned int f08;     // 0x08
    unsigned int sel;     // 0x0C  block+0x0C, switch selector
    unsigned int code;    // 0x10
    unsigned int f14;     // 0x14
    unsigned int f18;     // 0x18
    unsigned int f1c;     // 0x1C
    unsigned int f20;     // 0x20
    unsigned int f24;     // 0x24
    unsigned int f28;     // 0x28
    unsigned int f2c;     // 0x2C  fn_1_80310 result in case 5
    unsigned char f30;    // 0x30
    unsigned int f34;     // 0x34
    unsigned char f38;    // 0x38
    unsigned char flag;   // 0x39  always 1
    unsigned int count;   // 0x3C  block+0x3C + 1
    unsigned char f40;    // 0x40  always 0
};

extern "C" void fn_1_2BAA4(void* unused, void* a, void* s) {
    Rec r;
    r.kind = SW(s, 0x00);
    r.arg = (unsigned int)(unsigned long)a;
    r.f08 = SW(s, 0x08);
    r.sel = SW(s, 0x0C);
    r.code = SW(s, 0x10);
    r.f14 = SW(s, 0x14);
    r.f18 = SW(s, 0x18);
    r.f1c = SW(s, 0x1C);
    r.f20 = SW(s, 0x20);
    r.f24 = SW(s, 0x24);
    r.f28 = SW(s, 0x28);
    r.f2c = SW(s, 0x2C);
    r.f30 = SB(s, 0x30);
    r.f34 = SW(s, 0x34);
    r.f38 = SB(s, 0x38);
    r.count = SW(s, 0x3C) + 1;

    unsigned char ok = fn_1_80D80(lbl_1_bss_1ED2C, (int)SW(lbl_1_bss_27C0, 0x54),
                                  (int)SW(lbl_1_bss_27C0, 0x58));

    switch ((int)r.sel) {
    case 1:
    case 2:
        r.code = 7;
        r.f14 = (unsigned int)-1;
        r.kind = 3;
        fn_1_80B18(lbl_1_bss_1ED2C);
        break;
    case 3:
        r.code = 7;
        r.f14 = (unsigned int)-1;
        r.kind = 3;
        if (ok == 0) {
            fn_1_80894(lbl_1_bss_1ED2C);
            r.arg = (unsigned int)(unsigned long)fn_1_81200(lbl_1_bss_1ED2C);
        }
        break;
    case 4:
    case 6:
        r.code = 0;
        r.kind = 3;
        break;
    case 5:
        r.kind = 0;
        r.code = 0;
        r.f2c = (unsigned int)fn_1_80310(lbl_1_bss_1ED2C, a);
        break;
    default:
        break;
    }

    r.flag = 1;
    r.f40 = 0;
    // blk = state+0x48 is the block handed to fn_1_9550; the record sits 0x48 into it
    unsigned char* blk = (unsigned char*)lbl_1_bss_27C0 + 0x48;
    *(Rec*)(blk + 0x48) = r;  // shortcut: the struct copy also writes padding bytes 0x31-0x33, which nothing reads
    fn_1_9550(*(void**)(blk + 0xD0), blk);
}

typedef void (*VSlot3Fn)(void*);

extern "C" void fn_1_2BD40(void* unused, void* obj) {
    switch (*(unsigned short*)((unsigned char*)obj + 0x8)) {
    case 7:
        fn_1_3416C(obj);
        break;
    case 15:
        *((unsigned char*)obj + 0x10) = 0;
        break;
    case 6: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 16: case 17: case 18: case 19: case 20:
        ((VSlot3Fn*)(*(char**)((char*)obj + 0x4)))[3](obj);
        break;
    default:
        break;
    }
}

// fn_1_2B954 (0x2B954, 336 B): release each flagged 0x20-byte record of self (8 of
// them, flag at +0x1C, id at +0x20), drain the list at self+0x18 through the
// object held by lbl_1_bss_2C320 / lbl_1_bss_48F78, then clear state+0x124.
struct Out2B954 {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned char d;
};

extern "C" void fn_1_2DA04(void* self, int idx);
extern "C" int fn_1_274D8(void* self, int idx);
extern "C" void fn_1_27410(void* self, int idx, int a, int b);
extern "C" void fn_1_2B63C(void* out, int a, int b, int c);
extern "C" void fn_1_AE978(void* list, void* arg);
extern "C" void fn_1_1698AC(void* a, void* b);
extern "C" void fn_1_2B4AC(void* list, void* iter);
extern "C" void fn_1_2B4A0(void* out, void* in);
extern "C" void* lbl_1_bss_8904;
extern "C" void* lbl_1_bss_2C320;
extern "C" void* lbl_1_bss_48F78;

extern "C" void fn_1_2B954(void* self) {
    unsigned char* p = (unsigned char*)self;
    for (int i = 0; i < 8; i++) {
        unsigned char* rec = p + i * 0x20;
        if (rec[0x1C] != 0) {
            int id = *(int*)(rec + 0x20);
            fn_1_2DA04(self, id);
            int flag = fn_1_274D8(lbl_1_bss_8904, id);
            fn_1_27410(lbl_1_bss_8904, id, 0, flag);
        }
    }

    Out2B954 o;
    fn_1_2B63C(&o, *(int*)(p + 0x18), -1, 0xff);
    for (;;) {
        // shortcut: fn_1_2B4A0 is read only through its first word here; the 8-byte buffer is a guess at its output size
        unsigned int t8[2];
        fn_1_2B4A0(t8, (void*)(unsigned long)o.a);
        if (t8[0] == o.b) {
            break;
        }
        // each call reloads *(o.b + 8) from memory, as the retail code does
        fn_1_AE978(lbl_1_bss_2C320, *(void**)((unsigned char*)(unsigned long)o.b + 8));
        fn_1_1698AC(lbl_1_bss_48F78, *(void**)((unsigned char*)(unsigned long)o.b + 8));
        void* obj = *(void**)((unsigned char*)(unsigned long)o.b + 8);
        void (*m)(void*) = *(void (**)(void*))((unsigned char*)*(void**)((unsigned char*)obj + 4) + 0x24);
        m(obj);
        fn_1_2B4AC(*(void**)(p + 0x18), &o);
    }
    *(unsigned int*)((unsigned char*)lbl_1_bss_27C0 + 0x124) = 0;
}
