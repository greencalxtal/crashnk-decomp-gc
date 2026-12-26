// REL unit .text 0x2360BC..0x2360DC: installs the 33F7C vtable
// (after a 33F68 install) and stores arg1 at +4.

typedef unsigned int u32;

extern char lbl_1_data_33F68[];
extern char lbl_1_data_33F7C[];

extern "C" void* fn_1_2360BC(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_33F68;
    *(void**)(arg0 + 0) = lbl_1_data_33F7C;
    *(u32*)(arg0 + 4) = arg1;
    return arg0_;
}
