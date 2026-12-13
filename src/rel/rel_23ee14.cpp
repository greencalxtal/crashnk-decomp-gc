// REL unit .text 0x23EE14..0x23F1B8: fn_1_23EE14 is the
// frame pump: resolves the two frame buffers through
// fn_80056688(var27, "_frameBufferN") gated by
// fn_8005A5AC(x, global), fills them with 0x80 halfwords,
// computes the crop offsets from lbl_8022C544's u16
// width/height, then loops VIWaitForRetrace + slot 0x4C +
// fn_801DE9E8/mwPlyFxCnvFrmYUV422 conversion until slot
// 0x20 reports state 3 (or the +0x18B4 byte is set), with
// the +0x18B0 callback pumped per frame; fn_1_23F14C sets
// the audio channel when the singleton is present or in
// state 2. Arguments checked against the retail registers.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

extern void* lbl_1_bss_4604;
extern void** lbl_1_bss_65944;
extern char lbl_8022C544[];
extern s32 lbl_80233930;
extern s32 lbl_8023A728;
extern char lbl_1_data_3476C[];
extern char lbl_1_data_3477C[];

struct RefObj {
    void** vt;
    u32 refs;
};

struct FrameInfo {
    void* buf;
    s32 mode;
};

extern "C" {
s32 fn_1_23EE14(void* arg0);
void fn_1_23F14C(void* arg0);
void fn_1_10598(void** out, void* boot, void* info);
void* fn_80056688(void* meta, void* name);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(void* p);
void fn_801DE9E8(void* arg, FrameInfo* out);
void mwPlyFxSetOutBufSize(void* arg, s32 a, s32 b);
void mwPlyFxCnvFrmYUV422(void* arg, FrameInfo* frame, void* buf);
void mwPlyRelCurFrm(void* arg);
void mwPlySetAudioCh(void* arg, s32 ch);
void VIWaitForRetrace();
void VIFlush();
void VISetBlack(int black);
void VISetNextFrameBuffer(void* buf);
void DCFlushRangeNoSync(void* buf, s32 size);
void fn_801A5CCC();
}

static inline void releaseRef(RefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}
static inline void* gateObj(void* obj, void* metaVal) {
    if (obj != 0 && fn_8005A5AC(obj, metaVal) != 0) {
        return obj;
    }
    return 0;
}

extern "C" s32 fn_1_23EE14(void* arg0_) {
    char* arg0 = (char*)arg0_;
    s32 var_r31 = 0;
    u8 var_r30 = 1;
    RefObj* sp8;
    fn_1_10598((void**)&sp8, lbl_1_bss_4604, lbl_8022C544);
    void* var_r27 = ((void* (**)(void*))*(void**)sp8)[0x8C / 4](sp8);
    var_r27 = gateObj(var_r27, (void*)(s32)lbl_8023A728);
    releaseRef(sp8);
    ((void (**)(void*))*(void**)var_r27)[0x4C / 4](var_r27);
    void* fb0 = gateObj(fn_80056688(var_r27, lbl_1_data_3476C),
                        (void*)(s32)lbl_80233930);
    char* temp_r26 = (char*)var_r27 + *(s32*)((char*)fb0 + 8);
    ((void (**)(void*))*(void**)var_r27)[0x4C / 4](var_r27);
    void* fb1 = gateObj(fn_80056688(var_r27, lbl_1_data_3477C),
                        (void*)(s32)lbl_80233930);
    char* temp_r25 = (char*)var_r27 + *(s32*)((char*)fb1 + 8);
    u32 temp_r4 = (u32)((( *(u16*)(lbl_8022C544 + 4) + 0xF) & 0xFFF0) *
                        *(u16*)(lbl_8022C544 + 8)) & 0x7FFFFFFF;
    if ((s32)temp_r4 > 0) {
        u32 ctr = temp_r4;
        s32 idx = 0;
        do {
            *(s16*)(temp_r26 + idx) = (s16)0x80;
            *(s16*)(temp_r25 + idx) = (s16)0x80;
            idx += 2;
            ctr--;
        } while (ctr != 0);
    }
    s32 var_r6 = *(s32*)(arg0 + 0x94);
    s32 temp_r7 = *(s16*)(lbl_8022C544 + 8) - var_r6;
    s32 var_r5;
    if ((f32)temp_r7 == 0.0f) {
        var_r6 = *(s16*)(lbl_8022C544 + 8);
        var_r5 = 0;
    } else {
        var_r5 = temp_r7 / 2;
    }
    s32 temp_r4_2 = *(s32*)(arg0 + 0x90) * var_r6;
    s32 offset24 = *(s16*)(lbl_8022C544 + 4) * var_r5 * 2;
    ((void (**)(void*))((char*)*(void**)(arg0 + 4)))[0x4C / 4](arg0_);
    s32 flushSize = temp_r4_2 * 2;
    for (;;) {
        VIWaitForRetrace();
        fn_801A5CCC();
        ((void (**)(void*))((char*)*(void**)(arg0 + 4)))[0x4C / 4](arg0_);
        FrameInfo frame;
        fn_801DE9E8(*lbl_1_bss_65944, &frame);
        if (frame.buf != 0) {
            if (var_r30 != 0) {
                VISetBlack(0);
                var_r30 = 0;
            }
            char* var_r23;
            if (var_r31 & 1) {
                var_r23 = temp_r25;
            } else {
                var_r23 = temp_r26;
            }
            var_r31++;
            mwPlyFxSetOutBufSize(*lbl_1_bss_65944, *(s32*)(arg0 + 0x90),
                                 *(s32*)(arg0 + 0x94));
            char* dst22 = var_r23 + offset24;
            mwPlyFxCnvFrmYUV422(*lbl_1_bss_65944, &frame, dst22);
            mwPlyRelCurFrm(*lbl_1_bss_65944);
            VISetNextFrameBuffer(var_r23);
            DCFlushRangeNoSync(dst22, flushSize);
            VIFlush();
        }
        void* singleObj = *(void**)*lbl_1_bss_65944;
        s32 state = ((s32 (**)(void*, void*))*(void**)singleObj)[0x20 / 4](
            *lbl_1_bss_65944, singleObj);
        if (state == 3) {
            break;
        }
        if (*(u8*)(arg0 + 0x18B4) != 0) {
            break;
        }
        void* cb = *(void**)(arg0 + 0x18B0);
        if (cb != 0) {
            ((void (*)(s32, void*))cb)(var_r31, *(void**)(arg0 + 0x18AC));
        }
    }
    VIWaitForRetrace();
    return 1;
}

extern "C" void fn_1_23F14C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    void* single = *lbl_1_bss_65944;
    if (single != 0 ||
        ((s32 (**)(void*, void*))*(void**)single)[0x20 / 4](
            single, *(void**)single) == 2) {
        mwPlySetAudioCh(*lbl_1_bss_65944, *(s32*)(arg0 + 0x18B8) + 1);
    }
}
