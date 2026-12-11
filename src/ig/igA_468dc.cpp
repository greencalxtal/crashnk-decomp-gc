// Engine unit .text 0x800468DC..0x80046988: string intern (1 function,
// 0xAC bytes). It looks the text up in the engine string table and, when it is
// missing, takes a block from the table's string pool, copies the text there
// and registers the entry. Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
void* fn_8006B684(void* map, const void* key);
void* fn_8006BC70(void* pool, igU32 size, void** block, void** chunk);
void* fn_8006B730(void* map, void* out, void* value, void* key);
unsigned long strlen(const char* text);
void* memcpy(void*, const void*, unsigned long);
}

struct StringTable {
    void* map;  // +0
    void* pool; // +4
};

extern "C" void* fn_800468DC(StringTable* table, const char* text) {
    if (text == 0)
        return 0;
    void* result = fn_8006B684(table->map, text);
    if (result == 0) {
        void* block = 0;
        void* chunk = 0;
        igU32 size = strlen(text) + 1;
        char* node = (char*)fn_8006BC70(table->pool, size, &block, &chunk);
        memcpy(node, text, size);
        fn_8006B730(table->map, chunk, block, node);
        result = node;
    }
    return result;
}
