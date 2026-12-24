// cri unit .text 0x801CFA98-0x801CFAC4
// Sets up the 0x20-entry table at lbl_80280A28 through fn_801DE098.

extern "C" {
void fn_801DE098(int cap, int* arr);
extern char lbl_80280A28[];
}

extern "C" void fn_801CFA98(void) {
    fn_801DE098(0x20, (int*)lbl_80280A28);
}
