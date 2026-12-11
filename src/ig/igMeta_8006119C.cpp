// Engine unit .text 0x8006119C..0x800613AC: formats a run of field-reference
// entries into one buffer and interns it, storing the result in *out
// (fn_8006119C).
#include "ig/ig_object.h"

extern "C" {
void* fn_8004B0E8(igU32 size);
void fn_8004B2E0(void* memory);
void* fn_8005C034(void* object, void* type, igS32 id);
void* fn_80046988(int size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* table, const char* text);
extern void* lbl_802333A8;
extern char lbl_801FB428[];
extern void* lbl_80232B98;
int sprintf(char*, const char*, ...);
int strlen(const char*);
}

struct ReferenceEntry {
    char _00[0xC];
    igS32 _0C;
};

extern "C" void fn_8006119C(char** out, void*, igS32* id, igS32 count, void* object,
                            const char* name, igS32 len) {
    const char* strings = lbl_801FB428;
    char format[0x20];
    char nameField[0x20];
    if (name == 0)
        name = strings + 0xF4;
    if (len == -1)
        len = strlen(name) + 5;
    sprintf(format, strings + 0xF8, len);
    char* buffer = (char*)fn_8004B0E8(count * (strlen(format) + 0x80));
    char* cursor = buffer;
    for (igS32 i = 0; i < count; i++) {
        sprintf(nameField, format, name);
        if (i == 0 && count > 1)
            sprintf(cursor, strings + 0x100, nameField);
        else
            sprintf(cursor, strings + 0x108, nameField);
        cursor = buffer + strlen(buffer);
        if (object != 0) {
            ReferenceEntry* entry = (ReferenceEntry*)fn_8005C034(object, lbl_80232B98, *id);
            if (entry != 0)
                sprintf(cursor, strings + 0x110, entry->_0C);
            else
                sprintf(cursor, strings + 0x120);
        } else {
            sprintf(cursor, strings + 0x120);
        }
    }
    char* interned;
    if (buffer == 0) {
        interned = 0;
    } else {
        if (lbl_802333A8 == 0) {
            void* table = fn_80046988(0x10);
            if (table != 0)
                table = fn_8004679C(table);
            lbl_802333A8 = table;
        }
        interned = fn_800468DC(lbl_802333A8, buffer);
    }
    fn_8004B2E0(buffer);
    *out = interned;
    if (*out)
        *(igS32*)(*out - 4) += 1;
    if (interned) {
        igStringHeader* header = (igStringHeader*)(interned - 8);
        if (--header->count == 0)
            fn_8006BD54(header->block, header);
    }
}
