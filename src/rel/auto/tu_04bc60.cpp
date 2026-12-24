// main_rel unit .text 0x4BC60-0x4BEEC (card 1098: fn_1_4BC60, fn_1_4BE4C, fn_1_4BE9C)
#include "global.h"

// The text dictionary (rel_1bb218.cpp TextDict): entries at +0x4, count at +0x10.
struct NameDict {
    s32 capacity;           // 0x00
    void* entries;          // 0x04: 12-byte entries
    void* vtbl;             // 0x08
    s32 kind;               // 0x0C
    s32 count;              // 0x10
};

struct NameEntry {
    s32 id;                 // 0x00
    s32 value;              // 0x04
    u8 flag;                // 0x08
};

// Request record on the stack (asm 0xC..0x18): kind 1, index, name value.
struct NameKey {
    volatile s32 kind;      // 0x00 (retail reloads it each pass)
    s32 index;              // 0x04
    s32 value;              // 0x08
};

extern "C" {
void* fn_1_1A23AC();
void* fn_1_1A2B38(char* name);
void* fn_1_1A4574(char* name, s32* outIdx);
void* fn_1_1B9CA8(void* a, void* b);
s32 fn_1_1BB3CC(NameDict* dict, const char* name);
void fn_1_1C30BC(void* a, s32 b);
void fn_1_1C33A4(void* a, s32 b);
void* fn_1_9F9C(void* a, void* b);
}

extern char lbl_1_data_A0B8[];

// Looks `name` up in the dictionary and updates the matching entry; returns 1 when
// an entry was written (or the scan ended on a flagged entry), 0 otherwise.
extern "C" u8 fn_1_4BC60(const char* name, u8 flag) {
    NameDict* dict = (NameDict*)fn_1_1A23AC();
    s32 index = fn_1_1BB3CC(dict, name);
    if (index < 0) {
        return 0;
    }

    char* base = lbl_1_data_A0B8;
    char* text;
    if (flag != 0) {
        text = (char*)fn_1_9F9C(base + 0xDC, base + 0xC0);
        if (text == 0) {
            text = base + 0xC0;
        }
    } else {
        text = (char*)fn_1_9F9C(base + 0xDC, base + 0xE8);
        if (text == 0) {
            text = base + 0xE8;
        }
    }

    NameKey key;
    key.kind = 1;
    key.index = index;
    key.value = (s32)fn_1_1A2B38(text);

    u8 result = 0;
    u8* out = &result;
    s32 savedValue = 0;
    u8 savedFlag = 0;
    NameEntry* savedEntry = 0;
    u8 savedHasEntry = 0;

    s32 off = 0;
    for (s32 i = 0; i < dict->count; i++, off += 12) {
        NameEntry* e = (NameEntry*)((char*)dict->entries + off);
        s32 handled = 0;
        switch (key.kind) {
        case 1:
            if (e->id == key.index) {
                e->value = key.value;
                e->flag = 1;
                *out = 1;
                handled = 1;
            }
            break;
        case 0:
            if (key.index == e->id) {
                savedEntry = e;
                savedHasEntry = 1;
                if (savedFlag != 0) {
                    e->value = savedValue;
                    e->flag = 1;
                    *out = 1;
                    handled = 1;
                    break;
                }
            }
            if (key.value == e->id) {
                if (e->flag != 0) {
                    savedValue = e->value;
                    savedFlag = 1;
                    if (savedHasEntry != 0) {
                        savedEntry->value = savedValue;
                        savedEntry->flag = 1;
                        *out = 1;
                        handled = 1;
                    }
                } else {
                    handled = 1;
                }
            }
            break;
        default:
            break;
        }
        if (handled != 0) {
            break;
        }
    }
    return result;
}

// Thin wrappers: look up `name`, then forward `value` to the owner's setter.
extern "C" void fn_1_4BE4C(char* name, void* b, s32 c) {
    void* screen = fn_1_1A4574(name, 0);
    void* ref = fn_1_1B9CA8(screen, b);
    fn_1_1C30BC(*(void**)((char*)ref + 0x10), c);
}

extern "C" void fn_1_4BE9C(char* name, void* b, s32 c) {
    void* screen = fn_1_1A4574(name, 0);
    void* ref = fn_1_1B9CA8(screen, b);
    fn_1_1C33A4(*(void**)((char*)ref + 0x10), c);
}
