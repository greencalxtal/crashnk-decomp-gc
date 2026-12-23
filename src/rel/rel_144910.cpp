// REL unit .text 0x144910..0x144944: frees the second argument.
// Equivalent. The first argument is saved by the retail code but unused, and
// the tested comparison afterwards has no effect on the result.

extern "C" {
void free(void *);
}

extern "C" void fn_1_144910(void *self, void *p) {
    (void)self;
    free(p);
}
