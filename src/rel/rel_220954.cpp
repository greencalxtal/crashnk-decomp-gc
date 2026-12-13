// REL unit .text 0x220954..0x220B14: validate arg1 through
// fn_8005A5AC(arg1, lbl_802408D8) into a holder; when set, dispatch
// on fn_8003D81C(*(arg0+0x24), &lbl_1_data_31CDC): zero revalidates
// the holder against lbl_802420A0 and calls fn_8012DD04(holder, item)
// per item of arg0+0x1C list, nonzero calls fn_80112E94(holder, item)
// per item; then release the holder.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
s32 fn_8003D81C(void* a, void* b);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, int tag);
void fn_80112E94(void* holder, void* item);
void fn_8012DD04(void* holder, void* item);
extern s32 lbl_802408D8;
extern s32 lbl_802420A0;
extern char lbl_1_data_31CDC[];
}

extern "C" void fn_1_X00220954(void* arg0, void* arg1) {
    char* p = (char*)arg0;
    RefObj* sp8;
    if (arg1 != 0 && fn_8005A5AC(arg1, lbl_802408D8) != 0) {
        sp8 = (RefObj*)arg1;
    } else {
        sp8 = 0;
    }
    if (sp8 != 0) {
        sp8->refs++;
    }
    if (sp8 != 0) {
        if (fn_8003D81C(*(void**)(p + 0x24), (void*)lbl_1_data_31CDC) == 0) {
            RefObj* var29 = sp8;
            if (var29 == 0 || fn_8005A5AC(var29, lbl_802420A0) == 0) {
                var29 = 0;
            }
            RefObj* spC = var29;
            if (spC != 0) {
                spC->refs++;
            }
            s32 i = 0;
            s32 off = 0;
            for (;;) {
                char* list = *(char**)(p + 0x1C);
                s32 count = list != 0 ? *(s32*)(list + 8) : 0;
                if (i >= count) {
                    break;
                }
                fn_8012DD04(spC, *(void**)(*(char**)(list + 0x10) + off));
                i++;
                off += 4;
            }
            if (spC != 0) {
                spC->refs--;
                if ((spC->refs & 0x7FFFFF) == 0) fn_800590E4(spC);
            }
        } else {
            s32 i = 0;
            s32 off = 0;
            for (;;) {
                char* list = *(char**)(p + 0x1C);
                s32 count = list != 0 ? *(s32*)(list + 8) : 0;
                if (i >= count) {
                    break;
                }
                fn_80112E94(sp8, *(void**)(*(char**)(list + 0x10) + off));
                i++;
                off += 4;
            }
        }
    }
    if (sp8 != 0) {
        sp8->refs--;
        if ((sp8->refs & 0x7FFFFF) == 0) fn_800590E4(sp8);
    }
}
