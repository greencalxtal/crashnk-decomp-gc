// REL unit .text 0x242CA4..0x242FB8: fn_1_242CA4 calls slot
// 0x34 on *arg0; fn_1_242CD0 pushes the CONSTRAINT SOLVER
// class entry, warns when no "Drag" entry exists among the
// F0 object's children, fans slot 0x24 over the FC list and
// pops; fn_1_242DE4 fans slot 0x2C and writes RB_COLLECTION;
// fn_1_242EA0 parses BEGIN_CONSTRAINT blocks (allocating
// the lbl_1_bss_664F4 singleton, resolving types through
// fn_1_2429F4, recovering via fn_1_2416E0), then resolves
// the rigid-body collection and links via fn_1_2886FC.
// Arguments checked against the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern void* lbl_1_bss_664F4;
extern char lbl_1_rodata_17E88[];
extern char lbl_1_rodata_17F08[];
extern char lbl_1_rodata_17F1C[];
extern char lbl_1_rodata_17F24[];
extern char lbl_1_rodata_17F5C[];
extern char lbl_1_rodata_17F6C[];
extern char lbl_1_rodata_17F9C[];
extern char lbl_1_rodata_17FAC[];
extern char lbl_1_rodata_17FC0[];
extern char lbl_1_rodata_17FF0[];
extern char lbl_1_rodata_18004[];

extern "C" {
void fn_1_242CA4(void** arg0);
s32 fn_1_242CD0(void* arg0, void* arg1);
void fn_1_242DE4(void* arg0, void* arg1);
void fn_1_242EA0(void* arg0, void* arg1);
void fn_1_23FA88(void* list, void* a, void* b);
s32 fn_1_2418B4(void* a, void* b);
u8 fn_1_23FA04(void* list);
void fn_1_23F88C(void* list, void* msg);
s32 fn_1_239428(void* a, void* b);
void fn_1_252930(void* out, void* str, int n);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_2559BC(void* a, void* b);
u8 fn_1_2526B8(void* a, void* b);
u8 fn_1_252604(void* a, void* b);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417DC(void* msg);
void* fn_1_236D64(int size, int align);
void* fn_1_242A8C(void* arg0);
void* fn_1_2429F4(void* a, void* b, void* c);
void fn_1_2416E0(void* a, void* b, void* c, void* d);
void fn_1_23A1C8(void* list, void* entry, int one, void** out);
void* fn_1_253268(void* a, void* b);
void fn_1_2886FC(void* a, void* b, s32 c);
}

extern "C" void fn_1_242CA4(void** arg0) {
    void* obj = *arg0;
    ((void (**)(void*))*(void**)obj)[0x34 / 4](obj);
}

extern "C" s32 fn_1_242CD0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1, lbl_1_rodata_17F08, *(void**)(arg0 + 0x14));
    fn_1_2418B4(arg0_, arg1);
    u8 var_r27 = 0;
    s32 var_r26 = 0;
    s32 var_r29 = 0;
    while (var_r26 < *(s32*)(*(char**)(arg0 + 0xF0) + 0x108)) {
        void* entry =
            *(void**)(*(char**)(*(char**)(arg0 + 0xF0) + 0x10C) + var_r29);
        void* slotRes =
            ((void* (**)(void*))*(void**)entry)[0x1C / 4](entry);
        if (fn_1_239428(lbl_1_rodata_17F1C, slotRes) == 0) {
            var_r27 = 1;
        }
        var_r26 += 1;
        var_r29 += 4;
    }
    if (var_r27 == 0) {
        fn_1_23F88C(arg1, lbl_1_rodata_17F24);
    }
    char* cur = *(char**)(arg0 + 0xFC);
    char* end =
        *(char**)(arg0 + 0xFC) + *(s32*)(arg0 + 0xF8) * 4;
    while ((u32)cur < (u32)end) {
        void* obj = *(void**)cur;
        ((void (**)(void*, void*))*(void**)obj)[0x24 / 4](obj, arg1);
        cur += 4;
    }
    return fn_1_23FA04(arg1) == 0;
}

extern "C" void fn_1_242DE4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* cur = *(char**)(arg0 + 0xFC);
    char* end =
        *(char**)(arg0 + 0xFC) + *(s32*)(arg0 + 0xF8) * 4;
    while ((u32)cur < (u32)end) {
        void* obj = *(void**)cur;
        ((void (**)(void*, void*))*(void**)obj)[0x2C / 4](obj, arg1);
        cur += 4;
    }
    u32 buf[3];
    fn_1_252930(buf, lbl_1_rodata_17F5C, 0);
    void* p = fn_1_2561E8(arg1, buf);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0x100) + 0x14));
    fn_1_2528AC(buf, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_242EA0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    for (;;) {
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_17FAC) == 0) {
            break;
        }
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (lbl_1_bss_664F4 == 0) {
            char* made = (char*)fn_1_236D64(0x14, 0x1A);
            *(s32*)(made + 4) = 0x14;
            void* res = made;
            if (made != 0) {
                res = fn_1_242A8C(made);
            }
            lbl_1_bss_664F4 = res;
        }
        void* node = fn_1_2429F4(lbl_1_bss_664F4, arg0 + 0xE0, arg0_);
        if (node == 0) {
            fn_1_2416E0(arg0_, lbl_1_rodata_17F6C, arg1,
                        lbl_1_rodata_17F9C);
            continue;
        }
        ((void (**)(void*, void*))*(void**)node)[0x28 / 4](node, arg1);
        void* sp8 = node;
        fn_1_23A1C8(arg0 + 0xF4,
                    (void*)((char*)*(void**)(arg0 + 0xFC) +
                            *(s32*)(arg0 + 0xF8) * 4),
                    1, &sp8);
        void* temp27 =
            ((void* (**)(void*))*(void**)node)[0x30 / 4](node);
        void* slot34Res =
            ((void* (**)(void*))*(void**)arg0_)[0x34 / 4](arg0_);
        ((void (**)(void*, void*))*(void**)slot34Res)[0x20 / 4](
            slot34Res, temp27);
    }
    if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_17F5C) != 0) {
        fn_1_2417DC(lbl_1_rodata_17FC0);
    }
    fn_1_255FD4(arg1, arg0 + 0x18);
    void* coll = fn_1_253268(*(void**)(arg0 + 0xF0), arg0 + 0x18);
    if (coll == 0) {
        *(void**)(arg0 + 0x100) = 0;
    } else {
        void* slotRes =
            ((void* (**)(void*))*(void**)coll)[0x1C / 4](coll);
        if (fn_1_239428(lbl_1_rodata_17FF0, slotRes) != 0) {
            *(void**)(arg0 + 0x100) = 0;
        } else {
            *(void**)(arg0 + 0x100) = coll;
        }
    }
    if (*(void**)(arg0 + 0x100) == 0) {
        fn_1_2417DC(lbl_1_rodata_18004);
    }
    void* collObj = *(void**)(arg0 + 0x100);
    void* at104 = *(void**)((char*)collObj + 0x104);
    void* slot34Res =
        ((void* (**)(void*, void*))*(void**)arg0_)[0x34 / 4](arg0_, collObj);
    fn_1_2886FC(at104, slot34Res, 0x7FFFFFFF);
}
