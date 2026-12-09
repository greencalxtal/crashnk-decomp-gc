// Engine unit .text 0x80061E00..0x80061F38: resolves a field name to its id,
// creating the entry when asked (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801E6638[];
extern void* lbl_801FC674;
igS32 fn_8006AE68(const char* a, void* b);
void* fn_8005A8B4(void* self);
void* fn_8006AF4C();
void fn_8006A5D0(void* handle, const char* name);
void fn_8005B9F8(void* list, void* value);
}

extern "C" igS32 fn_80061E00(void* self, const char* name, igU8 create) {
    for (igS32 i = 0; i < 10; i++)
        if (fn_8006AE68(name, lbl_801E6638[i]) == 0)
            return i;
    void* list = *(void**)((char*)self + 0x10);
    igS32 count = *(igS32*)((char*)list + 8);
    for (igS32 i = 0; i < count; i++) {
        void* entry = (*(void***)((char*)list + 0x10))[i];
        void* entryName = *(void**)((char*)entry + 8);
        if (!entryName)
            entryName = lbl_801FC674;
        if (fn_8006AE68(name, entryName) == 0)
            return i + 10;
    }
    if (create) {
        fn_8005A8B4(self);
        void* e = (void*)fn_8006AF4C();
        igS32 index = count + 10;
        fn_8006A5D0(e, name);
        fn_8005B9F8(*(void**)((char*)self + 0x10), e);
        if (e)
            ((igObject*)e)->release();
        return index;
    }
    return -1;
}
