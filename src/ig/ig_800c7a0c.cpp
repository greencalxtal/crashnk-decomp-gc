// ig unit .text 0x800C7A0C-0x800C7AF8 (fn_800C7A0C): creates a 0x1C-byte object,
// stamps the vtable chain, reads the default-value word at lbl_802329D0->_390 and
// destroys the object again (vtable reset, release of the member at +0x14).
#include "ig/ig_twins.h"

extern "C" char __vt__10igDataList[], __vt__16igTList_801F1880[], __vt__12igObjectList[];
extern "C" char lbl_8020D9B4[], lbl_8020D95C[];

extern "C" void* fn_800C7A0C() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__10igDataList;
        *(void**)obj = __vt__16igTList_801F1880;
        *(void**)obj = __vt__12igObjectList;
        *(void**)obj = lbl_8020D9B4;
        *(void**)obj = lbl_8020D95C;
        *(void**)((char*)obj + 0x14) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_8020D95C;
        void* p = *(void**)((char*)obj + 0x14);
        if ((char*)obj + 0x14 != 0 && p) {
            igU32* hdr = (igU32*)((char*)p - 8);
            if (--hdr[1] == 0)
                fn_8006BD54((void*)hdr[0], hdr);
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
