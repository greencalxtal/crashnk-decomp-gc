// CRI ADX stream slots (.text 0x801A15A4..0x801A163C): start and cancel.
// Slot layout (0x5C bytes, 40 slots at lbl_80263E00) is shared with cri_801a1644.cpp
// and cri_801a2060.cpp; keep the three copies in step.

struct AdxStm {
    signed char used;     // 0x00: 1 = slot in use
    signed char stat;     // 0x01: 1 idle, 2 reading, 3 done, 4 error
    signed char busy;     // 0x02
    signed char count;    // 0x03: retries, capped by lbl_80263DF8
    void* src;            // 0x04: reader object (vtable)
    void* file;           // 0x08: cvFs handle
    int nsct;             // 0x0C
    int size;             // 0x10: bytes
    int ctx;              // 0x14
    int thr;              // 0x18
    int rd;               // 0x1C
    int acc20;            // 0x20
    int acc24;            // 0x24
    int bsize;            // 0x28
    int lim;              // 0x2C
    int pos;              // 0x30
    void (*cb)(void*);    // 0x34
    void* cbarg;          // 0x38
    int total;            // 0x3C
    signed char cancel;   // 0x40
    signed char act41;    // 0x41
    signed char stop42;   // 0x42
    signed char flag43;   // 0x43
    signed char flag44;   // 0x44
    signed char flag45;   // 0x45
    char pad46[6];        // 0x46..0x4B
    void* name1;          // 0x4C
    void* name2;          // 0x50
    int cur;              // 0x54
    int lim58;            // 0x58
};

// vtable slot at byte offset off of object o
#define VT(o, off) (*(void***)(o))[(off) / 4]

extern "C" {
void fn_8019D7E8(void);  // lock
void fn_8019D7C8(void);  // unlock

// src is the reader object; slot 0x24 returns a byte/sector count
void fn_801A15A4(AdxStm* s, void* src) {
    s->src = src;
    fn_8019D7E8();
    int a = ((int (*)(void*, int))VT(src, 0x24))(src, 1);
    int b = ((int (*)(void*, int))VT(src, 0x24))(src, 0);
    s->total = a + b;
    fn_8019D7C8();
    s->ctx = s->total;
    s->thr = s->total;
}

void fn_801A1634(AdxStm* s, int cancel) {
    s->cancel = (signed char)cancel;
}
}
