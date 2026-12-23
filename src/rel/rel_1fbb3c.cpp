// REL unit .text 0x1FBB3C..0x1FBF08: vvHHSprites field-default reader and
// scalar deleting destructor (object of 0x88 bytes).

typedef unsigned char u8;
typedef unsigned long u32;

struct HHRef {
    u32 f0;
    u32 refs;               // low 23 bits
};

extern "C" {
void fn_800590E4(void* p);
void fn_8006BD54(void* chunk, void* block);
extern char lbl_1_data_1E2F8[];
extern char lbl_1_data_2CE84[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
}

#pragma always_inline on
#pragma inline_depth(8)

struct HHMember {
    HHRef* p;
    ~HHMember() {
        HHRef* r = p;
        if (r != 0) {
            r->refs--;
            if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
        }
    }
};

struct HHString {
    char* p;
    ~HHString() {
        if (p != 0) {
            u32* h = (u32*)(p - 8);
            u32 n = h[1] - 1;
            h[1] = n;
            if (n == 0) fn_8006BD54((void*)h[0], h);
        }
    }
};

struct HHBase {
    void* vt;               // 0x00
    u32 f4;
    HHString str;           // 0x08
    ~HHBase() { vt = lbl_1_data_1E2F8; }
};

struct HHBase1 : HHBase {
    HHMember fC;            // 0x0C
    HHMember f10;           // 0x10
    ~HHBase1() { vt = lbl_80219D14; }
};

struct HHBase2 : HHBase1 {
    u8 pad14[8];
    HHMember f1C;           // 0x1C
    ~HHBase2() { vt = lbl_80218990; }
};

struct HHObj : HHBase2 {
    u8 pad20[0x40];
    HHMember r60, r64, r68, r6C, r70, r74, r78, r7C, r80;
    u8 pad84[4];
    ~HHObj() { vt = lbl_1_data_2CE84; }
};

struct HHGlobal {
    u8 pad0[0x390];
    u32 offset;             // 0x390
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
extern HHGlobal* lbl_802329D0;
HHObj* fn_1_1FBC04(HHObj* self, short flag);
}

extern "C" u32 fn_1_1FBB3C() {
    HHObj* o = (HHObj*)__nw__8igObjectFUlP12igMemoryPool(0x88, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->str.p = 0;
        o->vt = lbl_80219D14;
        o->fC.p = 0;
        o->f10.p = 0;
        o->vt = lbl_80218990;
        o->f1C.p = 0;
        o->vt = lbl_1_data_2CE84;
        o->r60.p = 0;
        o->r64.p = 0;
        o->r68.p = 0;
        o->r6C.p = 0;
        o->r70.p = 0;
        o->r74.p = 0;
        o->r78.p = 0;
        o->r7C.p = 0;
        o->r80.p = 0;
    }
    u32 result = *(u32*)((char*)o + lbl_802329D0->offset);
    fn_1_1FBC04(o, 1);
    return result;
}

extern "C" HHObj* fn_1_1FBC04(HHObj* self, short flag) {
    if (self != 0) {
        (*self).~HHObj();
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
