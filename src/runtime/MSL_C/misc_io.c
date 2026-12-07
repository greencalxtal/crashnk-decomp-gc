// misc_io.c: Metrowerks MSL C library unit transferred from doldecomp/mkdd
// libs/PowerPC_EABI_Support (CC0 1.0).
// retail 0x80079214 (__stdio_atexit); clearerr/feof/ferror/perror are absent from the retail image.

extern void (*__stdio_exit)(void);

extern void __close_all(void);

void __stdio_atexit(void) { __stdio_exit = __close_all; }
