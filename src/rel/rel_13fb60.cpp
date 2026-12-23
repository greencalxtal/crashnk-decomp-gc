// REL unit .text 0x13FB60..0x140C00 (inside auto/tu_13f804): VV archive file
// system: table allocation, init/shutdown, archive open/close, per-file
// open/close and cached block load.

typedef signed char s8;
typedef unsigned char u8;
typedef unsigned long uLong;
typedef unsigned int uInt;

struct VVSize {  // 0x0C, table at +0x34
    uInt size;
    uInt off;
    uInt next;
};
struct VVName {  // 0x0C, table at +0x2C
    uInt hash;
    uInt size;
    uInt first;  // first block, -1 = unused
};
struct VVStr {  // 0x48, table at +0x30
    char s[0x48];
};
struct VVBlock {  // 0x10
    u8 *data;
    uInt id;
    uInt lru;
    int len;
};
struct VVFile {  // 0x18, array at +0x128
    s8 used;
    uInt first;
    uInt cur;
    uInt boff;
    uInt pos;
    uInt size;
};
struct VVMem {  // allocator callbacks
    void *(*alloc)(uInt);
    void (*free)(void *);
};
struct VVDisk {  // archive device
    int (*open)(const char *, int);
    void (*close)(int *);
    int (*read)(int, void *, uInt);
    void *fn3;
    int (*seek)(int, uInt, int);
};
struct VVHandler {  // 0x10, decompressor
    u8 type;
    u8 pad[11];
    int (*fn)(u8 *, uInt, u8 *, uInt *);
};
struct VVHandlers {
    uInt n;
    VVHandler h[2];
};
struct VVCache {  // optional block cache device
    s8 (*check)(uInt);
    void (*shutdown)(void);
    int (*read)(u8 *, uInt);
    int (*write)(u8 *, uInt);
    int (*busy)(void);
};
struct VVAux {  // 0x10
    void *raw;
    u8 *buf;
    uInt idx;
    uInt size;
};
struct VVStats {  // 0x1C
    uInt total;
    uInt diskBytes;
    uInt cacheRead;
    uInt cacheWritten;
    uInt seeks;
    uInt farSeeks;
    uInt opens;
};
struct VV {
    void (*cb)(void *, int);  // 0x00
    int cbOn;                 // 0x04
    s8 inited;                // 0x08
    s8 flag9;                 // 0x09
    u8 pad0A[2];
    uInt fileSize;            // 0x0C
    uInt nSizes;              // 0x10
    uInt nNames;              // 0x14
    VVBlock *blocks;          // 0x18
    uInt nBlocks;             // 0x1C
    uInt counter;             // 0x20
    u8 *hdr;                  // 0x24
    uInt lastPos;             // 0x28
    VVName *names;            // 0x2C
    VVStr *strs;              // 0x30
    VVSize *sizes;            // 0x34
    uInt *cksum;              // 0x38
    uInt *bitmap;             // 0x3C
    s8 flag40;                // 0x40
    u8 pad41[3];
    char name[0x40];          // 0x44
    VVAux aux;                // 0x84
    VVMem mem;                // 0x94
    VVDisk disk;              // 0x9C
    char path[0x40];          // 0xB0
    VVHandlers handlers;      // 0xF0
    VVCache cache;            // 0x114
    VVFile files[16];         // 0x128
    VVStats stats;            // 0x2A8
};
extern "C" {
extern VV lbl_1_bss_48C10;
extern s8 lbl_1_bss_48C18;         // == vv.inited
extern VVFile lbl_1_bss_48D38[];  // == vv.files
extern int lbl_1_data_1B398[];
extern const char lbl_1_data_1B3AC[];
extern const u8 __lower_map[256];
void fn_1_13A2DC(u8 *buf, int n, const char *fmt, ...);
void fn_1_13F830(void);
int fn_1_1412D4(uInt n);
int fn_1_141454(uInt n);
uLong fn_1_1416E4(uLong crc, const u8 *buf, uInt len);
void *memcpy(void *, const void *, unsigned long);
char *strcat(char *, const char *);
char *strcpy(char *, const char *);
unsigned long strlen(const char *);
}

