// ig unit .text 0x800343BC-0x80034680: partial record decoders that return the
// type, the leading word or the second field without the rest.
#include "ig/ig_event_log.h"

extern "C" igResult fn_800343BC(void* self, igS32 offset, igU32* type) {
    const char* p = (const char*)LOG_BUFFER(self)->data + offset;
    *type = igReadUnsigned(p);
    if ((igS32)*type >= 0x20)
        return lbl_802339DC;
    return lbl_802339D8;
}

extern "C" igResult fn_80034428(void* self, igS32 offset, igU32* key) {
    const char* p = (const char*)LOG_BUFFER(self)->data + offset;
    igS32 type = igReadUnsigned(p);
    if (type >= 0x20)
        return lbl_802339DC;
    signed char length = *p++;
    if (length > *(igS32*)lbl_801F4A68)
        return lbl_802339DC;
    igU32 mask = igReadUnsigned(p);
    if (mask & 1)
        *key = igReadWord(p);
    else
        return lbl_802339DC;
    return lbl_802339D8;
}

extern "C" igResult fn_80034534(void* self, igS32 offset, igU32* out) {
    const char* p = (const char*)LOG_BUFFER(self)->data + offset;
    igS32 type = igReadUnsigned(p);
    if (type >= 0x20)
        return lbl_802339DC;
    signed char length = *p++;
    if (length > *(igS32*)lbl_801F4A68)
        return lbl_802339DC;
    igU32 mask = igReadUnsigned(p);
    if (mask & 1) {
        p += 4;
        *out = 0;
        for (igS32 shift = 0;; shift += 7) {
            *out |= (*p & 0x7F) << shift;
            if (!(*p++ & 0x80))
                break;
        }
    } else {
        return lbl_802339DC;
    }
    return lbl_802339D8;
}
