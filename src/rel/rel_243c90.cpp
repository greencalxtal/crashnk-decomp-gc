// REL unit .text 0x243C90..0x243E54: Deactivator parse.
// Reads COLLECTION (fn_1_253268 rigid check into +0xF4),
// ENERGY/PERIOD floats, SAMPLES int via fn_1_255F44 and
// END_ACTION. Arguments checked against the retail
// registers.

typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_1813C[];
extern char lbl_1_rodata_18148[];
extern char lbl_1_rodata_1815C[];
extern char lbl_1_rodata_18194[];
extern char lbl_1_rodata_1819C[];
extern char lbl_1_rodata_181A4[];
extern char lbl_1_rodata_181AC[];

extern "C" {
void fn_1_243C90(void* arg0, void* arg1);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_252930(void* out, const char* str, int n);
void fn_1_25585C(void* a, void* b);
void fn_1_2528AC(void* str, int n);
void* fn_1_253268(void* a, void* b);
s32 fn_1_239428(void* a, void* b);
void fn_1_2417DC(void* msg);
void fn_1_255EA8(void* a, f32* out);
void fn_1_255F44(void* a, s32* out);
}

extern "C" void fn_1_243C90(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_1813C, 0);
    fn_1_25585C(arg1, buf44);
    fn_1_2528AC(buf44, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    void* coll = fn_1_253268(*(void**)(arg0 + 0xF0), arg0 + 0x18);
    if (coll == 0) {
        *(void**)(arg0 + 0xF4) = 0;
    } else {
        void* slotRes =
            ((void* (**)(void*))*(void**)coll)[0x1C / 4](coll);
        if (fn_1_239428(lbl_1_rodata_18148, slotRes) != 0) {
            *(void**)(arg0 + 0xF4) = 0;
        } else {
            *(void**)(arg0 + 0xF4) = coll;
        }
    }
    if (*(void**)(arg0 + 0xF4) == 0) {
        fn_1_2417DC(lbl_1_rodata_1815C);
    }
    u32 buf38[3];
    fn_1_252930(buf38, lbl_1_rodata_18194, 0);
    fn_1_25585C(arg1, buf38);
    fn_1_2528AC(buf38, -1);
    f32 energy;
    fn_1_255EA8(arg1, &energy);
    u32 buf2C[3];
    fn_1_252930(buf2C, lbl_1_rodata_1819C, 0);
    fn_1_25585C(arg1, buf2C);
    fn_1_2528AC(buf2C, -1);
    f32 period;
    fn_1_255EA8(arg1, &period);
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_181A4, 0);
    fn_1_25585C(arg1, buf20);
    fn_1_2528AC(buf20, -1);
    s32 samples;
    fn_1_255F44(arg1, &samples);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_181AC, 0);
    fn_1_25585C(arg1, buf14);
    fn_1_2528AC(buf14, -1);
}