#define vv lbl_1_bss_48C10
#define NOFILE(h) ((uInt)((h) + 0x10000) == 0xFFFF)
#define VVFREE(p) { VVMem *m_ = &vv.mem; m_->free(p); }
#define VVFREENULL(p) if (p) { VVFREE(p); p = 0; }

extern "C" int fn_1_140508(void);
extern "C" int fn_1_140860(int h);

extern "C" int fn_1_13FB60(uInt nSizes, uInt nNames, s8 withStrs, s8 withCksum) {
    VVFREENULL(vv.sizes);
    VVFREENULL(vv.cksum);
    VVFREENULL(vv.bitmap);
    VVFREENULL(vv.names);
    VVFREENULL(vv.strs);
    vv.sizes = (VVSize *)vv.mem.alloc(nSizes * sizeof(VVSize));
    if (vv.sizes == 0) return 5;
    if (withCksum) {
        vv.cksum = (uInt *)vv.mem.alloc(nSizes * 4);
        if (vv.cksum == 0) return 5;
    } else {
        vv.cksum = 0;
    }
    if (vv.flag9) {
        vv.bitmap = (uInt *)vv.mem.alloc(((nSizes >> 5) + 1) * 4);
        if (vv.bitmap == 0) return 5;
    }
    vv.names = (VVName *)vv.mem.alloc(nNames * sizeof(VVName));
    if (vv.names == 0) return 5;
    if (withStrs) {
        vv.strs = (VVStr *)vv.mem.alloc(nNames * sizeof(VVStr));
        if (vv.strs == 0) return 5;
    } else {
        vv.strs = 0;
    }
    for (uInt i = 0; i < nNames; i++) {
        vv.names[i].first = -1;
        if (vv.strs != 0) vv.strs[i].s[0] = 0;
    }
    for (uInt j = 0; j < nSizes; j++) {
        vv.sizes[j].next = -1;
        vv.sizes[j].size = -1;
    }
    return 0;
}

extern "C" int fn_1_13FDB8(VVMem *mem, VVDisk *disk, VVHandlers *handlers, VVCache *cache) {
    if (vv.inited) return 6;
    vv.mem = *mem;
    vv.disk = *disk;
    vv.handlers = *handlers;
    if (cache != 0) {
        vv.cache = *cache;
        vv.flag9 = 1;
    } else {
        vv.flag9 = 0;
    }
    vv.hdr = (u8 *)vv.mem.alloc(0x10400);
    if (vv.hdr == 0) return 5;
    for (int i = 0; i < 16; i++) vv.files[i].used = 0;
    vv.inited = 1;
    int r = fn_1_1412D4(1);
    if (r != 0) {
        vv.inited = 0;
        return r;
    }
    vv.aux.raw = 0;
    r = fn_1_141454(0x20000);
    if (r != 0) {
        vv.inited = 0;
        return r;
    }
    return 0;
}

extern "C" int fn_1_13FF3C(void) {
    if (!vv.inited) return 1;
    if (!NOFILE(lbl_1_data_1B398[0])) fn_1_140508();
    if (vv.blocks != 0) {
        for (uInt i = 0; i < vv.nBlocks; i++) {
            if (vv.blocks[i].data != 0) VVFREE(vv.blocks[i].data);
            vv.blocks[i].data = 0;
        }
        VVFREE(vv.blocks);
        vv.nBlocks = 0;
        vv.blocks = 0;
    }
    VVFREENULL(vv.aux.raw);
    VVFREE(vv.hdr);
    VVFREENULL(vv.sizes);
    VVFREENULL(vv.cksum);
    VVFREENULL(vv.bitmap);
    VVFREENULL(vv.names);
    VVFREENULL(vv.strs);
    vv.inited = 0;
    return 0;
}

