// REL unit .text 0x226C58..0x226E6C: fn_1_226C58 forwards to
// fn_1_1826C0(arg0, arg1) and clears the byte at arg1+0x2C;
// fn_1_X00226C8C validates arg1 through fn_8005A5AC(arg1,
// lbl_802408D8) into a holder, dispatches on
// fn_8003D81C(*(arg0+0x24), "igSwitch") over the arg0+0x1C list
// (fn_8012DD04 / fn_80112E94 per item), releases the holder, then
// sets arg1+0x2C=1 and copies three floats from arg0+0x38.. to
// arg1+0x30...

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_1_1826C0(void* a, void* b);
s32 fn_8003D81C(void* a, void* b);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, int tag);
void fn_80112E94(void* holder, void* item);
void fn_8012DD04(void* holder, void* item);
extern s32 lbl_802408D8;
extern s32 lbl_802420A0;
extern char lbl_1_data_325A8[];
}

extern "C" void fn_1_226C58(void* arg0, void* arg1) {
    fn_1_1826C0(arg0, arg1);
    *(u8*)((char*)arg1 + 0x2C) = 0;
}

extern "C" void fn_1_X00226C8C(void* arg0, void* arg1) {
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
        if (fn_8003D81C(*(void**)(p + 0x24), (void*)lbl_1_data_325A8) == 0) {
            RefObj* var28 = sp8;
            if (var28 == 0 || fn_8005A5AC(var28, lbl_802420A0) == 0) {
                var28 = 0;
            }
            RefObj* spC = var28;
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
    char* out = (char*)arg1;
    *(u8*)(out + 0x2C) = 1;
    *(f32*)(out + 0x30) = *(f32*)(p + 0x38);
    *(f32*)(out + 0x34) = *(f32*)(p + 0x3C);
    *(f32*)(out + 0x38) = *(f32*)(p + 0x40);
}
