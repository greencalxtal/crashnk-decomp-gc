// REL unit .text 0xDAB4..0xE0D0 (auto unit tu_00dab4): track/ghost loader glue.
//
//   fn_1_DAB4: query the loader object, build the per-track object at 0x570,
//              copy its record blocks (0x57C) through fn_1_F698/F6BC/F31C and
//              free or hand back the block (0x578 selects the release path).
//   fn_1_DC7C: tear down the singleton at lbl_34B8 and reset the shell state.
//   fn_1_DD40: initialise a track record: 0x11968-byte big buffers via vt 0x1C,
//              E768 for each, plus EF90/ECF0 for the two small streams.
//   fn_1_DE98: destroy a track record (optionally free the block when n > 0).
//   fn_1_DF84 / DFC8 / E044: small state helpers for the track record.
//
// Only offsets and call targets are verified against retail; field names are
// placeholders. Virtual slots are read as byte offsets into the vtable (GC
// 32-bit layout, the offsets are the retail ones).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

#define RDP(p, off) (*(void**)((u8*)(p) + (off)))
#define RD32(p, off) (*(u32*)((u8*)(p) + (off)))
#define RD8(p, off) (*(u8*)((u8*)(p) + (off)))
#define VFN(o, off) (*(void**)(*(u8**)(o) + (off)))

extern "C" {
extern void* lbl_1_bss_730;      // loader globals: +0x54 heap, +0x64/+0x68 objects
extern u32 lbl_1_data_1E78;      // constant handed to the loader vtable
extern u8 lbl_1_bss_2F48[];      // unit state: +0x570 track, +0x574, +0x578, +0x57C
extern void* lbl_1_bss_34B8;     // current track record
extern void* lbl_1_bss_34BC;     // block handed to fn_8004B32C
extern void* lbl_1_bss_28B0;     // game state: +0x184 mode

void* fn_1_136A10(void*, int);
void* fn_1_13717C(void* obj);
void fn_1_4ABF0(void* p);
void fn_1_E384(char* self);
void fn_1_EEF4(void* object, void* owner);
void fn_1_F31C(void* object, void* owner);
void fn_1_F540(void*);
void fn_80006E00(void* p);
void fn_8004B32C(void* block);
void* memcpy(void*, const void*, unsigned long);
// Not declared by the card; signatures inferred from the call sites.
u8 fn_1_F698(void* table, s32 index, u32* size, void** dst);
void fn_1_F6BC(void* table);
void fn_1_ED40(void* a, void* b);
void fn_1_ED04(void* h, s32 flag);
void* fn_1_EFAC(void* h, s32 flag);
void* fn_1_EF90(void* h, void* owner);
void* fn_1_ECF0(void* h, void* owner);
void fn_1_EF3C(void* self, u8 value);
void* fn_1_E7E8(void* self, s32 flag);
void* fn_1_E768(void* self, void* owner);
void fn_1_E1F8(void* self);
void fn_1_E174(void* self, void* node);
void fn_1_E3C4(void* self);
void fn_1_ED4C(void* stream, void* node);
void* fn_1_DD40(void* self, void* owner);
void fn_1_DE98(void* b, s32 n);
}

// DAB4: returns the track record stored at +0x570 (after the update).
extern "C" void* fn_1_DAB4(s32 mode) {
    void* g = lbl_1_bss_730;
    u32 e78 = lbl_1_data_1E78;
    void* x = RDP(g, 0x68);
    RDP(lbl_1_bss_2F48, 0x574) = ((void* (*)(void*, u32))VFN(x, 0xb4))(x, e78);

    void* h = fn_1_136A10(RDP(g, 0x54), 0);
    void* obj = fn_1_13717C(h);
    ((void (*)(void*, void*, u32, u32))VFN(obj, 0x14))(obj, RDP(lbl_1_bss_2F48, 0x574), e78, 0);

    if (RDP(lbl_1_bss_2F48, 0x570) == 0) {
        void* p = ((void* (*)(void*, u32))VFN(obj, 0x1c))(obj, 0x24);
        if (p) {
            p = fn_1_DD40(p, obj);
        }
        RDP(lbl_1_bss_2F48, 0x570) = p;
    }
    void* track = RDP(lbl_1_bss_2F48, 0x570);
    if (track) {
        RD8(track, 0x1f) = (u8)mode;
    }

    if (RDP(lbl_1_bss_2F48, 0x57C) != 0) {
        s32 index = 0;
        u32 off = 0;
        u32 size = 0;
        void* dst = 0;
        // Copy every record block of the table into the 0x57C buffer.
        while (fn_1_F698(RDP(track, 8), index, &size, &dst) & 0xff) {
            memcpy(dst, (u8*)RDP(lbl_1_bss_2F48, 0x57C) + off, size);
            index++;
            off += size;
        }
        fn_1_F6BC(RDP(track, 8));
        fn_1_F31C(RDP(track, 8), RDP(track, 0x10));
        if (RD32(lbl_1_bss_2F48, 0x578) == 1) {
            fn_1_4ABF0(RDP(lbl_1_bss_2F48, 0x57C));
        } else {
            void* y = RDP(g, 0x64);
            ((void (*)(void*, void*))VFN(y, 0xe4))(y, RDP(lbl_1_bss_2F48, 0x57C));
        }
        RDP(lbl_1_bss_2F48, 0x57C) = 0;
    } else {
        fn_1_E3C4(RDP(lbl_1_bss_2F48, 0x570));
    }
    return RDP(lbl_1_bss_2F48, 0x570);
}

