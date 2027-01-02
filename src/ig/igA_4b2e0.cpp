// Engine unit .text 0x8004B2E0..0x8004B32C (1 function, 0x4C bytes).
//
// Finds the pool entry that owns `p` and calls its virtual slot at vtable
// +0xE4 with (entry, p). A null argument or no entry does nothing.
//
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_vtable_header.h"

typedef unsigned long u32;

struct Entry {
    IG_MWCC_VT_HEADER();
    // vptr at 0x00; 55 dummy slots put release at vtable +0xE4
    virtual void d00(); virtual void d04(); virtual void d08(); virtual void d0c();
    virtual void d10(); virtual void d14(); virtual void d18(); virtual void d1c();
    virtual void d20(); virtual void d24(); virtual void d28(); virtual void d2c();
    virtual void d30(); virtual void d34(); virtual void d38(); virtual void d3c();
    virtual void d40(); virtual void d44(); virtual void d48(); virtual void d4c();
    virtual void d50(); virtual void d54(); virtual void d58(); virtual void d5c();
    virtual void d60(); virtual void d64(); virtual void d68(); virtual void d6c();
    virtual void d70(); virtual void d74(); virtual void d78(); virtual void d7c();
    virtual void d80(); virtual void d84(); virtual void d88(); virtual void d8c();
    virtual void d90(); virtual void d94(); virtual void d98(); virtual void d9c();
    virtual void da0(); virtual void da4(); virtual void da8(); virtual void dac();
    virtual void db0(); virtual void db4(); virtual void db8(); virtual void dbc();
    virtual void dc0(); virtual void dc4(); virtual void dc8(); virtual void dcc(); virtual void dd0();
    virtual void dd4(); virtual void dd8();
    virtual void release(void* p);
};

extern "C" Entry* fn_8004E358(void* p);

extern "C" void fn_8004B2E0(void* p) {
    if (p != 0) {
        Entry* entry = fn_8004E358(p);
        if (entry != 0)
            entry->release(p);
    }
}
