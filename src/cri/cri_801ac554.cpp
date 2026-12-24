// CRI ADX stream handles: the error hook and its message buffer at lbl_802763E8,
// the 40-entry stream table after it, and the stream accessors
// (.text 0x801AC554..0x801ACD04).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
#pragma auto_inline off  // retail calls these, it does not inline them

// One stream slot (0x38 bytes). The name is "<hex address>.<hex size>".
struct Strm {
    unsigned char active;   // +0x00
    unsigned char state;    // +0x01: 1 idle, 2 reading
    char pad2[2];
    int unit;               // +0x04 bytes per block
    int size;               // +0x08 bytes
    int blocks;             // +0x0C
    int pos;                // +0x10 block position
    int x14;                // +0x14 bytes read
    int chunk;              // +0x18 blocks read
    char name[0x14];        // +0x1C
    int base;               // +0x30 byte offset of the read
    int bufsz;              // +0x34 bytes requested
};

struct AdxCb {
    void (*func)(void* obj, const char* msg, int arg);   // +0x00
    void* obj;                                           // +0x04
    char msg[0x12C];                                     // +0x08
    Strm tbl[40];                                        // +0x134
};

extern "C" {
void* memset(void* p, int v, unsigned long n);
void* memcpy(void* d, const void* s, unsigned long n);
char* strcpy(char* d, const char* s);
unsigned long strlen(const char* s);
int sprintf(char* s, const char* fmt, ...);
unsigned long strtoul(const char* s, char** end, int base);
void fn_801AC2C0(void);
void fn_801AC230(void);

extern AdxCb lbl_802763E8;
extern const char lbl_801EB030[];
extern const char lbl_801EB214[];
extern const char lbl_801EB230[];
extern const char lbl_801EB0F0[];
extern const char lbl_801EB130[];
}

static inline void adxErr(const char* m, int arg) {
    if (lbl_802763E8.func)
        lbl_802763E8.func(lbl_802763E8.obj, m, arg);
}

// sprintf of a format and the name into the hook's buffer, then the hook.
static inline void adxFmt(const char* fmt, const char* name) {
    sprintf(lbl_802763E8.msg, fmt, name);
    if (lbl_802763E8.func)
        lbl_802763E8.func(lbl_802763E8.obj, lbl_802763E8.msg, 0);
}

extern "C" {

// Reads the next block run of the stream into dst. Returns the blocks read.
int fn_801AC554(Strm* h, int size, char* dst) {
    if (h == 0) {
        adxErr(lbl_801EB030 + 0x184, 0);
        return 0;
    }
    if (size < 0) {
        adxErr(lbl_801EB030 + 0x1A0, (int)h);
        return 0;
    }
    if (dst == 0) {
        adxErr(lbl_801EB030 + 0x1C0, (int)h);
        return 0;
    }
    if (size == 0) {
        h->state = 1;
        return 0;
    }
    fn_801AC2C0();
    h->x14 = 0;
    int avail = h->blocks - h->pos;
    if (size < avail)
        avail = size;
    h->chunk = avail;
    int bytes = h->chunk * h->unit;
    if (bytes == 0) {
        h->state = 1;
        fn_801AC230();
        return 0;
    }
    h->base = h->pos * h->unit;
    h->bufsz = bytes;
    h->state = 2;
    if (strlen(h->name) != 0x11)
        adxFmt(lbl_801EB030 + 0xC0, h->name);
    if (h->name[8] != '.')
        adxFmt(lbl_801EB030 + 0x100, h->name);
    char* end;
    unsigned long addr = strtoul(h->name, &end, 16);
    if (*end)
        end++;
    unsigned long len = strtoul(end, &end, 16);
    int avail2 = (int)len - h->base;
    int copy = h->bufsz;
    if (copy > avail2)
        copy = avail2;
    memcpy(dst, (const char*)(addr + h->base), copy);
    memset(dst + copy, 0, h->bufsz - copy);
    h->x14 = h->chunk * h->unit;
    h->pos = h->pos + h->chunk;
    h->state = 1;
    fn_801AC230();
    return h->chunk;
}

// Stream position in blocks, or 0 for a null handle.
int fn_801AC7DC(Strm* h) {
    if (h == 0) {
        adxErr(lbl_801EB214, 0);
        return 0;
    }
    return h->pos;
}

// Seek: mode 0 absolute, 1 relative, 2 from the end. Clamped to [0, blocks].
int fn_801AC83C(Strm* h, int a, int mode) {
    if (h == 0) {
        adxErr(lbl_801EB230, 0);
        return 0;
    }
    fn_801AC2C0();
    if (mode == 0) {
        h->pos = a;
    } else if (mode == 2) {
        h->pos = h->blocks + a;
    } else if (mode == 1) {
        h->pos = h->pos + a;
    }
    h->pos = h->pos < h->blocks ? h->pos : h->blocks;
    if (h->pos <= 0)
        h->pos = 0;
    fn_801AC230();
    return h->pos;
}

// Releases a handle. Retail's null branch is unreachable (cr0 reused).
void fn_801AC930(Strm* h) {
    if (h == 0)
        return;
    fn_801AC2C0();
    h->state = 0;
    fn_801AC230();
    if (h->active == 1)
        memset(h, 0, 0x38);
}

// Claims a free table slot for the name and returns it, or 0.
Strm* fn_801AC9C8(const char* name, int unused, int flag) {
    if (name == 0) {
        adxErr(lbl_801EB030 + 0x21C, 0);
        return 0;
    }
    if (flag != 0) {
        adxErr(lbl_801EB030 + 0x240, 0);
        return 0;
    }
    Strm* h = 0;
    for (int i = 0; i < 40; i++) {
        if (lbl_802763E8.tbl[i].active == 0) {
            h = &lbl_802763E8.tbl[i];
            break;
        }
    }
    if (h == 0) {
        adxErr(lbl_801EB030 + 0x264, 0);
        return 0;
    }
    strcpy(h->name, name);
    h->unit = 0x800;
    if (strlen(h->name) != 0x11)
        adxFmt(lbl_801EB030 + 0xC0, h->name);
    if (h->name[8] != '.')
        adxFmt(lbl_801EB030 + 0x100, h->name);
    char* end;
    strtoul(h->name, &end, 16);
    if (*end)
        end++;
    unsigned long len = strtoul(end, &end, 16);
    h->size = (int)len;
    h->blocks = (h->size + h->unit - 1) / h->unit;
    h->pos = 0;
    h->x14 = 0;
    h->chunk = 0;
    h->state = 0;
    h->active = 1;
    return h;
}

// Size in bytes of the name's "<hex>.<hex>" run (the part after the dot).
unsigned long mfci_get_adr_size(const char* name) {
    if (strlen(name) != 0x11)
        adxFmt(lbl_801EB0F0, name);
    if (name[8] != '.')
        adxFmt(lbl_801EB130, name);
    char* end = (char*)name;
    strtoul(name, &end, 16);
    if (*end)
        end++;
    return strtoul(end, &end, 16);
}

}