// DC7C: destroy the record at lbl_34B8 (when set), then run the common teardown.
// Retail loads *lbl_34B8 before the null test; the record is never null here.
extern "C" void fn_1_DC7C(void) {
    void* p = lbl_1_bss_34B8;
    void* o = *(void**)p;
    if (p) {
        fn_1_DE98(p, -1);
        ((void (*)(void*, void*))VFN(o, 0x2c))(o, p);
        lbl_1_bss_34B8 = 0;
    }
    ((void (*)(void*, s32))VFN(o, 0x7c))(o, 1);
    ((void (*)(void*, s32))VFN(o, 0x18))(o, 0);
    ((void (*)(void*))VFN(o, 0xc))(o);
    fn_8004B32C(lbl_1_bss_34BC);
}

// DD40: fill in a fresh track record (self) for the owner object.
extern "C" void* fn_1_DD40(void* self, void* owner) {
    RDP(self, 0) = owner;
    RD32(self, 0x14) = 1;
    RD32(self, 0x18) = 0;
    RD8(self, 0x1c) = 0;
    RD8(self, 0x1d) = 0;
    RD8(self, 0x1e) = 1;
    RD32(self, 0x20) = 0;

    void* r = ((void* (*)(void*, u32))VFN(owner, 0x1c))(owner, 0x11968);
    if (r) {
        r = fn_1_E768(r, owner);
    }
    RDP(self, 0x10) = r;

    r = ((void* (*)(void*, u32))VFN(owner, 0x1c))(owner, 0x11968);
    if (r) {
        r = fn_1_E768(r, owner);
    }
    RDP(self, 0xc) = r;

    r = ((void* (*)(void*, u32))VFN(owner, 0x1c))(owner, 0x14);
    if (r) {
        r = fn_1_EF90(r, owner);
    }
    RDP(self, 0x8) = r;

    r = ((void* (*)(void*, u32))VFN(owner, 0x1c))(owner, 0xc);
    if (r) {
        r = fn_1_ECF0(r, owner);
    }
    RDP(self, 0x4) = r;

    void* g = lbl_1_bss_28B0;
    RD8(self, 0x1f) = (RD32(g, 0x184) == 7);
    fn_1_E384((char*)self);
    return self;
}

// DE98: tear down the track record b; frees it when n > 0 (n is a signed short).
extern "C" void fn_1_DE98(void* b, s32 n) {
    if (!b) {
        return;
    }
    void* h = RDP(b, 4);
    fn_1_ED04(h, -1);
    void* o = *(void**)h;
    ((void (*)(void*, void*))VFN(o, 0x2c))(o, h);

    h = RDP(b, 8);
    fn_1_EFAC(h, -1);
    o = *(void**)h;
    ((void (*)(void*, void*))VFN(o, 0x2c))(o, h);

    h = RDP(b, 0xc);
    fn_1_E7E8(h, -1);
    o = *(void**)h;
    ((void (*)(void*, void*))VFN(o, 0x2c))(o, h);

    h = RDP(b, 0x10);
    fn_1_E7E8(h, -1);
    o = *(void**)h;
    ((void (*)(void*, void*))VFN(o, 0x2c))(o, h);

    if ((s16)n > 0) {
        fn_80006E00(b);
    }
}

// DF84: drop the cached node at +0x18 when the caller passes that same node.
extern "C" void fn_1_DF84(void* self, void* arg) {
    if ((u32)arg == RD32(self, 0x18)) {
        fn_1_F540(RDP(self, 8));
        RD32(self, 0x18) = 0;
    }
}

// DFC8: select the node `key` as the current one; re-arm its +0x1c flag.
extern "C" void fn_1_DFC8(void* self, u32 key, void* arg) {
    void* h = RDP(self, 8);
    if (key == RD32(h, 8)) {
        return;
    }
    if (RD32(self, 0x18) == 0) {
        RD32(self, 0x18) = key;
        void* node = (void*)key;
        void* x = RDP(node, 0x1c);
        fn_1_EF3C(RDP(self, 4), RD8(x, 0xc));
    }
    RD8(self, 0x1c) = 1;
    fn_1_ED40(RDP(self, 4), arg);
}

// E044: when the node carries flag 0x20 it is a live stream, otherwise an idle one.
extern "C" void fn_1_E044(void* self, void* node, void* arg) {
    void* h = RDP(self, 8);
    if ((u32)node == RD32(h, 8)) {
        return;
    }
    if (RD8(node, 0x20) == 0) {
        if (RD32(self, 0x14) == 3) {
            fn_1_E1F8(self);
            RD32(self, 0x14) = 4;
        }
        RD8(self, 0x1c) = 0;
    } else {
        fn_1_E174(self, node);
        fn_1_ED4C(RDP(self, 4), arg);
        RD8(self, 0x1c) = 0;
    }
}
