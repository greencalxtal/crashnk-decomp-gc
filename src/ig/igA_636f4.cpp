// Engine unit .text 0x800636F4..0x800638E0: handles one "#include" directive
// line: parses the quoted or angle-bracketed name, resolves the target object
// and propagates its fields, with a nesting limit (1 function).
#include "ig/ig_object.h"

extern "C" {
extern igS32 lbl_80233950;
extern char lbl_80233954;
extern char lbl_801FB7D8[];
extern char lbl_801FB7F4[];
extern char* lbl_801FC674;
void* fn_8005A8B4(void* self);
void* fn_80063F44();
void* fn_8006AF4C();
void fn_8006A5D0(void* stream, const char* text);
void fn_8006AB14(void* stream);
igS32 fn_800617F0(void* self, const char* name, const char* fieldName);
igS32 fn_80061C88(void* self, void* owner, igU8 force);
igS32 sscanf(const char* text, const char* fmt, ...);
}

extern "C" void fn_800636F4(void* self, void* a, const char* text, void* unused,
                             igU8 flag) {
    if (!lbl_80233954) {
        lbl_80233954 = 1;
        lbl_80233950 = 0;
    }
    char buf[0x1000];
    igObject* meta;
    igObject* stream;
    char c1;
    char c2;
    if (sscanf(text, lbl_801FB7D8, &c1, buf, &c2) != 3)
        return;
    if (c1 != '"' && c1 != '<')
        return;
    if (c1 == '"' && c2 != '"')
        return;
    if (c1 == '<' && c2 != '>')
        return;
    if (lbl_80233950 >= 0xC)
        return;
    lbl_80233950++;
    fn_8005A8B4(self);
    meta = (igObject*)fn_80063F44();
    fn_8005A8B4(self);
    stream = (igObject*)fn_8006AF4C();
    fn_8006A5D0(stream, *(char**)((char*)a + 0xC));
    fn_8006AB14(stream);
    igS32 found = 0;
    if (*(igS32*)((char*)stream + 0xC) != 0) {
        char* name = *(char**)((char*)stream + 8);
        if (!name)
            name = lbl_801FC674;
        found = fn_800617F0(meta, name, buf);
    }
    if (!found)
        found = fn_800617F0(meta, lbl_801FB7F4, buf);
    if (found)
        fn_80061C88(self, meta, flag);
    lbl_80233950--;
    if (stream)
        stream->release();
    if (meta)
        meta->release();
}
