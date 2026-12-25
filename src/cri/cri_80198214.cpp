// cri unit .text 0x80198214-0x801983E0
// Reference-counted init/exit of the middleware.

extern "C" {

void* memset(void*, int, unsigned long);
void fn_8019D7C8(void);
void fn_8019D7E8(void);
void fn_8019D808(void);
void fn_8019E5EC(void);
void fn_8019E634(void);
void fn_80199568(void);
void fn_80199598(void);
void fn_801A29C8(void);
int fn_801A29CC(void);
int fn_801A5658(void);
void fn_801A6060(void (*func)(void*, void*), void* obj);
void fn_801A6080(void);
void fn_801A60A0(void);
void fn_801A67C8(void);
void fn_801A6864(void);
void fn_801A93F8(int a, int b);
void fn_801A9CE4(void);
void fn_801A9D88(void);
void fn_801AA630(void);
void fn_801AA678(void);
void fn_801AAF9C(void);
void fn_801AAFEC(void);
void fn_801AB078(void);
void fn_801AB0C0(void);
void fn_801AB4C0(void);
void fn_801AB568(void);
void fn_801ABA98(int a, int b, int (*func)(void*), void* obj);
void fn_801ABC4C(int a, int b);
int fn_801ABD94(int a, int (*func)(void*), void* obj);
int fn_801983E0(void* obj);
int fn_80198404(void* obj);
int fn_80198428(void* obj);
int fn_80198454(void* obj);
void fn_80198478(void* self, void* a);
void fn_8019849C(void* self, void* a);

struct CriState {
    int count;     // 0x00
    int pad4;
    int id8;       // 0x08
    int idC;       // 0x0C
    int flag;      // 0x10
    char work[0xC00];  // 0x14, extends into the following bss symbols
};

extern CriState lbl_8025F3A0;
extern char* volatile lbl_801E8700[];  // version string
extern int lbl_8022D200;

void fn_80198214(void) {
    CriState* st = &lbl_8025F3A0;

    if (--st->count == 0) {
        fn_801A6080();
        fn_801A67C8();
        fn_801A29C8();
        fn_801A9CE4();
        fn_8019D7E8();
        fn_801ABC4C(2, 1);
        fn_801ABC4C(4, st->idC);
        fn_801ABC4C(5, st->id8);
        fn_801AB4C0();
        fn_80199568();
        fn_8019E5EC();
        fn_801AA630();
        fn_801AAF9C();
        fn_801AB078();
        fn_8019D7C8();
    }
}

void fn_801982A4(void) {
    CriState* st;

    lbl_801E8700[0];
    st = &lbl_8025F3A0;
    if (st->count == 0) {
        fn_8019D808();
        fn_8019D7E8();
        fn_801AB0C0();
        fn_801AAFEC();
        fn_801AA678();
        fn_8019E634();
        fn_801A29CC();
        fn_80199598();
        fn_801A6864();
        fn_801A60A0();
        fn_801A9D88();
        fn_801AB568();
        fn_801A6060(fn_8019849C, 0);
        fn_801A93F8((int)fn_80198478, 0);
        memset(st->work, 0, 0xC00);
        if (fn_801A5658() == 1 && lbl_8022D200 == 1) {
            fn_801ABA98(2, 1, fn_80198404, 0);
            st->idC = fn_801ABD94(4, fn_801983E0, 0);
            st->id8 = fn_801ABD94(5, fn_80198454, 0);
        } else {
            st->id8 = fn_801ABD94(5, fn_80198428, 0);
        }
        st->flag = 0;
        fn_8019D7C8();
    }
    st->count++;
}
}
