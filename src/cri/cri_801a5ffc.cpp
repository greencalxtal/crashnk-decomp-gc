// CRI ADX handle teardown (.text 0x801A5FFC..0x801A6040). Flags:
// cflags_engine in configure.py (GC/2.7).

extern "C" {
void fn_801AD840(void* h, int arg);
void fn_801AD9E0(void* h, int arg);
void fn_801ADBE0(void* h);

void fn_801A5FFC(void* h) {
    fn_801AD840(h, 0);
    fn_801AD9E0(h, 0);
    fn_801ADBE0(h);
}
}
