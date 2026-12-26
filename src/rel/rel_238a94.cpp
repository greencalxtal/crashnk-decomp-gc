// REL unit .text 0x238A94..0x238AF4: copies the default
// streambuf source name into the buffer at fn_1_23970C()+0xC
// (length from fn_1_2395CC plus the NUL).

typedef signed long s32;

extern char lbl_1_data_3412C[];

extern "C" {
void fn_1_238A94(s32* arg0);
s32 fn_1_2395CC(char* s);
void* fn_1_23970C(s32 size);
void fn_1_2396A0(void* dst, void* src, s32 size);
}

extern "C" void fn_1_238A94(s32* arg0) {
    s32 len = fn_1_2395CC(lbl_1_data_3412C);
    *arg0 = (s32)fn_1_23970C(len) + 0xC;
    fn_1_2396A0((void*)*arg0, lbl_1_data_3412C, len + 1);
}
