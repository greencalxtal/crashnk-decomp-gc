// REL unit .text 0x8C04..0x8D24 (inside auto/tu_008bb8): indexed lookup in one
// of five tables of lbl_1_data_D58 selected by the kind returned from vtable
// slot 0x90 of the object found at key +0xBD8; 0 for an unknown kind.

extern "C" {
extern char lbl_1_data_D58[];
extern void* lbl_1_bss_730;
void* fn_1_13B5B4(void*, void*);

int fn_1_8C04(char* self, int index) {
    if (index >= 5)
        return 0;
    char* obj = (char*)fn_1_13B5B4(*(void**)(self + 4), lbl_1_data_D58 + 0xBD8);
    if (obj == 0)
        return 0;
    int n = *(int*)((char*)lbl_1_bss_730 + 0xA70);
    int kind = (*(int (**)(void*))(*(char**)(obj + 4) + 0x90))(obj);
    int off = n * 0x14 + index * 4;
    switch (kind) {
    case 0x1:
        return *(int*)(lbl_1_data_D58 + 0x7C4 + off);
    case 0xD:
        return *(int*)(lbl_1_data_D58 + 0xB50 + off);
    case 0xE:
    case 0xF:
        return *(int*)(lbl_1_data_D58 + 0x460 + off);
    case 0x13:
        return *(int*)(lbl_1_data_D58 + 0x2C8 + off);
    default:
        return 0;
    }
}
}
