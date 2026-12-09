//@ reference: fn_8003B760
// Varargs function that ignores its arguments and returns -1: the argument
// save area of the prologue is the whole code.
extern "C" int ${name}(int a, int b, int c, int d, int e, int f, int g, int h, ...) {
    return -1;
}
