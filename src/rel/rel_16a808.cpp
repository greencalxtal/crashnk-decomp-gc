// REL unit .text 0x16A808..0x16ADD0: fn_1_16A808 copies the config
// fields from arg3 (two words, a -1-checked word, two floats, a
// word), installs the vtable chain AAC0/BE0/C10... (C10, BE0, AAC0)
// at +0x24 and sets the active byte at +0x20 when any copied field
// is nonzero; when active it builds two identical 0x2BC0-byte buffer
// objects (8/0x10/0xC alloc chain through the holder at arg4) plus a
// 0x578 blob. fn_1_16AAA8 tears the object down: drains the two
// lists at +0x2C/+0x10 (move-to-front relinks under fn_1_16AFA4/
// fn_1_16AF98 and fn_1_169A60/fn_1_169A54 iterators), frees the
// 0x2BC0 chains through slot 0x2C, clears the singleton slots, and
// deletes through fn_80006E00 for a positive argument.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

extern "C" {
extern char lbl_1_data_AAC0;
extern char lbl_1_data_BE0;
extern char lbl_1_data_C10;
extern void* memset(void* dst, s32 value, u32 n);
extern void fn_1_16CD24(void* obj);
extern void fn_1_16BA30(void* obj, s32 arg);
extern void fn_1_16AD88(s32 arg);
extern void fn_1_169A60(void** out, void* node);
extern void fn_1_169A54(void** out, void* node);
extern void fn_1_16AFA4(void** out, void* list);
extern void fn_1_16AF98(void** out, void* list);
extern void fn_1_17771C(void* obj, s32 arg);
extern void fn_80006E00(void* obj);
}

struct Rel16A808Big {
    u8 pad0[4];
    void* f4;
    u8 pad8[8];
    s32 f10;
};

extern "C" Rel16A808Big* lbl_1_bss_49064;

struct Rel16A808Cfg {
    u32 f0;
    u32 f4;
    s32 f8;
    f32 fC;
    s32 f10;
    f32 f14;
};

struct Rel16A808Node {
    Rel16A808Node* next;
    Rel16A808Node* prev;
    s32 f8;
};

struct Rel16A808List {
    void* f0;
    void* f4;
    Rel16A808Node* f8;
    Rel16A808Node* fC;
    u8 pad10[4];
    s32 f14;
};

struct Rel16A808BufObj {
    void* f0;
    void* f4;
    u32 f8;
    u32 fC;
};

struct Rel16A808Wrap {
    void* f0;
    void* f4;
};

struct Rel16A808Obj {
    s32 f0;
    s32 f4;
    u32 f8;
    u32 fC;
    s32 f10;
    f32 f14;
    s32 f18;
    f32 f1C;
    u8 f20;
    u8 pad21[3];
    void* f24;
    s32 f28;
    s32 f2C;
    u8 f30;
    u8 pad31[7];
    void* f38;
    Rel16A808Wrap* f3C;
    Rel16A808Wrap* f40;
    void* f44;
};

typedef void* (*Rel16A808Alloc)(void* holder, u32 size);
typedef void (*Rel16A808Free2C)(void* holder, void* arg);
#define REL16A808_ALLOC(holder, size) \
    ((Rel16A808Alloc)(*(void***)holder)[0x1C / 4])(holder, size)
#define REL16A808_FREE2C(holder, arg) \
    ((Rel16A808Free2C)(*(void***)holder)[0x2C / 4])(holder, arg)

static Rel16A808Wrap* Rel16A808BuildWrap(void* holder) {
    Rel16A808Wrap* wrap = (Rel16A808Wrap*)REL16A808_ALLOC(holder, 8);
    if (wrap != 0) {
        Rel16A808BufObj* inner;
        wrap->f0 = holder;
        inner = (Rel16A808BufObj*)REL16A808_ALLOC(holder, 0x10);
        if (inner != 0) {
            inner->f0 = holder;
            inner->f8 = 0;
            inner->fC = 0;
            {
                Rel16A808BufObj* buf = (Rel16A808BufObj*)REL16A808_ALLOC(holder, 0xC);
                if (buf != 0) {
                    buf->f0 = holder;
                    buf->f8 = 0x2BC0;
                    buf->f4 = REL16A808_ALLOC(holder, 0x2BC0);
                    memset(buf->f4, 0, buf->f8);
                }
                inner->f4 = buf;
            }
        }
        wrap->f4 = inner;
    }
    return wrap;
}

