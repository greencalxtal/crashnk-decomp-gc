// Engine unit .text 0x800710F8..0x8007112C: forward a byte to virtual slot
// 0x80 of the object (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"
#include "ig/ig_vtable_header.h"

// Dummies v00..v29 put slotFwd at vtable offset 0x80 (8 + 4 * 30).
struct VtFwd {
    IG_MWCC_VT_HEADER();
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void slotFwd(igS8* p);
};

extern "C" void fn_800710F8(void** self, igS8 value) {
    igS8 tmp = value;
    ((VtFwd*)self)->slotFwd(&tmp);
}
