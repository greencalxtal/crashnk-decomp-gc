// main_rel unit .text 0x204DB4-0x204EDC
#include "rel/vv_smoke_gen.h"

extern "C" {
void fn_8005A814(void* self, void* block);
void fn_8011CDF8(void* self);
void fn_800288A4(NodeList* list, int index);
extern NodeList* lbl_1_bss_5BE18;
}

static inline s32 findIndex(NodeList* l, void* const& item) {
    for (s32 i = 0; i < l->count; i++) {
        if (item == l->data[i]) return i;
    }
    return -1;
}

// Frees the particle block and drops the object from the shared generator list,
// releasing the list once it is empty.
extern "C" void fn_1_204DB4(SmokeObj* self) {
    if (self->particles) fn_8005A814(self, self->particles);
    self->owner = 0;
    fn_8011CDF8(self);
    if (lbl_1_bss_5BE18) {
        s32 i = findIndex(lbl_1_bss_5BE18, self);
        if (i >= 0) fn_800288A4(lbl_1_bss_5BE18, i);
        if (lbl_1_bss_5BE18->count == 0) {
            Node* list = (Node*)lbl_1_bss_5BE18;
            list->rc = list->rc - 1;
            if ((list->rc & 0x7FFFFF) == 0) fn_800590E4(list);
            lbl_1_bss_5BE18 = 0;
        }
    }
}

// Point the field at the given value, or at the object's own inline copy.
extern "C" int fn_1_204E9C(u8* self, u8* value) {
    if (value)
        *(u8**)(self + 0x58) = value;
    else
        *(u8**)(self + 0x58) = self + 0x5C;
    return 1;
}

extern "C" int fn_1_204EBC(u8* self, u8* value) {
    if (value)
        *(u8**)(self + 0x90) = value;
    else
        *(u8**)(self + 0x90) = self + 0x94;
    return 1;
}
