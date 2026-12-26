// Engine unit .text 0x8005B7B0..0x8005B960: registers the 5 entries of a
// command group, builds its handler object and installs it (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233818;
extern void* lbl_80233650;
extern char lbl_801FA8F8[];
extern char lbl_8023382C[];
extern void* lbl_802337FC;
igS32 fn_80056B18(void* self);
igS32 fn_800566BC(void* self, const char* name, igS32 n);
void* fn_80056674(void* self, igS32 index);
void* fn_80056688(void* self, const char* name);
void fn_80069550(void* self, const char* name);
void* fn_8004E1C0();
void* fn_8005DC80(void*);
void fn_80054B30(void* self, const char* a, const char* b, igS32 offset, void* meta);
void fn_8005D548(void* self, igS32 a);
void fn_800565F4(void* self, igS32 index, void* value);
void fn_80045A94(void* self, igS32 a);
void fn_80056738(void* self, const char* a, const char* b, const char* c, igS32 index);
}

extern "C" void fn_8005B7B0() {
    void* self = lbl_80233818;
    igS32 base = fn_80056B18(self);
    fn_800566BC(self, lbl_801FA8F8 + 0x14, 5);
    void* e1 = fn_80056674(self, base);
    *(void**)((char*)e1 + 0x38) = lbl_80233650;
    *(igU8*)((char*)e1 + 0x26) = 0;
    void* e2 = fn_80056674(self, base + 1);
    fn_80069550(e2, lbl_801FA8F8 + 0xB0);
    *(igU8*)((char*)e2 + 0x35) = 1;
    *(igU8*)((char*)e2 + 0x26) = 0;
    void* e3 = fn_80056674(self, base + 2);
    *(igU8*)((char*)e3 + 0x26) = 0;
    void* e4 = fn_80056674(self, base + 3);
    *(igU8*)((char*)e4 + 0x26) = 0;
    void* list = *(void**)((char*)self + 0x28);
    void* found = fn_80056688(self, lbl_801FA8F8 + 0xB8);
    igS32 index = -1;
    igS32 off = 0;
    for (igS32 i = 0; i < *(igS32*)((char*)list + 0xC); i++) {
        if (*(void**)(*(char**)((char*)list + 8) + off) == found) {
            index = i;
            break;
        }
        off += 4;
    }
    void* handler = fn_8005DC80(fn_8004E1C0());
    fn_80054B30(handler, lbl_801FA8F8 + 0xB8, lbl_8023382C, 0x18, self);
    *(void**)((char*)handler + 0x38) = lbl_802337FC;
    fn_8005D548(handler, 0);
    *(igU8*)((char*)handler + 0x26) = 0;
    *(void**)((char*)handler + 0x1C) = (void*)lbl_8023382C;
    fn_800565F4(self, index, handler);
    void* e5 = fn_80056674(self, base + 4);
    fn_80045A94(e5, -1);
    fn_80056738(self, lbl_801FA8F8 + 0x74, lbl_801FA8F8 + 0x88, lbl_801FA8F8 + 0x9C, base);
}
