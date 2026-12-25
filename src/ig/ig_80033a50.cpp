// ig unit .text 0x80033A50-0x800343BC: decodes one packed log record (vtable
// +0x60): type byte, length byte, field mask, then the fields the mask names.
#include "ig/ig_event_log.h"

extern "C" char* fn_8006CC28(void* table, igS32 index);
extern "C" void fn_80036E8C(void* request);
extern "C" igU32 fn_80036EF4(void* self, igS32 i);
extern "C" void fn_80036F38(void* self, igS32 i, igS32 value);
extern "C" void fn_80036F94(void* self, igS32 i, igS32 value);
extern "C" void fn_80036FF0(void* self, igS32 i, igS32 value);

#define STRING(table) fn_8006CC28(FLD(void*, self, table), igReadSigned(p))

extern "C" igResult fn_80033A50(void* self, igS32 offset, igEventRecord* out) {
    if (offset < 0 || offset >= LOG_BUFFER(self)->count)
        return lbl_802339DC;
    const char* p = (const char*)LOG_BUFFER(self)->data + offset;
    fn_80036E8C(out);
    out->type = igReadUnsigned(p);
    if (out->type >= 0x20)
        return lbl_802339DC;
    signed char length = *p++;
    if (length > *(igS32*)lbl_801F4A68)
        return lbl_802339DC;
    igU32 mask = igReadUnsigned(p);
    if (mask & 0x1) {
        out->_08 = igReadWord(p);
        p += 4;
        out->_0C = igReadSigned(p);
        out->_10 = igReadSigned(p);
    }
    if (mask & 0x200)
        out->_14 = igReadUnsigned(p);
    if (mask & 0x400)
        out->_18 = igReadSigned(p);
    if (mask & 0x800)
        out->_1C = STRING(0x38);
    if (mask & 0x1000)
        out->_20 = igReadUnsigned(p);
    if (mask & 0x2000)
        out->_24 = igReadSigned(p);
    if (mask & 0x4000)
        out->_28 = STRING(0x38);
    out->_04 = igReadSigned(p);
    if (mask & 0x2)
        out->_2C = STRING(0x2C);
    if (mask & 0x40)
        out->_30 = STRING(0x30);
    if (mask & 0x80)
        out->_34 = STRING(0x34);
    if (mask & 0x4)
        out->_38 = STRING(0x38);
    if (mask & 0x100)
        out->_3C = STRING(0x2C);
    if (mask & 0x8)
        out->_40 = STRING(0x3C);
    if (mask & 0x10)
        out->_44 = igReadUnsigned(p);
    if (mask & 0x20) {
        igS32 index = igReadSigned(p);
        void* lists = FLD(void*, self, 0x40);
        out->_48 = ((const char** (*)(void*, igS32))VFN(lists, 0x58))(lists, index);
    }
    if (mask & 0x8000) {
        out->channelFlags = igReadUnsigned(p);
        igS32 i = 0;
        igU32 kind;
        do {
            kind = fn_80036EF4(out, i);
            switch (kind) {
            case 1:
                fn_80036F38(out, i, igReadSigned(p));
                break;
            case 2:
                fn_80036F94(out, i, igReadUnsigned(p));
                break;
            case 3:
                fn_80036FF0(out, i, (igS32)STRING(0x38));
                break;
            }
            i++;
        } while (kind != 0);
    }
    return lbl_802339D8;
}