extern "C" int fn_1_1400F8(const char *name, int mode, s8 withStrs, s8 withCksum) {
    int h;
    uInt magic;
    char path[0x40];
    if (!vv.inited) return 1;
    if (!NOFILE(lbl_1_data_1B398[0])) return 7;
    fn_1_13A2DC((u8 *)vv.path, 0x40, (const char *)&lbl_1_data_1B398[1], name);
    h = vv.disk.open(vv.path, mode);
    s8 failed = h == -1;
    if (failed) return 2;
    VVDisk *d = &vv.disk;
    if (!d->read(h, &magic, 4)) return 3;
    if (magic != 0x8008) return 9;
    if (!d->read(h, &vv.fileSize, 4)) return 3;
    if (!d->read(h, &vv.nSizes, 4)) return 3;
    if (!d->read(h, &vv.nNames, 4)) return 3;
    int r;
    if (mode == 0)
        r = fn_1_13FB60(vv.nSizes, vv.nNames, withStrs, withCksum);
    else
        r = fn_1_13FB60(0x7FFF, 0x4000, withStrs, withCksum);
    if (r != 0) return r;
    if (vv.nSizes != 0 && !d->read(h, vv.sizes, vv.nSizes * sizeof(VVSize))) return 3;
    if (vv.cksum != 0) {
        if (vv.nSizes != 0 && !d->read(h, vv.cksum, vv.nSizes * 4)) return 3;
    } else {
        vv.disk.seek(h, vv.nSizes * 4, 1);
    }
    if (vv.flag9) {
        for (uInt i = 0; i < vv.nSizes >> 5; i++) vv.bitmap[i] = 0;
    }
    if (vv.flag9 && !vv.cache.check(vv.fileSize)) vv.flag9 = 0;
    if (vv.nNames != 0 && !d->read(h, vv.names, vv.nNames * sizeof(VVName))) return 3;
    if (vv.strs != 0 && vv.nNames != 0 && !d->read(h, vv.strs, vv.nNames * sizeof(VVStr))) return 3;
    vv.disk.close(&h);
    fn_1_13A2DC((u8 *)path, 0x40, (const char *)&lbl_1_data_1B398[3], name);
    h = vv.disk.open(path, mode);
    lbl_1_data_1B398[0] = h;
    if (NOFILE(h)) return 2;
    vv.lastPos = 0;
    vv.stats.total = 0;
    vv.stats.diskBytes = 0;
    vv.stats.cacheRead = 0;
    vv.stats.cacheWritten = 0;
    vv.stats.seeks = 0;
    vv.stats.farSeeks = 0;
    vv.stats.opens = 0;
    return 0;
}

extern "C" int fn_1_140508(void) {
    if (!vv.inited) return 1;
    if (NOFILE(lbl_1_data_1B398[0])) return 0xA;
    for (int i = 0; i < 16; i++) fn_1_140860(i);
    vv.disk.close(&lbl_1_data_1B398[0]);
    lbl_1_data_1B398[0] = -1;
    if (vv.flag40) fn_1_13F830();
    if (vv.flag9) {
        VVCache *c = &vv.cache;
        c->shutdown();
        vv.flag9 = 0;
    }
    return 0;
}

extern "C" int fn_1_1405E4(const char *name, int *out) {
    if (!vv.inited) return 1;
    if (NOFILE(lbl_1_data_1B398[0])) return 0xA;
    for (*out = 0; *out < 16; (*out)++) {
        if (!vv.files[*out].used) break;
    }
    if (*out >= 16) return 0xC;
    char *d = vv.name;
    const char *p = name;
    int n = 0;
    u8 c;
    while ((s8)(c = *(const u8 *)p) != 0) {
        s8 v;
        if ((s8)c == -1) v = -1;
        else v = __lower_map[c];
        *d = v;
        n++;
        p++;
        d++;
    }
    vv.name[n] = 0;
    uLong crc = fn_1_1416E4(0, 0, 0);
    crc = fn_1_1416E4(crc, (const u8 *)vv.name, strlen(vv.name));
    int i = 0;
    VVName *t = vv.names;
    for (uInt k = vv.nNames; k > 0; k--, i++) {
        if (!NOFILE(t[i].first) && crc == t[i].hash) goto found;
    }
    i = -1;
found:
    if (i == -1) return 2;
    VVName *e = &t[i];
    vv.files[*out].cur = e->first;
    vv.files[*out].first = e->first;
    vv.files[*out].size = e->size;
    vv.files[*out].boff = 0;
    vv.files[*out].pos = 0;
    vv.stats.opens++;
    vv.files[*out].used = 1;
    if (vv.cb != 0 && vv.cbOn == 2) {
        char buf[0x40];
        strcpy(buf, name);
        strcat(buf, lbl_1_data_1B3AC);
        vv.cb(buf, strlen(buf));
    }
    return 0;
}

