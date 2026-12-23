// REL unit .text 0x1C8A20..0x1C912C: builds four lookup lists from named
// readers (fn_1_1C8A20, 1804 B). Carved from auto/tu_1c8a20.cpp.
//
// Each of the four passes opens a reader with fn_1_6EE4(lbl_1_bss_E78, name).
// It counts the reader's entries whose fn_1_179E94 flag is clear, allocates a
// 0x14-byte list object with that many 0x20-byte items, and feeds every
// qualifying entry (also fn_1_17A090 set) through the list's vtable slot 3.
// The list is stored in the state block at lbl_1_bss_4F1B8 (+0x5F4, +0x5F8,
// +0x5FC, +0x600). The reader is closed through its vtable slot 11.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef signed long s32;
typedef unsigned char u8;

extern "C" {
extern void* lbl_1_bss_E78;      // reader owner (pointer variable)
extern char lbl_1_bss_4F1B8[];   // state block
extern char lbl_1_data_26370[];  // reader name table
extern char lbl_1_data_24B28[];  // list object vtable, first stage
extern char lbl_1_data_24B34[];  // list object vtable, second stage
extern char lbl_1_data_24B44[];  // list object vtable, final

void* fn_1_6EE4(void* g, char* name);
u32 fn_1_1796E8(void* r);
s32 fn_1_179734(void* r);
void fn_1_179630(void* reader, s32 flags);
u8 fn_1_179E94(void* src, s32 line, s32 column);
u8 fn_1_17A090(void* src, s32 line, s32 column);
void fn_1_179B38(void* src, s32 line, s32 column, char* out, s32 size);
void* fn_1_1B8D78(u32 size);
void* fn_1_1B8D58(u32 size);
void* fn_1_1B8E40(u32 size);
}

// The list object as the callbacks see it.
struct ListObj {
    s32 count;     // 0x00
    void* items;   // 0x04
    void* vptr;    // 0x08
    s32 kind;      // 0x0C
    void* _10;     // 0x10
};

// Calls vtable slot 3 (retail: lwz r12,0x8(obj); lwz r12,0xC(r12); bctrl).
static inline void addItem(ListObj* o, char* item) {
    void** vt = (void**)o->vptr;
    ((void (*)(void*, char*))vt[3])(o, item);
}

// Closes the reader: fn_1_179630, then vtable slot 11 of its first word
// (retail: lwz r3,0(r28); lwz r12,0(r3); lwz r12,0x2C(r12); bctrl).
static inline void closeReader(void* rd) {
    fn_1_179630(rd, -1);
    void* vt = *(void**)rd;
    void** table = *(void***)vt;
    ((void (*)(void*, void*))table[11])(vt, rd);
}

// One of the four passes. Returns the list object, or 0 when the reader is
// missing or has no entries.
static inline ListObj* buildList(char* name) {
    ListObj* obj = 0;
    void* rd = fn_1_6EE4(lbl_1_bss_E78, name);
    if (rd == 0)
        return 0;
    s32 limit = (s32)fn_1_1796E8(rd);
    if (fn_1_179734(rd) > 0) {
        s32 matches = 0;
        for (s32 i = 0; i < limit; i++) {
            if (fn_1_179E94(rd, i, 0) == 0)
                matches++;
        }
        if (matches > 0) {
            obj = (ListObj*)fn_1_1B8D78(0x14);
            if (obj) {
                obj->vptr = lbl_1_data_24B28;
                obj->count = matches;
                obj->kind = 0;
                switch (obj->kind) {
                case 0:
                    obj->items = fn_1_1B8D78(matches << 5);
                    break;
                case 1:
                    obj->items = fn_1_1B8D58(matches << 5);
                    break;
                case 2:
                    obj->items = fn_1_1B8E40(matches << 5);
                    break;
                }
                obj->vptr = lbl_1_data_24B34;
                obj->_10 = 0;
                obj->vptr = lbl_1_data_24B44;
            }
        }
        if (obj) {
            char item[0x20];
            for (s32 i = 0; i < limit; i++) {
                if (fn_1_179E94(rd, i, 0) == 0 && fn_1_17A090(rd, i, 0) != 0) {
                    fn_1_179B38(rd, i, 0, item, 0x20);
                    addItem(obj, item);
                }
            }
        }
    }
    closeReader(rd);
    return obj;
}

extern "C" void fn_1_1C8A20() {
    *(void**)(lbl_1_bss_4F1B8 + 0x5F4) = buildList(lbl_1_data_26370 + 0xE8);
    *(void**)(lbl_1_bss_4F1B8 + 0x5F8) = buildList(lbl_1_data_26370 + 0xF8);
    *(void**)(lbl_1_bss_4F1B8 + 0x5FC) = buildList(lbl_1_data_26370 + 0x108);
    *(void**)(lbl_1_bss_4F1B8 + 0x600) = buildList(lbl_1_data_26370 + 0x118);
}
