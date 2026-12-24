// REL unit .text 0x104958..0x105714 (game audio): the driver's per-frame
// begin/end hooks, the name comparators, and the three table loaders that
// build the sound-entry, voice and event lists. Equivalent C, not matching.
// Names are local placeholders; offsets, callees and string constants were
// read from the retail disassembly and the .data/.rodata bytes.
//
// Driver fields (byte offsets): 0x294 host, 0x2A8 ring, 0x2AC/0x2B0 list and its
// copy, 0x2B4 count, 0x2C8/0x2CC second list and count, 0x2D8 enable,
// 0x2DC..0x2E8 four registry handles, 0x2F0 counter, 0x2FB flag.
// Host: +0x8 flags (bit 2 set = has handle), +0x14 registry, +0x1C -> +0x10 -> +0x0 handle.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef unsigned long size_t;

#define AT(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_E78;     // resource manager (lookup root)
extern void* lbl_1_bss_28B0;    // global state; +0x17C is the language id
extern void* lbl_1_bss_730;     // settings; +0x54 is the allocator object
extern void* lbl_1_bss_453FC;   // optional handle; when set, fn_1_10D200(h, 0) runs
extern s32 lbl_1_bss_48BE0;     // handle for the 13B7E8/13B864 pair

// reader (table) API
void* fn_1_6EE4(void* g, const char* name);
s32 fn_1_1796E8(void* reader);
u32 fn_1_179734(void* reader);
u8 fn_1_179E94(void* reader, s32 row, s32 col);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
s32 fn_1_179780(void* reader, s32 row, s32 col);
f32 fn_1_1798B0(void* reader, s32 row, s32 col);
u8 fn_1_179CDC(void* reader, s32 row, s32 col, s32 arg);
void* fn_1_179630(void* reader, s32 flags);

// driver and sound API
u8 fn_1_13B7E8(s32 handle);
void fn_1_13B864(s32 handle);
void fn_1_214288(void* handle);
void fn_1_21423C(void* handle);
s32 fn_1_214DD0(void* registry, const char* name);
void* fn_1_213888(void* host, char* name, s32 handle);
void* fn_1_2139AC(void* host, char* name);
void fn_1_2148B4(void* obj, s32 value);
void* fn_1_136A10(void* settings54, s32 flag);
void fn_1_1086D0(s32 count);
void fn_1_108750(void);
void fn_1_10D200(void* handle, u8 flag);
s32 fn_1_AE5EC(s32 lang);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
void* fn_1_106540(void* self, void* heap, void* table, s32 row, u8 is3d, u8 checkName);
void* fn_1_10742C(void* self, void* heap, void* table, s32 row);
void* fn_1_1079E0(void* self, void* heap, void* table, s32 row);
void* fn_1_108938(void* self, void* heap, void* table, s32 row, void* extra);
void fn_8007B464(void* base, s32 count, s32 size, ...);
int strcmp(const char* a, const char* b);
void* memcpy(void* d, const void* s, unsigned long n);
void* memset(void* d, int c, unsigned long n);
}

