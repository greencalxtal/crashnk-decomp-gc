// REL unit .text 0x2093B4 (fn_1_2093B4): vtable slot 0x88 forward.
// Verified against the retail disassembly: slot called on arg1 with
// (arg1, arg0), returns 0.

#include "ig/ig_vtable_header.h"

typedef signed long s32;

// Dummies v00..v31 put slot88 at vtable offset 0x88 (8 + 4 * 32).
struct Vt88 {
    IG_MWCC_VT_HEADER();
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void slot88(s32 a);   // +0x88
};

extern "C" s32 fn_1_2093B4(s32 arg0, void* arg1) {
    ((Vt88*)arg1)->slot88(arg0);
    return 0;
}
