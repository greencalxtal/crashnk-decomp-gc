// REL unit .text 0x3AE2C..0x3AF34 (inside auto/tu_03ae2c): boot-time
// registration of the scene subsystems and their string handlers.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_1A07C4(int, void*);
void fn_1_1D4830(void*);
void fn_1_1D4238(void);
void fn_1_1D4538(void);
void fn_1_1D024C(void);
void fn_1_1D2B78(void);
void fn_1_1B02CC(void);
void fn_1_46E80(void);
void fn_1_48A94(void);
void fn_1_4A448(void);
void fn_1_4AC40(void);
void fn_1_43B80(void);
void fn_1_417CC(void);
void fn_1_430B8(void);
void fn_1_4275C(void);
void fn_1_4C0F8(void);
void fn_1_49848(void);
void fn_1_456A8(void);
void fn_1_135D90(void);
void fn_1_3F4F4(void);
void fn_1_4AA88(void);
void fn_1_4C054(void);
void fn_1_3B64C(void);
void fn_1_1A0970(void (*handler)(void), void* desc);

void fn_1_3AF54(void);
void fn_1_3AF74(void);
void fn_1_3AF90(void);
void fn_1_3B1E4(void);
void fn_1_3B3D8(void);
void fn_1_3B538(void);
void fn_1_3B590(void);

extern char lbl_1_data_3FE8[];
extern int lbl_1_bss_53058;
}

extern "C" void fn_1_3AE2C(void) {
    char* desc = lbl_1_data_3FE8;
    fn_1_1A07C4(0x73, lbl_1_data_3FE8);
    fn_1_1D4830((void*)lbl_1_bss_53058);
    fn_1_1D4238();
    fn_1_1D4538();
    fn_1_1D024C();
    fn_1_1D2B78();
    fn_1_1B02CC();
    fn_1_46E80();
    fn_1_48A94();
    fn_1_4A448();
    fn_1_4AC40();
    fn_1_43B80();
    fn_1_417CC();
    fn_1_430B8();
    fn_1_4275C();
    fn_1_4C0F8();
    fn_1_49848();
    fn_1_456A8();
    fn_1_135D90();
    fn_1_3F4F4();
    fn_1_4AA88();
    fn_1_4C054();
    fn_1_3B64C();
    fn_1_1A0970(fn_1_3AF54, desc + 0x11C);
    fn_1_1A0970(fn_1_3AF74, desc + 0x12C);
    fn_1_1A0970(fn_1_3AF90, desc + 0x13C);
    fn_1_1A0970(fn_1_3B1E4, desc + 0x14C);
    fn_1_1A0970(fn_1_3B3D8, desc + 0x15C);
    fn_1_1A0970(fn_1_3B538, desc + 0x16C);
    fn_1_1A0970(fn_1_3B590, desc + 0x17C);
}