extern "C" {

// Virtual slot 0x1C of the allocator object: alloc(size).
static void* heapAlloc(void* obj, u32 size) {
    void** vt = *(void***)obj;
    return ((void* (*)(void*, u32))vt[0x1C / 4])(obj, size);
}

// fn_1_179630(reader, -1), then the object at reader+0 is destroyed through
// its virtual slot 0x2C with the reader as argument.
static void dropReader(void* reader) {
    fn_1_179630(reader, -1);
    void* obj = *(void**)reader;
    void** vt = *(void***)obj;
    ((void (*)(void*, void*))vt[0x2C / 4])(obj, reader);
}

static void* hostHandle(void* host) {
    void* sub = AT(host, 0x1C, void*);
    void* leaf = AT(sub, 0x10, void*);
    return AT(leaf, 0x0, void*);
}

// Pushes `value` into the ring at self+0x2A8 (4-byte slots, wraps at size).
static void ringPush(void* self, u32 value) {
    u8* ring = AT(self, 0x2A8, u8*);
    u32* data = AT(ring, 0x4, u32*);
    u32 head = AT(ring, 0x10, u32);
    data[head] = value;
    AT(ring, 0x10, u32) = (head + 1) % AT(ring, 0x8, u32);
}

void fn_1_104958(void* self) {
    if (AT(self, 0x2D8, void*) != 0) {
        if (AT(self, 0x2F0, s32) == 0) {
            void* host = AT(self, 0x294, void*);
            if (AT(host, 0x8, u32) & 2) {
                fn_1_214288(hostHandle(host));
                if (AT(self, 0x2FB, u8) != 0) {
                    fn_1_13B864(lbl_1_bss_48BE0);
                    AT(self, 0x2FB, u8) = 0;
                }
            } else {
                ringPush(self, 1);
            }
        }
        AT(self, 0x2F0, s32) += 1;
    }
}

void fn_1_104A24(void* self) {
    if (AT(self, 0x2D8, void*) != 0) {
        AT(self, 0x2F0, s32) -= 1;
        if (AT(self, 0x2F0, s32) == 0) {
            void* host = AT(self, 0x294, void*);
            if (AT(host, 0x8, u32) & 2) {
                if (AT(self, 0x2FB, u8) == 0) {
                    AT(self, 0x2FB, u8) = fn_1_13B7E8(lbl_1_bss_48BE0);
                }
                fn_1_21423C(hostHandle(host));
            } else {
                ringPush(self, 0);
            }
        }
    }
}

s32 fn_1_104AF0(void* a, void* b) {
    return strcmp((const char*)*(void**)a + 0x34, (const char*)*(void**)b + 0x34);
}

s32 fn_1_104B20(const char* name, void* entry) {
    return strcmp(name, (const char*)*(void**)entry + 0x34);
}

s32 fn_1_104B48(const char* name, void* entry) {
    return strcmp(name, (const char*)*(void**)entry + 0x4);
}

// Registers the four named mixer groups and fills the per-volume-group
// records of the "audio/volumegroups.csv" table.
void fn_1_104B70(void* self) {
    void* reader = fn_1_6EE4(lbl_1_bss_E78, "audio/volumegroups.csv");
    if (reader != 0) {
        s32 rows = fn_1_1796E8(reader);
        for (s32 row = 0; row < rows; row++) {
            if (fn_1_179E94(reader, row, 0) == 0) {
                char name[0x20];
                fn_1_179B38(reader, row, 1, name, 0x20);
                void* host = AT(self, 0x294, void*);
                s32 handle = fn_1_214DD0(AT(host, 0x14, void*), name);
                fn_1_179B38(reader, row, 0, name, 0x20);
                void* obj = fn_1_213888(AT(self, 0x294, void*), name, handle);
                AT(obj, 0x1C, f32) = fn_1_1798B0(reader, row, 2);
                AT(obj, 0x20, f32) = fn_1_1798B0(reader, row, 3);
            }
        }
        dropReader(reader);
    }
    void* host = AT(self, 0x294, void*);
    AT(self, 0x2DC, s32) = fn_1_214DD0(AT(host, 0x14, void*), "UserMaster");
    AT(self, 0x2E0, s32) = fn_1_214DD0(AT(host, 0x14, void*), "UserFX");
    AT(self, 0x2E4, s32) = fn_1_214DD0(AT(host, 0x14, void*), "UserMusic");
    AT(self, 0x2E8, s32) = fn_1_214DD0(AT(host, 0x14, void*), "UserDialog");
}

// Fills the per-voice-group records of "audio/voicegroups.csv".
void fn_1_104CE8(void* self) {
    void* reader = fn_1_6EE4(lbl_1_bss_E78, "audio/voicegroups.csv");
    if (reader != 0) {
        s32 rows = fn_1_1796E8(reader);
        for (s32 row = 0; row < rows; row++) {
            if (fn_1_179E94(reader, row, 0) == 0) {
                char name[0x20];
                fn_1_179B38(reader, row, 0, name, 0x20);
                void* obj = fn_1_2139AC(AT(self, 0x294, void*), name);
                s32 value = fn_1_179780(reader, row, 1);
                fn_1_2148B4(obj, value);
            }
        }
        dropReader(reader);
    }
}

static const u8 kSurroundFlags[4] = {0, 1, 0, 1};

// Loads the event tables (tracks, UI or trophy, per-language), counts the
// usable rows and builds the sorted list of sound entries at self+0x2AC.
void fn_1_104DD4(void* self, u8 a2, u8 a3) {
    void* g = lbl_1_bss_E78;
    void* rd[4] = {0, 0, 0, 0};
    char buf[0xA0];
    if (a2 != 0) {
        rd[0] = fn_1_6EE4(g, "audio/tracks_2devents.csv");
        rd[1] = fn_1_6EE4(g, "audio/tracks_3devents.csv");
        s32 lang = fn_1_AE5EC(AT(lbl_1_bss_28B0, 0x17C, s32));
        fn_1_13A2DC(buf, 0xA0, "audio/%s_2devents.csv", lang);
        rd[2] = fn_1_6EE4(g, buf);
        fn_1_13A2DC(buf, 0xA0, "audio/%s_3devents.csv", lang);
        rd[3] = fn_1_6EE4(g, buf);
    } else if (a3 != 0) {
        rd[0] = fn_1_6EE4(g, "audio/trophy_2devents.csv");
    } else {
        rd[0] = fn_1_6EE4(g, "audio/ui_2devents.csv");
    }

    AT(self, 0x2B4, s32) = 0;
    for (s32 k = 0; k < 4; k++) {
        void* r = rd[k];
        if (r != 0 && fn_1_179734(r) != 0) {
            s32 rows = fn_1_1796E8(r);
            for (s32 row = 0; row < rows; row++) {
                if (fn_1_179E94(r, row, 0) == 0) {
                    AT(self, 0x2B4, s32) += 1;
                }
            }
        }
    }

    s32 count = AT(self, 0x2B4, s32);
    if (count > 0) {
        void* heap = fn_1_136A10(AT(lbl_1_bss_730, 0x54, void*), 1);
        fn_1_1086D0(count);
        void** list = (void**)heapAlloc(heap, (u32)count * 8);
        AT(self, 0x2AC, void**) = list;
        memset(list, 0, (u32)count * 8);
        AT(self, 0x2B0, void**) = list + count;
        s32 n = 0;
        for (s32 k = 0; k < 4; k++) {
            void* r = rd[k];
            if (r != 0 && fn_1_179734(r) != 0) {
                s32 rows = fn_1_1796E8(r);
                for (s32 row = 0; row < rows; row++) {
                    if (fn_1_179E94(r, row, 0) == 0) {
                        void* ent = 0;
                        if (lbl_1_bss_453FC != 0) {
                            fn_1_10D200(lbl_1_bss_453FC, 0);
                        }
                        void* e = heapAlloc(heap, 0x80);
                        if (e != 0) {
                            ent = fn_1_106540(e, heap, r, row, kSurroundFlags[k], a3);
                        }
                        list[n++] = ent;
                    }
                }
            }
        }
        fn_1_108750();
        memcpy(AT(self, 0x2B0, void*), AT(self, 0x2AC, void*), (u32)count * 4);
        fn_8007B464(AT(self, 0x2AC, void*), count, 4, (void*)fn_1_104AF0);
    }

    for (s32 k = 3; k >= 0; k--) {
        if (rd[k] != 0) {
            dropReader(rd[k]);
        }
    }
}

// Reads 82 rows of "audio/%s_..." style table `name` into self+0 as
// 8-byte records (u32 value at +4, u8 at +8), or zero-fills them when the
// table is missing.
void fn_1_105170(void* self, const char* name) {
    void* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    u8* base = (u8*)self;
    if (reader == 0 || fn_1_179734(reader) == 0) {
        for (s32 i = 0; i < 0x52; i++) {
            AT(base, 8 * i + 4, s32) = 0x32;
            AT(base, 8 * i + 8, u8) = 0;
        }
        return;
    }
    for (s32 i = 0; i < 0x52; i++) {
        s32 row = i + 2;
        AT(base, 8 * i + 4, s32) = fn_1_179780(reader, row, 0);
        AT(base, 8 * i + 8, u8) = fn_1_179CDC(reader, row, 1, 0);
    }
    dropReader(reader);
}

// Counts the usable rows of table `name` and builds *outArr with one object
// per row (allocated from the settings allocator). *outCount receives the count.
void fn_1_105260(void* unused, const char* name, void* extra, void** outArr, s32* outCount) {
    void* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    if (reader == 0 || fn_1_179734(reader) == 0) {
        return;
    }
    *outCount = 0;
    s32 rows = fn_1_1796E8(reader);
    for (s32 row = 0; row < rows; row++) {
        if (fn_1_179E94(reader, row, 0) == 0) {
            *outCount = *outCount + 1;
        }
    }
    if (*outCount > 0) {
        void* heap = fn_1_136A10(AT(lbl_1_bss_730, 0x54, void*), 0);
        void** arr = (void**)heapAlloc(heap, (u32)*outCount * 4);
        *outArr = arr;
        s32 n = 0;
        for (s32 row = 0; row < rows; row++) {
            if (fn_1_179E94(reader, row, 0) == 0) {
                void* ent = 0;
                void* e = heapAlloc(heap, 0x2C);
                if (e != 0) {
                    ent = fn_1_108938(e, heap, reader, row, extra);
                }
                arr[n++] = ent;
            }
        }
    }
    dropReader(reader);
}

// Counts the usable rows of the two volume tables, builds the list at
// self+0x2C8 (first table, then second) and releases both readers.
void fn_1_1053F4(void* self) {
    void* g = lbl_1_bss_E78;
    s32 lang = fn_1_AE5EC(AT(lbl_1_bss_28B0, 0x17C, s32));
    char buf[0xA0];
    void* rd[2];
    fn_1_13A2DC(buf, 0xA0, "audio/%s_envpointsounds.csv", lang);
    rd[0] = fn_1_6EE4(g, buf);
    fn_1_13A2DC(buf, 0xA0, "audio/%s_envtubesounds.csv", lang);
    rd[1] = fn_1_6EE4(g, buf);

    AT(self, 0x2CC, s32) = 0;
    for (s32 k = 0; k < 2; k++) {
        void* r = rd[k];
        if (r != 0 && fn_1_179734(r) != 0) {
            s32 rows = fn_1_1796E8(r);
            for (s32 row = 0; row < rows; row++) {
                if (fn_1_179E94(r, row, 0) == 0) {
                    AT(self, 0x2CC, s32) += 1;
                }
            }
        }
    }

    s32 count = AT(self, 0x2CC, s32);
    if (count > 0) {
        void* heap = fn_1_136A10(AT(lbl_1_bss_730, 0x54, void*), 1);
        fn_1_1086D0(count);
        void** list = (void**)heapAlloc(heap, (u32)count * 4);
        AT(self, 0x2C8, void**) = list;
        memset(list, 0, (u32)count * 4);

        s32 n = 0;
        void* r0 = rd[0];
        if (r0 != 0 && fn_1_179734(r0) != 0) {
            s32 rows = fn_1_1796E8(r0);
            for (s32 row = 0; row < rows; row++) {
                if (fn_1_179E94(r0, row, 0) == 0) {
                    void* ent = 0;
                    void* e = heapAlloc(heap, 0x7C);
                    if (e != 0) {
                        ent = fn_1_10742C(e, heap, r0, row);
                    }
                    list[n++] = ent;
                }
            }
        }
        void* r1 = rd[1];
        if (r1 != 0 && fn_1_179734(r1) != 0) {
            s32 rows = fn_1_1796E8(r1);
            for (s32 row = 0; row < rows; row++) {
                if (fn_1_179E94(r1, row, 0) == 0) {
                    void* ent = 0;
                    void* e = heapAlloc(heap, 0x9C);
                    if (e != 0) {
                        ent = fn_1_1079E0(e, heap, r1, row);
                    }
                    list[n++] = ent;
                }
            }
        }
        fn_1_108750();
    }

    for (s32 k = 1; k >= 0; k--) {
        if (rd[k] != 0) {
            dropReader(rd[k]);
        }
    }
}

} // extern "C"