extern "C" void* fn_1_16A808(Rel16A808Obj* self, s32 arg1, s32 arg2, Rel16A808Cfg* arg3, void* holder) {
    u32 t0 = arg3->f0;
    u32 t4 = arg3->f4;
    s32 t8 = arg3->f8;
    f32 tC = arg3->fC;
    s32 t10 = arg3->f10;
    f32 t14 = arg3->f14;
    u8 active = 0;
    self->f0 = arg1;
    self->f4 = arg2;
    self->f8 = t0;
    self->fC = t4;
    self->f10 = t8;
    self->f14 = tC;
    self->f18 = t10;
    self->f1C = t14;
    self->f24 = &lbl_1_data_C10;
    self->f24 = &lbl_1_data_BE0;
    self->f24 = &lbl_1_data_AAC0;
    self->f28 = 1;
    self->f2C = 1;
    self->f30 = 0;
    self->f38 = holder;
    if (t0 != 0 || t4 != 0 || t8 != -1 || tC != 0.0f || t14 != 0.0f) {
        active = 1;
    }
    self->f20 = active;
    if (self->f20 != 0) {
        self->f3C = Rel16A808BuildWrap(holder);
        self->f40 = Rel16A808BuildWrap(holder);
        self->f44 = REL16A808_ALLOC(holder, 0x578);
    }
    return self;
}

extern "C" void* fn_1_16AAA8(Rel16A808Obj* self, s16 arg1) {
    Rel16A808List* list;
    void* sub;
    if (self != 0) {
        fn_1_16CD24(self);
        fn_1_16BA30(self, 3);
        REL16A808_FREE2C((void*)self->f0, *(void**)((char*)self + 0x30));
        list = (Rel16A808List*)self->f2C;
        if (list != 0) {
            void* first;
            void* end;
            void* end2;
            Rel16A808Node* cur;
            fn_1_16AFA4(&first, list);
            cur = (Rel16A808Node*)first;
            for (;;) {
                fn_1_16AF98(&end, list);
                if (cur == (Rel16A808Node*)end) {
                    break;
                }
                fn_1_16AF98(&end2, list);
                if (cur != (Rel16A808Node*)end2) {
                    Rel16A808Node* tmp = cur;
                    cur = cur->next;
                    if (tmp == list->f8) {
                        list->f8 = cur;
                    }
                    tmp->next->prev = tmp->prev;
                    tmp->prev->next = tmp->next;
                    tmp->next = list->fC;
                    tmp->prev = list->fC->prev;
                    list->fC->prev->next = tmp;
                    list->fC->prev = tmp;
                    list->fC = tmp;
                    list->f14 -= 1;
                }
            }
            REL16A808_FREE2C(list->f0, list->f4);
            REL16A808_FREE2C(list->f0, list);
        }
        fn_1_16AD88(self->f14);
        sub = *(void**)((char*)self + 0x10);
        if (sub != 0) {
            void* wrap = *(void**)((char*)sub + 4);
            if (wrap != 0) {
                void* first;
                void* end;
                void* end2;
                Rel16A808Node* cur;
                fn_1_169A60(&first, wrap);
                cur = (Rel16A808Node*)first;
                for (;;) {
                    fn_1_169A54(&end, wrap);
                    if (cur == (Rel16A808Node*)end) {
                        break;
                    }
                    fn_1_169A54(&end2, wrap);
                    if (cur != (Rel16A808Node*)end2) {
                        Rel16A808Node* tmp = cur;
                        Rel16A808Node* next = tmp->next;
                        if (tmp == *(Rel16A808Node**)((char*)wrap + 8)) {
                            *(Rel16A808Node**)((char*)wrap + 8) = next;
                        }
                        tmp->next->prev = tmp->prev;
                        tmp->prev->next = tmp->next;
                        tmp->next = *(Rel16A808Node**)((char*)wrap + 0xC);
                        tmp->prev = (*(Rel16A808Node**)((char*)wrap + 0xC))->prev;
                        (*(Rel16A808Node**)((char*)wrap + 0xC))->prev->next = tmp;
                        (*(Rel16A808Node**)((char*)wrap + 0xC))->prev = tmp;
                        *(Rel16A808Node**)((char*)wrap + 0xC) = tmp;
                        *(s32*)((char*)wrap + 0x14) -= 1;
                        cur = next;
                    }
                }
                REL16A808_FREE2C(*(void**)wrap, *(void**)((char*)wrap + 4));
            }
            REL16A808_FREE2C(*(void**)sub, sub);
        }
        fn_1_17771C(self->f3C, -1);
        REL16A808_FREE2C(*(void**)self->f3C, self->f3C);
        if (lbl_1_bss_49064->f4 == self) {
            lbl_1_bss_49064->f4 = 0;
        }
        if (lbl_1_bss_49064->f10 == self->f14) {
            lbl_1_bss_49064->f10 = 0;
        }
        if (arg1 > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
