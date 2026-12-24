// Dolphin SDK: CARD block read/write, FAT/dir block allocation and update.
// Equivalent: written from the retail asm of .text 0x80187B64..0x8018844C;
// not byte-matched. Functions keep the retail symbol names.
extern "C" {
#include <dolphin/CARDPriv.h>
}

extern "C" s32 __CARDReadSegment(s32 chan, CARDCallback callback);
extern "C" s32 __CARDWritePage(s32 chan, CARDCallback callback);
extern "C" s32 __CARDEraseSector(s32 chan, u32 addr, CARDCallback callback);
extern "C" s32 __CARDPutControlBlock(CARDControl* card, s32 result);
extern "C" void DCStoreRange(void* addr, u32 nBytes);
extern "C" void* memcpy(void*, const void*, unsigned long);

extern "C" void BlockReadCallback(s32 chan, s32 result);
extern "C" void BlockWriteCallback(s32 chan, s32 result);
extern "C" void WriteCallback(s32 chan, s32 result);
extern "C" void EraseCallback(s32 chan, s32 result);
extern "C" void fn_801881F0(s32 chan, s32 result);
extern "C" void fn_801882C0(s32 chan, s32 result);

extern "C" void BlockReadCallback(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback;

    if (result >= 0) {
        card->xferred += 512;
        card->addr += 512;
        card->buffer = (u8*)card->buffer + 512;
        if (--card->repeat > 0) {
            result = __CARDReadSegment(chan, BlockReadCallback);
            if (result >= 0) {
                return;
            }
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->xferCallback;
    if (callback) {
        card->xferCallback = 0;
        callback(chan, result);
    }
}

extern "C" s32 __CARDRead(s32 chan, u32 addr, u32 length, void* buffer, CARDCallback callback) {
    CARDControl* card = &__CARDBlock[chan];

    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }
    card->xferCallback = callback;
    card->repeat = length >> 9;
    card->addr = addr;
    card->buffer = buffer;
    return __CARDReadSegment(chan, BlockReadCallback);
}

extern "C" void BlockWriteCallback(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback;

    if (result >= 0) {
        card->xferred += 128;
        card->addr += 128;
        card->buffer = (u8*)card->buffer + 128;
        if (--card->repeat > 0) {
            result = __CARDWritePage(chan, BlockWriteCallback);
            if (result >= 0) {
                return;
            }
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->xferCallback;
    if (callback) {
        card->xferCallback = 0;
        callback(chan, result);
    }
}

extern "C" s32 __CARDWrite(s32 chan, u32 addr, u32 length, void* buffer, CARDCallback callback) {
    CARDControl* card = &__CARDBlock[chan];

    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }
    card->xferCallback = callback;
    card->repeat = length >> 7;
    card->addr = addr;
    card->buffer = buffer;
    return __CARDWritePage(chan, BlockWriteCallback);
}

extern "C" u16* __CARDGetFatBlock(CARDControl* card) {
    return card->currentFat;
}

extern "C" void WriteCallback(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback;

    if (result >= 0) {
        // Ping-pong the FAT between the two work-area slots.
        u8* base = (u8*)card->workArea;
        u8* a = base + 0x6000;
        u8* b = base + 0x8000;
        if ((u8*)card->currentFat == a) {
            card->currentFat = (u16*)b;
            memcpy(b, a, 0x2000);
        } else {
            card->currentFat = (u16*)a;
            memcpy(a, b, 0x2000);
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}

extern "C" void EraseCallback(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback;

    if (result >= 0) {
        u32 off = (u8*)card->currentFat - (u8*)card->workArea;
        result = __CARDWrite(chan, (u32)card->sectorSize * (off >> 13), 0x2000, card->currentFat,
                             WriteCallback);
        if (result >= 0) {
            return;
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}

extern "C" s32 __CARDAllocBlock(s32 chan, u32 howmany, CARDCallback callback) {
    CARDControl* card = &__CARDBlock[chan];
    u16* fat;
    u16 startBlock = 0xffff;
    u16 block;
    u16 prev = 0;
    u32 i = 0;

    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }
    fat = card->currentFat;
    if ((u32)fat[3] < howmany) {
        return CARD_RESULT_INSSPACE;
    }
    fat[3] = (u16)(fat[3] - howmany);
    block = fat[4];

    while (howmany != 0) {
        i++;
        if ((s32)card->cBlock - 5 < (s32)(u16)i) {
            return CARD_RESULT_BROKEN;
        }
        block++;
        if (block < 5 || block >= card->cBlock) {
            block = 5;
        }
        if (fat[block] == 0) {
            if (startBlock == 0xffff) {
                startBlock = block;
            } else {
                fat[prev] = block;
            }
            fat[block] = 0xffff;
            prev = block;
            howmany--;
        }
    }

    fat[4] = block;
    card->startBlock = startBlock;
    return __CARDUpdateFatBlock(chan, fat, callback);
}

extern "C" s32 __CARDFreeBlock(s32 chan, u16 startBlock, CARDCallback callback) {
    CARDControl* card = &__CARDBlock[chan];
    u16* fat;
    u16 next;

    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }
    fat = card->currentFat;
    while (startBlock != 0xffff) {
        if (startBlock < 5 || startBlock >= card->cBlock) {
            return CARD_RESULT_BROKEN;
        }
        next = fat[startBlock];
        fat[startBlock] = 0;
        fat[3]++;
        startBlock = next;
    }
    return __CARDUpdateFatBlock(chan, fat, callback);
}

extern "C" s32 __CARDUpdateFatBlock(s32 chan, u16* fat, CARDCallback callback) {
    CARDControl* card = &__CARDBlock[chan];
    u32 off;

    fat[CARD_FAT_CHECKCODE]++;
    __CARDCheckSum(&fat[CARD_FAT_CHECKCODE], 0x1ffc, &fat[0], &fat[1]);
    DCStoreRange(fat, 0x2000);
    card->eraseCallback = callback;
    off = (u8*)fat - (u8*)card->workArea;
    return __CARDEraseSector(chan, (u32)card->sectorSize * (off >> 13), EraseCallback);
}

extern "C" CARDDir* __CARDGetDirBlock(CARDControl* card) {
    return card->currentDir;
}

extern "C" void fn_801881F0(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback;

    if (result >= 0) {
        // Ping-pong the directory between the two work-area slots.
        u8* base = (u8*)card->workArea;
        u8* a = base + 0x2000;
        u8* b = base + 0x4000;
        if ((u8*)card->currentDir == a) {
            card->currentDir = (CARDDir*)b;
            memcpy(b, a, 0x2000);
        } else {
            card->currentDir = (CARDDir*)a;
            memcpy(a, b, 0x2000);
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}

extern "C" void fn_801882C0(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback;

    if (result >= 0) {
        u32 off = (u8*)card->currentDir - (u8*)card->workArea;
        result = __CARDWrite(chan, (u32)card->sectorSize * (off >> 13), 0x2000, card->currentDir,
                             fn_801881F0);
        if (result >= 0) {
            return;
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}

extern "C" s32 __CARDUpdateDir(s32 chan, CARDCallback callback) {
    CARDControl* card = &__CARDBlock[chan];
    CARDDir* dir;
    CARDDirCheck* check;
    u32 off;

    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }
    dir = card->currentDir;
    check = __CARDGetDirCheck(dir);
    check->checkCode++;
    __CARDCheckSum(dir, 0x1ffc, &check->checkSum, &check->checkSumInv);
    DCStoreRange(dir, 0x2000);
    card->eraseCallback = callback;
    off = (u8*)dir - (u8*)card->workArea;
    return __CARDEraseSector(chan, (u32)card->sectorSize * (off >> 13), fn_801882C0);
}
