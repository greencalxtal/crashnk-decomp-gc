// runtime unit .text 0x8000FC38-0x8000FDF0
// MetroTRK: hand-written assembly in the original, it only reads special registers.
extern "C" {
extern unsigned char gTRKCPUState[];
}

extern "C" asm void TRKSaveExtended1Block(void)
{
    nofralloc
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mfsr r16, 0
    mfsr r17, 1
    mfsr r18, 2
    mfsr r19, 3
    mfsr r20, 4
    mfsr r21, 5
    mfsr r22, 6
    mfsr r23, 7
    mfsr r24, 8
    mfsr r25, 9
    mfsr r26, 10
    mfsr r27, 11
    mfsr r28, 12
    mfsr r29, 13
    mfsr r30, 14
    mfsr r31, 15
    stmw r16, 0x1a8(r2)
    mftb r10, 268
    mftb r11, 269
    mfspr r12, 1008 // HID0
    mfspr r13, 1009 // HID1
    mfsrr1 r14
    mfspr r15, 287 // PVR
    mfibatu r16, 0
    mfibatl r17, 0
    mfibatu r18, 1
    mfibatl r19, 1
    mfibatu r20, 2
    mfibatl r21, 2
    mfibatu r22, 3
    mfibatl r23, 3
    mfdbatu r24, 0
    mfdbatl r25, 0
    mfdbatu r26, 1
    mfdbatl r27, 1
    mfdbatu r28, 2
    mfdbatl r29, 2
    mfdbatu r30, 3
    mfdbatl r31, 3
    stmw r10, 0x1e8(r2)
    mfsdr1 r22
    mfdar r23
    mfdsisr r24
    mfsprg r25, 0
    mfsprg r26, 1
    mfsprg r27, 2
    mfsprg r28, 3
    li r29, 0x0
    mfspr r30, 1010 // IABR
    mfear r31
    stmw r22, 0x25c(r2)
    mfspr r20, 912 // GQR0
    mfspr r21, 913 // GQR1
    mfspr r22, 914 // GQR2
    mfspr r23, 915 // GQR3
    mfspr r24, 916 // GQR4
    mfspr r25, 917 // GQR5
    mfspr r26, 918 // GQR6
    mfspr r27, 919 // GQR7
    mfspr r28, 920 // HID2
    mfspr r29, 921 // WPAR
    mfspr r30, 922 // DMA_U
    mfspr r31, 923 // DMA_L
    stmw r20, 0x2fc(r2)
    b end
    mfspr r16, 928
    mfspr r17, 935
    mfspr r18, 936 // UMMCR0
    mfspr r19, 937 // UPMC1
    mfspr r20, 938 // UPMC2
    mfspr r21, 939 // USIA
    mfspr r22, 940 // UMMCR1
    mfspr r23, 941 // UPMC3
    mfspr r24, 942 // UPMC4
    mfspr r25, 943 // USDA
    mfspr r26, 944
    mfspr r27, 951
    mfspr r28, 959 // SDA
    mfspr r29, 1014
    mfspr r30, 1015
    mfspr r31, 1023
    stmw r16, 0x2b8(r2)
end:
    mfspr r19, 1013 // DABR
    mfspr r20, 953 // PMC1
    mfspr r21, 954 // PMC2
    mfspr r22, 957 // PMC3
    mfspr r23, 958 // PMC4
    mfspr r24, 955 // SIA
    mfspr r25, 952 // MMCR0
    mfspr r26, 956 // MMCR1
    mfspr r27, 1020 // THRM1
    mfspr r28, 1021 // THRM2
    mfspr r29, 1022 // THRM3
    mfspr r30, 1019 // ICTC
    mfspr r31, 1017 // L2CR
    stmw r19, 0x284(r2)
    blr
    mfspr r25, 976
    mfspr r26, 977
    mfspr r27, 978
    mfspr r28, 979
    mfspr r29, 980
    mfspr r30, 981
    mfspr r31, 982
    stmw r25, 0x240(r2)
    mfdec r31
    stw r31, 0x278(r2)
    blr
}
