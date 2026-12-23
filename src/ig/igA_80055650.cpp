// Only .text 0x80055650..0x80055690; the neighbours live in other units.
// Engine unit .text 0x800552E0..0x80055690: string I/O over an engine stream.
// fn_800552E0 reads `count` strings through vtable 0xD8, concatenates them into
// one interned string and returns it; fn_80055564 writes a run of items through
// vtable 0xD4 and returns the bytes used; fn_80055610 / fn_80055650 forward to
// one vtable slot at a byte offset.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern igU8* lbl_802333A8;   // string interning table
extern char lbl_801F9E00[];  // format used to join the strings

void* fn_8005A648(void* stream, igS32 size);
void fn_8005A814(void* stream, void* p);
void* fn_800468DC(void* table, void* key);
void* fn_80046988(igU32 size);
void* fn_8004679C();
void fn_8006BD54(void* block, void* header);
igU32 strlen(const char* s);
igS32 sprintf(char* out, const char* format, ...);
}

// An engine stream object: the byte offset is read at +8.
struct Stream {
    igU8 _00[8];
    igS32 _08;
};

// Release a reference-counted string (header 8 bytes before the characters).
static void releaseString(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

// Store a string into a slot with the retail addRef/release order.
static void assignString(char*& slot, char* p) {
    if (p)
        ((igStringHeader*)(p - 8))->count++;
    releaseString(slot);
    slot = p;
}

extern "C" void fn_800552E0(char** out, void* stream, void* table,
                            igS32 count, void* arg4);

extern "C" igS32 fn_80055564(void* self, void* a, void* b, igS32 count,
                             void* arg4);

extern "C" void* fn_80055610(void* self, char* p);

extern "C" void* fn_80055650(void* self, void* stream, char* p) {
    p += ((Stream*)stream)->_08;
    void** vt = *(void***)stream;
    return ((void* (*)(void*, void*, char*))vt[0xD8 / 4])(self, stream, p);
}
