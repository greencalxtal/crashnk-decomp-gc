// Engine unit .text 0x80090AEC..0x80090BBC: teardown of a holder: calls a
// virtual slot on every element of its list, one on the cached object, then
// releases the cached reference (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

struct List {
    igU8 _00[8];
    igS32 count;    // 0x08
    igU8 _0C[4];
    void** items;   // 0x10
};

struct Holder {
    igU8 _00[0x0C];
    igObject* ref0C;  // 0x0C
    igS32 index10;    // 0x10
    List* list14;     // 0x14
};

// Dummies put the slot at vtable offset 0x64 (8 + 4 * 23).
struct VtItem {
    IG_MWCC_VT_HEADER();
    virtual void d000(); virtual void d001(); virtual void d002(); virtual void d003(); virtual void d004(); virtual void d005(); virtual void d006(); virtual void d007();
    virtual void d008(); virtual void d009(); virtual void d010(); virtual void d011(); virtual void d012(); virtual void d013(); virtual void d014(); virtual void d015();
    virtual void d016(); virtual void d017(); virtual void d018(); virtual void d019(); virtual void d020(); virtual void d021(); virtual void d022();
    virtual void run();
};

// Dummies put the slot at vtable offset 0x2F4 (8 + 4 * 187).
struct VtRef {
    IG_MWCC_VT_HEADER();
    virtual void d000(); virtual void d001(); virtual void d002(); virtual void d003(); virtual void d004(); virtual void d005(); virtual void d006(); virtual void d007();
    virtual void d008(); virtual void d009(); virtual void d010(); virtual void d011(); virtual void d012(); virtual void d013(); virtual void d014(); virtual void d015();
    virtual void d016(); virtual void d017(); virtual void d018(); virtual void d019(); virtual void d020(); virtual void d021(); virtual void d022(); virtual void d023();
    virtual void d024(); virtual void d025(); virtual void d026(); virtual void d027(); virtual void d028(); virtual void d029(); virtual void d030(); virtual void d031();
    virtual void d032(); virtual void d033(); virtual void d034(); virtual void d035(); virtual void d036(); virtual void d037(); virtual void d038(); virtual void d039();
    virtual void d040(); virtual void d041(); virtual void d042(); virtual void d043(); virtual void d044(); virtual void d045(); virtual void d046(); virtual void d047();
    virtual void d048(); virtual void d049(); virtual void d050(); virtual void d051(); virtual void d052(); virtual void d053(); virtual void d054(); virtual void d055();
    virtual void d056(); virtual void d057(); virtual void d058(); virtual void d059(); virtual void d060(); virtual void d061(); virtual void d062(); virtual void d063();
    virtual void d064(); virtual void d065(); virtual void d066(); virtual void d067(); virtual void d068(); virtual void d069(); virtual void d070(); virtual void d071();
    virtual void d072(); virtual void d073(); virtual void d074(); virtual void d075(); virtual void d076(); virtual void d077(); virtual void d078(); virtual void d079();
    virtual void d080(); virtual void d081(); virtual void d082(); virtual void d083(); virtual void d084(); virtual void d085(); virtual void d086(); virtual void d087();
    virtual void d088(); virtual void d089(); virtual void d090(); virtual void d091(); virtual void d092(); virtual void d093(); virtual void d094(); virtual void d095();
    virtual void d096(); virtual void d097(); virtual void d098(); virtual void d099(); virtual void d100(); virtual void d101(); virtual void d102(); virtual void d103();
    virtual void d104(); virtual void d105(); virtual void d106(); virtual void d107(); virtual void d108(); virtual void d109(); virtual void d110(); virtual void d111();
    virtual void d112(); virtual void d113(); virtual void d114(); virtual void d115(); virtual void d116(); virtual void d117(); virtual void d118(); virtual void d119();
    virtual void d120(); virtual void d121(); virtual void d122(); virtual void d123(); virtual void d124(); virtual void d125(); virtual void d126(); virtual void d127();
    virtual void d128(); virtual void d129(); virtual void d130(); virtual void d131(); virtual void d132(); virtual void d133(); virtual void d134(); virtual void d135();
    virtual void d136(); virtual void d137(); virtual void d138(); virtual void d139(); virtual void d140(); virtual void d141(); virtual void d142(); virtual void d143();
    virtual void d144(); virtual void d145(); virtual void d146(); virtual void d147(); virtual void d148(); virtual void d149(); virtual void d150(); virtual void d151();
    virtual void d152(); virtual void d153(); virtual void d154(); virtual void d155(); virtual void d156(); virtual void d157(); virtual void d158(); virtual void d159();
    virtual void d160(); virtual void d161(); virtual void d162(); virtual void d163(); virtual void d164(); virtual void d165(); virtual void d166(); virtual void d167();
    virtual void d168(); virtual void d169(); virtual void d170(); virtual void d171(); virtual void d172(); virtual void d173(); virtual void d174(); virtual void d175();
    virtual void d176(); virtual void d177(); virtual void d178(); virtual void d179(); virtual void d180(); virtual void d181(); virtual void d182(); virtual void d183();
    virtual void d184(); virtual void d185(); virtual void d186();
    virtual void setIndex(igS32 index);
};

extern "C" void fn_80090AEC(Holder* self) {
    if (self->list14 != 0) {
        for (igS32 i = 0; i < self->list14->count; i++) {
            void* item = self->list14->items[i];
            ((VtItem*)item)->run();
        }
    }
    if (self->index10 != -1)
        ((VtRef*)self->ref0C)->setIndex(self->index10);
    self->index10 = -1;
    if (self->ref0C != 0)
        self->ref0C->release();
    self->ref0C = 0;
}
