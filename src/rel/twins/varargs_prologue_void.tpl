//@ reference: fn_1_440C
// Varargs function that ignores its arguments and returns nothing: the
// argument save area of the prologue is the whole code.
extern "C" void ${name}(int a, int b, int c, int d, int e, int f, int g, int h, ...) {
}
