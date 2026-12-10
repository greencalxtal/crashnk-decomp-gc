// Engine unit .text 0x8006F390..0x8006F3A4: stores -1 through three out
// parameters (fn_8006F390). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8006F390(void* self, int* a, int* b, int* c) {
    *a = -1;
    *b = -1;
    *c = -1;
}
