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
void* fn_8004679C(void*);
void fn_8006BD54(void* block, void* chunk);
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

// Returned by hidden pointer (r3), so the stream goes in r4.
struct StrRef {
    char* p;
    StrRef() : p(0) {}
    StrRef(const StrRef& o) : p(o.p) {
        if (p)
            ((igStringHeader*)(p - 8))->count++;
    }
    ~StrRef() { releaseString(p); }
};
class StrStreamVt {
public:
    virtual void v008();
    virtual void v00C();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01C();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02C();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03C();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04C();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05C();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06C();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07C();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08C();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09C();
    virtual void v0A0();
    virtual void v0A4();
    virtual void v0A8();
    virtual void v0AC();
    virtual void v0B0();
    virtual void v0B4();
    virtual void v0B8();
    virtual void v0BC();
    virtual void v0C0();
    virtual void v0C4();
    virtual void v0C8();
    virtual void v0CC();
    virtual void v0D0();
    virtual void v0D4();
    virtual StrRef v0x0D8(void* source, void* arg4);
};

extern "C" void fn_800552E0(char** out, void* stream, void* table,
                            igS32 count, void* arg4) {
    char** first = (char**)fn_8005A648(stream, count * 4);
    igS32 total = 0;
    igS32 stored = 0;
    char* source = (char*)table;
    igS32 arrayOff = 0;

    for (igS32 i = 0; i < count; i++) {
        StrRef ref = ((StrStreamVt*)stream)->v0x0D8(source, arg4);
        char* copy = ref.p;

        if (copy) {
            igS32 off = arrayOff;
            stored++;
            arrayOff += 4;
            assignString(*(char**)((char*)first + off), copy);
            total += (igS32)strlen(copy);
            source += (igS32)((igObjectVt0*)stream)->v0x05C();
        }
    }

    char* buffer = (char*)fn_8005A648(stream, total + 1);
    char* cursor = buffer;
    for (igS32 i = 0; i < stored; i++)
        cursor += sprintf(cursor, lbl_801F9E00, first[i]);
    *cursor = 0;

    char* interned = 0;
    if (buffer) {
        if (!lbl_802333A8) {
            void* t = (void*)fn_80046988(0x10);
            if (t)
                t = fn_8004679C(t);
            lbl_802333A8 = (igU8*)t;
        }
        interned = (char*)fn_800468DC(lbl_802333A8, buffer);
    }

    fn_8005A814(stream, first);
    fn_8005A814(stream, buffer);
    *out = interned;
    if (*out)
        ((igStringHeader*)(*out - 8))->count++;
    releaseString(interned);
}

extern "C" igS32 fn_80055564(void* self, void* a, void* b, igS32 count,
                             void* arg4) {
    char* start = (char*)a;
    char* cur = start;
    char* src = (char*)b;
    for (igS32 i = 0; i < count; i++) {
        igS32 n = (igS32)((igObjectVt3*)self)->v0x0D4(src, cur, arg4);
        if (!n)
            return 0;
        cur += n;
        src += (igS32)((igObjectVt0*)self)->v0x05C();
    }
    return (igS32)(cur - start);
}

extern "C" void* fn_80055610(void* self, char* p) {
    p += ((Stream*)self)->_08;
    if (!p)
        return 0;
    return ((igObjectVt*)self)->v0x0D4(p);
}

extern "C" void* fn_80055650(void* self, void* stream, char* p);