extern "C" int fn_1_140860(int h) {
    if (!lbl_1_bss_48C18) return 1;
    if (NOFILE(lbl_1_data_1B398[0])) return 0xA;
    if (!lbl_1_bss_48D38[h].used) return 0xA;
    lbl_1_bss_48D38[h].used = 0;
    return 0;
}

static inline int cacheRead(u8 *buf, uInt n) {
    if (vv.aux.idx & 0x7FF) return 0;
    if ((uInt)buf & 0x3F) return 0;
    if (vv.cache.busy()) return 0;
    int r = vv.cache.read(buf, n);
    vv.stats.cacheRead += r;
    return r;
}

static inline uInt diskRead(uInt pos, u8 *buf, uInt n) {
    if (pos & 0x7FF) return 0;
    if ((uInt)buf & 0x3F) return 0;
    if (vv.disk.seek(lbl_1_data_1B398[0], pos, 0)) return 0;
    if (vv.lastPos != pos) vv.stats.seeks++;
    if (pos > vv.lastPos + 0x800 || vv.lastPos > pos + 0x800) vv.stats.farSeeks++;
    uInt r = vv.disk.read(lbl_1_data_1B398[0], buf, n);
    vv.stats.diskBytes += r;
    vv.lastPos = pos + r;
    return r;
}

static inline uInt cacheWrite(uInt pos, u8 *buf, uInt n) {
    if (pos & 0x7FF) return 0;
    if ((uInt)buf & 0x3F) return 0;
    if (vv.cache.busy()) return 0;
    uInt r = vv.cache.write(buf, n);
    vv.stats.cacheWritten += r;
    return r;
}

// Loads block `id` into vv.hdr. -1 = read error, 2 = every chunk written to the
// block cache, 1 = served from the cache without writes, 0 = otherwise.
extern "C" int fn_1_1408C8(uInt id) {
    uInt bit = 1u << (id & 31);
    uInt total = 0;
    s8 fromCache = 0;
    s8 wrote = 0;
    s8 writeFailed = 0;
    for (;;) {
        uInt pos = total + vv.sizes[id].off;
        uInt start = vv.aux.idx;
        if (start <= pos) {
            uInt sz = vv.aux.size;
            if (start + sz > pos) {
                uInt off = pos - start;
                uInt n = sz - off;
                uInt rem = vv.sizes[id].size - total;
                if (n > rem) n = rem;
                memcpy(vv.hdr + total, vv.aux.buf + off, n);
                total += n;
            }
        }
        if (total == vv.sizes[id].size) break;
        uInt at = total + vv.sizes[id].off;
        vv.aux.idx = at;
        vv.aux.idx = at - (at & 0x7FF);
        if (vv.flag9 && (vv.bitmap[id >> 5] & bit)) {
            if (cacheRead(vv.aux.buf, vv.aux.size) != 0) {
                fromCache = 1;
                continue;
            }
        }
        uInt got = diskRead(vv.aux.idx, vv.aux.buf, vv.aux.size);
        if (got != vv.aux.size && got != vv.fileSize - vv.aux.idx) return -1;
        if (vv.flag9) {
            if (cacheWrite(vv.aux.idx, vv.aux.buf, got) == got)
                wrote = 1;
            else
                writeFailed = 1;
        }
    }
    if (wrote) return writeFailed ? 0 : 2;
    return fromCache != 0;
}
