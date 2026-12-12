// REL unit .text 0x16C620..0x16C880: fn_1_16C620 flushes the 0x80-byte
// block at self->0x3C+0x20 into the +0x14 object's +8 slot (tagging
// +0x88) when the state at +4 is 2, then notifies fn_1_171950.
// fn_1_16C6B0 walks the list at self->0x2C calling slot 0x14 on each
// node's +8 object with the clock delta from the singleton. 
// fn_1_16C764 iterates the pointer array at self->0x30, calling
// slots 0x10/0x18 on each entry's +4 object and fn_1_16C880 with the
// indexed node or the singleton stream, then slot 0x24 on self->0xC.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void fn_1_16AFA4(void** out, void* list);
extern void fn_1_16AF98(void** out, void* list);
extern void fn_1_16C880(void* mgr, void* entry, void* arg);
extern void fn_1_171950(s32 arg, u8 flag);
extern void fn_1_177B28(void* obj);
extern void* memcpy(void* dst, const void* src, u32 n);
}

struct Rel16C620Big {
    u8 pad0[0x18];
    void* f18;
    u8 pad1C[0x9CC];
    s32 f9E8;
    s32 f9EC;
};

extern "C" Rel16C620Big* lbl_1_bss_49064;

struct Rel16C620Target {
    u8 pad0[8];
    void* f8;
    u8 padC[0x7C];
    u8 f88;
};

struct Rel16C620Inner {
    u8 pad0[4];
    Rel16C620Target* f4;
};

struct Rel16C620Obj {
    u8 pad0[4];
    s32 f4;
    u8 pad8[4];
    void* fC;
    u8 pad10[4];
    Rel16C620Inner* f14;
    u8 pad18[12];
    s32 f24;
    u8 f28;
    u8 pad29[3];
    void* f2C;
    void** f30;
    u32 f34;
    u8 pad38[4];
    char* f3C;
};

typedef u8 (*Rel16C620Slot10)(void* obj, void* arg);
typedef u8 (*Rel16C620Slot18)(void* obj);
typedef void (*Rel16C620Slot24)(void* obj, void* arg);
typedef void (*Rel16C620Slot14)(void* obj, s32 delta);

extern "C" void fn_1_16C620(Rel16C620Obj* self, s32 arg2) {
    fn_1_177B28(self->f3C);
    if (self->f4 == 2) {
        char* src = self->f3C + 0x20;
        Rel16C620Target* target = self->f14->f4;
        if (src != 0) {
            memcpy((char*)target + 8, src, 0x80);
            target->f88 = 1;
        } else {
            target->f88 = 0;
        }
        self->f4 = 3;
        fn_1_171950(arg2, self->f28);
    }
}

struct Rel16C620ListNode {
    Rel16C620ListNode* next;
    void* pad4;
    void* obj;
};

extern "C" void fn_1_16C6B0(Rel16C620Obj* self) {
    void* first;
    void* end;
    Rel16C620ListNode* cur;
    s32 delta = lbl_1_bss_49064->f9EC - self->f24;
    if (delta != 0) {
        self->f24 = lbl_1_bss_49064->f9EC;
        fn_1_16AFA4(&first, self->f2C);
        cur = (Rel16C620ListNode*)first;
        for (;;) {
            fn_1_16AF98(&end, self->f2C);
            if (cur == (Rel16C620ListNode*)end) {
                break;
            }
            ((Rel16C620Slot14)(*(void***)((char*)cur->obj + 4))[0x14 / 4])(cur->obj, delta);
            cur = cur->next;
        }
    }
}

struct Rel16C620Entry {
    u8 pad0[4];
    void* f4;
};

extern "C" void fn_1_16C764(Rel16C620Obj* self, void* arg1, void* unused) {
    u16 t4 = *(u16*)((char*)arg1 + 0x82);
    u32 hi = t4 >> 31;
    u32 t0 = (t4 << 28) - hi;
    u32 idx = ((t0 << 4) | (t0 >> 28)) + hi;
    void* entryNode = *(void**)((char*)arg1 + idx * 4 + 0x40);
    void* stream = lbl_1_bss_49064->f18;
    u32 i;
    for (i = 0; i < self->f34; i++) {
        Rel16C620Entry* entry = (Rel16C620Entry*)self->f30[i];
        if (((Rel16C620Slot10)((void**)entry->f4)[0x10 / 4])(entry, arg1) != 0) {
            if (((Rel16C620Slot18)((void**)entry->f4)[0x18 / 4])(entry) != 0) {
                fn_1_16C880(self, entry, entryNode);
            } else {
                fn_1_16C880(self, entry, stream);
            }
        }
        ((Rel16C620Slot24)(*(void***)self->fC)[0x24 / 4])(self->fC, entry);
    }
    self->f34 = 0;
}
