// cri unit .text 0x801DF500-0x801DF560: forwards its arguments to fn_801A225C,
// fn_801A23AC and fn_801A1CEC (which takes the last one).

extern "C" {
void fn_801A225C(void* s);
void fn_801A23AC(void* s, int a, int b, int c, int d);
void fn_801A1CEC(void* s, int arg);
}

extern "C" void fn_801DF500(void* s, int a, int b, int c, int d) {
    fn_801A225C(s);
    fn_801A23AC(s, a, b, c, d);
    fn_801A1CEC(s, d);
}
