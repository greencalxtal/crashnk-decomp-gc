// runtime unit .text 0x8000FDF0-0x8001007C
// MetroTRK context and state: TRKRestoreExtended1Block (SPR, segment and BAT
// restore), fn_8000FFA8, TRK_main, TRKLoadContext (register load and jump into
// TRKInterruptHandler). The two restores have no C form (they load every GPR and
// write SPRs and segment registers), so they stay `asm` as in the library.
// The retail code after each unconditional `b` in TRKRestoreExtended1Block
// (the DMA/HID/PMC/MMCR path and the decrementer path) is unreachable and not
// emitted. gTRKCPUState and gTRKRestoreFlags are shared with the interrupt
// handler, so they keep their retail names and addresses.
#include "types.h"

extern "C" {

u8 gTRKCPUState[0x430];
u8 gTRKSaveState[0x94];
u8 lbl_80230644[0x14];
u8 lbl_80230658[8];
u8 gTRKRestoreFlags[9] = {0};
// .data words at their symbols.txt addresses; gTRKExceptionStatus is referenced
// from the REL link by its address-suffixed name.
u8 pad_801EEB11[3] = {0};
u32 gTRKExceptionStatus_801EEB14[4] = {0, 0, 0, 1};
u8 lbl_801EEB24[0x14] = {0};
static int TRK_mainError_80230660;

int TRKInitializeNub(void);
void TRKNubWelcome(void);
void TRKNubMainLoop(void);
int TRKTerminateNub(void);
void TRKInterruptHandler(void);

// clang-format off
// Restores the SPRs, segment registers and BATs from gTRKCPUState, then
// the timebase if the flag byte was set, and returns to the caller of the handler.
asm void TRKRestoreExtended1Block(void)
{
    nofralloc
    lis     r2, gTRKCPUState@h
    ori     r2, r2, gTRKCPUState@l
    lis     r5, gTRKRestoreFlags@h
    ori     r5, r5, gTRKRestoreFlags@l
    lbz     r3, 0x0(r5)
    lbz     r6, 0x1(r5)
    li      r0, 0x0
    stb     r0, 0x0(r5)
    stb     r0, 0x1(r5)
    cmpwi   r3, 0x0
    beq     restore_no_tb
    lwz     r24, 0x1e8(r2)
    lwz     r25, 0x1ec(r2)
    mtspr   284, r24            // TBL
    mtspr   285, r25            // TBU
restore_no_tb:
    lmw     r20, 0x2fc(r2)
    mtspr   912, r20            // GQR0
    mtspr   913, r21            // GQR1
    mtspr   914, r22            // GQR2
    mtspr   915, r23            // GQR3
    mtspr   916, r24            // GQR4
    mtspr   917, r25            // GQR5
    mtspr   918, r26            // GQR6
    mtspr   919, r27            // GQR7
    mtspr   920, r28            // HID2
    mtspr   922, r30            // DMA_U
    mtspr   923, r31            // DMA_L
    lmw     r19, 0x284(r2)
    mtspr   1013, r19           // DABR
    mtspr   953, r20            // PMC1
    mtspr   954, r21            // PMC2
    mtspr   957, r22            // PMC3
    mtspr   958, r23            // PMC4
    mtspr   955, r24            // SIA
    mtspr   952, r25            // MMCR0
    mtspr   956, r26            // MMCR1
    mtspr   1020, r27           // THRM1
    mtspr   1021, r28           // THRM2
    mtspr   1022, r29           // THRM3
    mtspr   1019, r30           // ICTC
    mtspr   1017, r31           // L2CR
    lmw     r16, 0x1a8(r2)
    mtsr    0, r16
    mtsr    1, r17
    mtsr    2, r18
    mtsr    3, r19
    mtsr    4, r20
    mtsr    5, r21
    mtsr    6, r22
    mtsr    7, r23
    mtsr    8, r24
    mtsr    9, r25
    mtsr    10, r26
    mtsr    11, r27
    mtsr    12, r28
    mtsr    13, r29
    mtsr    14, r30
    mtsr    15, r31
    lmw     r12, 0x1f0(r2)
    mtspr   1008, r12           // HID0
    mtspr   1009, r13           // HID1
    mtspr   27, r14             // SRR1
    mtspr   287, r15            // PVR
    mtspr   528, r16            // IBAT0U
    mtspr   529, r17            // IBAT0L
    mtspr   530, r18            // IBAT1U
    mtspr   531, r19            // IBAT1L
    mtspr   532, r20            // IBAT2U
    mtspr   533, r21            // IBAT2L
    mtspr   534, r22            // IBAT3U
    mtspr   535, r23            // IBAT3L
    mtspr   536, r24            // DBAT0U
    mtspr   537, r25            // DBAT0L
    mtspr   538, r26            // DBAT1U
    mtspr   539, r27            // DBAT1L
    mtspr   540, r28            // DBAT2U
    mtspr   541, r29            // DBAT2L
    mtspr   542, r30            // DBAT3U
    mtspr   543, r31            // DBAT3L
    lmw     r22, 0x25c(r2)
    mtspr   25, r22             // SDR1
    mtspr   19, r23             // DAR
    mtspr   18, r24             // DSISR
    mtspr   272, r25            // SPRG0
    mtspr   273, r26            // SPRG1
    mtspr   274, r27            // SPRG2
    mtspr   275, r28            // SPRG3
    mtspr   1010, r30           // IABR
    mtspr   282, r31            // EAR
    blr
}

// Restores the GPRs, CR, LR, CTR, XER and MSR from the context at r3, then
// tail-jumps into TRKInterruptHandler with r3 = r4 (the value argument).
// shortcut: no C form for a context load that never returns to the caller.
asm void TRKLoadContext(register void* ctx, register u32 value)
{
    nofralloc
    lwz     r0, 0x0(r3)
    lwz     r1, 0x4(r3)
    lwz     r2, 0x8(r3)
    lhz     r5, 0x1a2(r3)
    rlwinm. r6, r5, 0, 30, 30
    beq     load_ctx_full
    rlwinm  r5, r5, 0, 31, 29
    sth     r5, 0x1a2(r3)
    lmw     r5, 0x14(r3)
    b       load_ctx_common
load_ctx_full:
    lmw     r13, 0x34(r3)
load_ctx_common:
    mr      r31, r3
    mr      r3, r4
    lwz     r4, 0x80(r31)
    mtcrf   255, r4
    lwz     r4, 0x84(r31)
    mtlr    r4
    lwz     r4, 0x88(r31)
    mtctr   r4
    lwz     r4, 0x8c(r31)
    mtxer   r4
    mfmsr   r4
    rlwinm  r4, r4, 0, 17, 15
    rlwinm  r4, r4, 0, 31, 29
    mtmsr   r4
    mtspr   273, r2             // SPRG1
    lwz     r4, 0xc(r31)
    mtspr   274, r4             // SPRG2
    lwz     r4, 0x10(r31)
    mtspr   275, r4             // SPRG3
    lwz     r2, 0x198(r31)
    lwz     r4, 0x19c(r31)
    lwz     r31, 0x7c(r31)
    b       TRKInterruptHandler
}
// clang-format on

int fn_8000FFA8(void)
{
    return 0x54;
}

void TRK_main(void)
{
    TRK_mainError_80230660 = TRKInitializeNub();
    if (TRK_mainError_80230660 == 0) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }
    TRK_mainError_80230660 = TRKTerminateNub();
}

} // extern "C"
