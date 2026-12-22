// CRI ADX file system setup on the DVD (.text 0x801A5D0C..0x801A5DCC). Flags:
// cflags_engine in configure.py (GC/2.7).

extern "C" {
struct AdxtDvdData {
    char pad0[0x3C];
    const char* version;  // +0x3C
    char device0[4];      // +0x40
    char device1[8];      // +0x44
};
extern AdxtDvdData lbl_801E9858;

void fn_801A5DCC(void);
void fn_801ACD24(void);
void fn_801A92C0(void);
void fn_801A73A8(void (*cb)(void), int arg);
void fn_801A8040(const char* device, void (*entry)(void), int arg);
void cvFsSetDefDev(const char* device);
void fn_801A932C(int a, int b, int c, int d);

void fn_801A5D0C(const int* param) {
    AdxtDvdData* d = &lbl_801E9858;
    *(const char* volatile*)&d->version;  // keeps the version string linked
    fn_801A73A8(fn_801A5DCC, 0);
    fn_801A8040(d->device0, fn_801ACD24, 0);
    fn_801A73A8(fn_801A5DCC, 0);
    fn_801A8040(d->device1, fn_801A92C0, 0);
    cvFsSetDefDev(d->device1);
    if (param)
        fn_801A932C(0, 0, 0, *param);
    else
        fn_801A932C(0, 0, 0, 0);
}
}
