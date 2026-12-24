// REL unit .text 0x105714..0x1058FC (game audio): builds the listener-region
// table. Opens audio/<lang>_listenerregions.csv, allocates the 8-byte handle at
// self+0x2F4, counts the valid rows into self+0x2D4, then allocates one 0x34-byte
// entry per valid row into the pointer list at self+0x2D0. Equivalent C, not
// matching. Names are local placeholders; offsets and callees come from the
// retail disassembly, the format string was read from the .data bytes.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define AT(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_E78;     // resource manager (lookup root)
extern void* lbl_1_bss_28B0;    // global state; +0x17C is the language id
extern void* lbl_1_bss_730;     // settings; +0x54 is the allocator object

void* fn_1_6EE4(void* g, const char* name);
s32 fn_1_1796E8(void* reader);
u32 fn_1_179734(void* reader);
u8 fn_1_179E94(void* reader, s32 row, s32 col);
void fn_1_179630(void* reader, s32 flags);
void* fn_1_107D98(void* self, void* heap, void* table, s32 row, void* extra);
void* fn_1_136A10(void* settings54, s32 flag);
s32 fn_1_AE5EC(s32 lang);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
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

void fn_1_105714(void* self) {
    void* allocator = fn_1_136A10(AT(lbl_1_bss_730, 0x54, void*), 1);
    void* handle = heapAlloc(allocator, 8);
    if (handle != 0) {
        AT(handle, 0, void*) = allocator;
        AT(handle, 4, s32) = 0;
    }
    AT(self, 0x2F4, void*) = handle;

    char name[0xA0];
    fn_1_13A2DC(name, 0xA0, "audio/%s_listenerregions.csv",
                fn_1_AE5EC(AT(lbl_1_bss_28B0, 0x17C, s32)));
    void* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    if (reader == 0) {
        return;
    }

    if (fn_1_179734(reader) != 0) {
        AT(self, 0x2D4, s32) = 0;
        s32 rows = fn_1_1796E8(reader);
        for (s32 row = 0; row < rows; row++) {
            if (fn_1_179E94(reader, row, 0) == 0) {
                AT(self, 0x2D4, s32) = AT(self, 0x2D4, s32) + 1;
            }
        }

        s32 count = AT(self, 0x2D4, s32);
        if (count > 0) {
            AT(self, 0x2D0, void*) = heapAlloc(allocator, (u32)count * 4);
            rows = fn_1_1796E8(reader);
            s32 off = 0;
            for (s32 row = 0; row < rows; row++) {
                if (fn_1_179E94(reader, row, 0) == 0) {
                    void* entry = heapAlloc(allocator, 0x34);
                    void* value = entry;
                    if (entry != 0) {
                        value = fn_1_107D98(entry, allocator, reader, row,
                                            AT(self, 0x2F4, void*));
                    }
                    *(void**)((u8*)AT(self, 0x2D0, void*) + off) = value;
                    off += 4;
                }
            }
        }
    }
    dropReader(reader);
}

}
