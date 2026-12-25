// runtime unit .text 0x8000DD80-0x8000E128
// MetroTRK: notification request, cache flush, fill, MSR access, interrupt entry.
// The cache, MSR and interrupt routines cannot be written in C (MW `asm`, as in
// the retail SDK).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct TRKBuffer {
    u32 mutex;
    u32 inUse;
    u32 length;
    u32 position;
    u8 data[0x880];
};

extern "C" {
int fn_8000A618(int* id, TRKBuffer** out);  // get free buffer
void fn_8000A588(int id);                   // release buffer
int fn_8000D900(TRKBuffer* b, int* replyId, u32 minLength, int retries, int timeout);
void fn_8000E6E4(TRKBuffer* b);
void fn_8000E660(TRKBuffer* b);
void TRKUARTInterruptHandler(void);
void TRKExceptionHandler(void);
void TRKSaveExtended1Block(void);
void TRKPostInterruptEvent(void);
extern u8 gTRKState[];
extern u8 gTRKCPUState[];
extern u8 gTRKSaveState[];
extern u8 gTRKExceptionStatus_801EEB14[];
extern u8 TRK_saved_exceptionID_802300D8[];
}

static inline int Append1(TRKBuffer* b, u8 val) {
    if (b->position >= 0x880) {
        return 0x301;
    }
    b->data[b->position++] = val;
    b->length++;
    return 0;
}

// tell the host the target stopped
extern "C" int fn_8000DD80(u8 command) {
    int replyId;
    int id;
    TRKBuffer* b;
    int err;

    err = fn_8000A618(&id, &b);
    if (err == 0) {
        if (Append1(b, command) == 0) {
            if (command == 0x90) {
                fn_8000E6E4(b);
            } else {
                fn_8000E660(b);
            }
        }
        err = fn_8000D900(b, &replyId, 2, 3, 1);
        if (err == 0) {
            fn_8000A588(replyId);
        }
        fn_8000A588(id);
    }
    return err;
}

// flush the data and instruction caches over [addr, addr + length)
extern "C" asm void fn_8000DE58(register void* addr, register u32 length) {
    nofralloc
    lis r5, 0xffff
    ori r5, r5, 0xfff1
    and r5, r5, r3
    subf r3, r5, r3
    add r4, r4, r3
loop:
    dcbst r0, r5
    dcbf r0, r5
    sync
    icbi r0, r5
    addic r5, r5, 0x8
    subic. r4, r4, 0x8
    bge loop
    isync
    blr
}

// MSL __fill_mem, the .text copy (src/runtime/__mem.c)
extern "C" void fn_8000DE90(void* dest, int val, u32 count) {
    char* cdest = (char*)dest;
    u32 cval = (unsigned char)val;
    int* idest = (int*)dest;
    int r0;
    cdest--;
    if (count >= 0x20) {
        r0 = ~(int)(cdest)&3;
        if (r0) {
            count -= r0;
            do {
                *++cdest = cval;
            } while (--r0);
        }
        if (cval) {
            cval = (cval << 0x18) | (cval << 0x10) | (cval << 0x8) | cval;
        }
        r0 = count >> 5;
        idest = (int*)(cdest - 3);
        if (r0) {
            do {
                idest[1] = cval;
                --r0;
                idest[2] = cval;
                idest[3] = cval;
                idest[4] = cval;
                idest[5] = cval;
                idest[6] = cval;
                idest[7] = cval;
                *(idest += 8) = cval;
            } while (r0);
        }
        r0 = (count >> 2) & 7;
        if (r0) {
            do {
                *++idest = cval;
            } while (--r0);
        }
        cdest = (char*)idest + 3;
        count &= 3;
    }
    if (count) {
        do {
            *++cdest = cval;
        } while (--count);
    }
}

extern "C" asm u32 fn_8000DF48(void) {
    nofralloc
    mfmsr r3
    blr
}

extern "C" asm void fn_8000DF50(register u32 val) {
    nofralloc
    mtmsr r3
    blr
}

// copy n bytes, reading under srcMsr and writing under dstMsr
extern "C" asm void fn_8000DF58(register void* dst, register const void* src, register u32 n,
                                register u32 dstMsr, register u32 srcMsr) {
    nofralloc
    mfmsr r8
    li r10, 0x0
loop:
    cmpw r10, r5
    beq done
    mtmsr r7
    sync
    lbzx r9, r10, r4
    mtmsr r6
    sync
    stbx r9, r10, r3
    addi r10, r10, 0x1
    b loop
done:
    mtmsr r8
    sync
    blr
}

extern "C" asm void TRKInterruptHandler(void) {
    nofralloc
    mtsrr0 r2
    mtsrr1 r4
    mfsprg r4, 3
    mfcr r2
    mtsprg 3, r2
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0x8c(r2)
    ori r2, r2, 0x8002
    xori r2, r2, 0x8002
    sync
    mtmsr r2
    sync
    lis r2, TRK_saved_exceptionID_802300D8@h
    ori r2, r2, TRK_saved_exceptionID_802300D8@l
    sth r3, 0x0(r2)
    cmpwi r3, 0x500
    bne save
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mflr r3
    stw r3, 0x42c(r2)
    bl TRKUARTInterruptHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lwz r3, 0x42c(r2)
    mtlr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0x0(r2)
    cmpwi r2, 0x0
    beq resume
    lis r2, gTRKExceptionStatus_801EEB14@h
    ori r2, r2, gTRKExceptionStatus_801EEB14@l
    lbz r2, 0xc(r2)
    cmpwi r2, 0x1
    beq resume
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 0x1
    stb r3, 0x9c(r2)
    b save
resume:
    lis r2, gTRKSaveState@h
    ori r2, r2, gTRKSaveState@l
    lwz r3, 0x88(r2)
    mtcrf 255, r3
    lwz r3, 0xc(r2)
    lwz r2, 0x8(r2)
    rfi
save:
    lis r2, TRK_saved_exceptionID_802300D8@h
    ori r2, r2, TRK_saved_exceptionID_802300D8@l
    lhz r3, 0x0(r2)
    lis r2, gTRKExceptionStatus_801EEB14@h
    ori r2, r2, gTRKExceptionStatus_801EEB14@l
    lbz r2, 0xc(r2)
    cmpwi r2, 0x0
    bne TRKExceptionHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    stw r0, 0x0(r2)
    stw r1, 0x4(r2)
    mfsprg r0, 1
    stw r0, 0x8(r2)
    sth r3, 0x2f8(r2)
    sth r3, 0x2fa(r2)
    mfsprg r0, 2
    stw r0, 0xc(r2)
    stmw r4, 0x10(r2)
    mfsrr0 r27
    mflr r28
    mfsprg r29, 3
    mfctr r30
    mfxer r31
    stmw r27, 0x80(r2)
    bl TRKSaveExtended1Block
    lis r2, gTRKExceptionStatus_801EEB14@h
    ori r2, r2, gTRKExceptionStatus_801EEB14@l
    li r3, 0x1
    stb r3, 0xc(r2)
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0x0(r2)
    lwz r1, 0x4(r2)
    lwz r2, 0x8(r2)
    b TRKPostInterruptEvent
}
