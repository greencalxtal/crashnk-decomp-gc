//@ reference: fn_1_1ABAE8
// copies four floats from the second argument to the first
extern "C" void ${name}(float* arg0, const float* arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
    arg0[3] = arg1[3];
}
