#ifndef IG_VTABLE_HEADER_H
#define IG_VTABLE_HEADER_H

/* mwcc's object vptr points at the first word of the vtable, whose first two
 * words are a header, so slot n sits at 8 + 4n. The host C++ ABI (Itanium, used
 * by g++ on every PORT target) makes the vptr point past two header words
 * (offset-to-top, typeinfo), so a view class of a mwcc vtable needs two dummy
 * virtuals first: its slot n is then read at 8 + 4n from the mwcc table.
 * Views are never instantiated, so no host vtable is emitted from them. */
#ifdef PORT
#define IG_MWCC_VT_HEADER() \
    virtual void _mwcc_header0(); \
    virtual void _mwcc_header1()
#else
#define IG_MWCC_VT_HEADER()
#endif

#endif
