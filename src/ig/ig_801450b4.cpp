// Engine unit .text 0x801450B4..0x80145160 (fn_801450B4, 1 function): for each entry
// of the list at self+0x28, asks the entry's child (+0x0C) for a box through
// virtual slot 0x50, copies it into the entry's node (+0x08, offset 0x18) and calls
// the node's virtual slot 0x54.
#include "ig/ig_twins.h"
#include "ig/ig_vtable_header.h"

// Dummies v00..v17 put box() at vtable offset 0x50 (8 + 4 * 18) and run() at 0x54.
struct VtBoxNode {
    IG_MWCC_VT_HEADER();
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual float* box(void* arg);
    virtual void run();
};

extern "C" void fn_801450B4(char* self) {
    char* entry;
    for (igS32 i = 0; i < *(igS32*)(*(char**)(self + 0x28) + 0x08); ++i) {
        char** items = *(char***)(*(char**)(self + 0x28) + 0x10);
        entry = items[i];
        float* box = ((VtBoxNode*)*(void**)(entry + 0x0C))->box(*(void**)(self + 0x08));
        char* node = *(char**)(entry + 0x08);
        float* dst = (float*)(node + 0x18);
        dst[0] = box[0];
        dst[1] = box[1];
        dst[2] = box[2];
        dst[3] = box[3];
        ((VtBoxNode*)node)->run();
    }
}
