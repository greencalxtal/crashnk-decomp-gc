// Dolphin SDK CARD: file create, seek and the block read/write chains, .text 0x8018AA38..0x8018B3D8.
// Equivalent: written from the retail asm. Neighbouring callees keep their
// symbols.txt names (fn_8018A64C = __CARDAccess, fn_8018AF40 = the read callback,
// fn_8018B1B8 = the write callback, fn_8018B328 = the erase callback).
#include <dolphin/card.h>
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <string.h>

#include <dolphin/CARDPriv.h>

// Retail calls the CARD functions of this range as real calls: keep them out-of-line.
#pragma dont_inline on

extern "C" {

s32 __CARDGetControlBlock(s32 chan, CARDControl** pcard);
s32 __CARDPutControlBlock(CARDControl* card, s32 result);
s32 __CARDAllocBlock(s32 chan, u32 howmany, CARDCallback callback);
s32 __CARDEraseSector(s32 chan, u32 addr, CARDCallback callback);
s32 __CARDUpdateDir(s32 chan, CARDCallback callback);
s32 __CARDRead(s32 chan, u32 addr, u32 length, void* buffer, CARDCallback callback);
s32 __CARDWrite(s32 chan, u32 addr, u32 length, void* buffer, CARDCallback callback);
long long __div2i(long long a, long long b);
s32 __CARDCompareFileName(CARDDir* ent, const char* fileName);
s32 fn_8018A64C(CARDControl* card, CARDDir* ent);
s32 __CARDIsPublic(CARDDir* ent);

void fn_8018B328(s32 chan, s32 result);
void fn_8018B1B8(s32 chan, s32 result);
void fn_8018AF40(s32 chan, s32 result);

static void CreateCallbackFat(s32 chan, s32 result) {
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback = card->apiCallback;
    CARDDir* ent;

    card->apiCallback = NULL;
    if (result >= 0) {
        ent = __CARDGetDirBlock(card) + card->freeNo;
        memcpy(ent->gameName, card->diskID->gameName, 4);
        memcpy(ent->company, card->diskID->company, 2);
        ent->bannerFormat = 0;
        ent->permission = CARD_ATTR_PUBLIC;
        ent->copyTimes = 0;
        ent->iconAddr = -1;
        ent->iconFormat = 0;
        ent->iconSpeed = 1; // retail: (iconSpeed & ~3) | 1 with iconSpeed just cleared
        ent->commentAddr = -1;
        ent->startBlock = card->startBlock;
        card->fileInfo->offset = 0;
        card->fileInfo->iBlock = ent->startBlock;
        ent->time = (u32)__div2i(OSGetTime(), OS_TIMER_CLOCK);
        result = __CARDUpdateDir(chan, callback);
        if (result >= 0) {
            return;
        }
    }
    __CARDPutControlBlock(card, result);
    if (callback) {
        callback(chan, result);
    }
}

s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo, CARDCallback callback) {
    CARDControl* card;
    CARDDir* dir;
    CARDDir* ent;
    u16 freeNo = 0xffff;
    s32 result;
    s32 i;
    u16* fat;

    if (strlen(fileName) > CARD_FILENAME_MAX) {
        return CARD_RESULT_NAMETOOLONG;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    // retail returns here without putting the control block back
    if (size == 0 || size % card->sectorSize != 0) {
        return CARD_RESULT_FATAL_ERROR;
    }
    dir = __CARDGetDirBlock(card);
    ent = dir;
    for (i = 0; i < CARD_MAX_FILE; i++, ent++) {
        if (ent->gameName[0] == 0xff) {
            if (freeNo == 0xffff) {
                freeNo = i;
            }
        } else if (memcmp(ent->gameName, card->diskID->gameName, 4) == 0 &&
                   memcmp(ent->company, card->diskID->company, 2) == 0 &&
                   __CARDCompareFileName(ent, fileName)) {
            return __CARDPutControlBlock(card, CARD_RESULT_EXIST);
        }
    }
    if (freeNo == 0xffff) {
        return __CARDPutControlBlock(card, CARD_RESULT_NOENT);
    }
    fat = __CARDGetFatBlock(card);
    if ((u32)card->sectorSize * fat[CARD_FAT_FREEBLOCKS] < size) {
        return __CARDPutControlBlock(card, CARD_RESULT_INSSPACE);
    }
    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    ent = dir + freeNo;
    card->freeNo = freeNo;
    ent->length = size / card->sectorSize;
    strncpy((char*)ent->fileName, fileName, CARD_FILENAME_MAX);
    card->fileInfo = fileInfo;
    fileInfo->chan = chan;
    fileInfo->fileNo = freeNo;
    result = __CARDAllocBlock(chan, size / card->sectorSize, CreateCallbackFat);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }
    return result;
}

s32 __CARDSeek(CARDFileInfo* fileInfo, s32 length, s32 offset, CARDControl** pcard) {
    CARDControl* card;
    CARDDir* ent;
    u16* fat;
    s32 sectorSize;
    s32 result;

    result = __CARDGetControlBlock(fileInfo->chan, &card);
    if (result < 0) {
        return result;
    }
    if (!CARDIsValidBlockNo(card, fileInfo->iBlock) ||
        (s32)card->cBlock * card->sectorSize <= fileInfo->offset) {
        return __CARDPutControlBlock(card, CARD_RESULT_FATAL_ERROR);
    }
    ent = __CARDGetDirBlock(card) + fileInfo->fileNo;
    if ((s32)ent->length * card->sectorSize <= offset ||
        (s32)ent->length * card->sectorSize < offset + length) {
        return __CARDPutControlBlock(card, CARD_RESULT_LIMIT);
    }
    card->fileInfo = fileInfo;
    fileInfo->length = length;
    if (offset < fileInfo->offset) {
        fileInfo->offset = 0;
        fileInfo->iBlock = ent->startBlock;
        if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
            return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
        }
    }
    fat = __CARDGetFatBlock(card);
    sectorSize = card->sectorSize;
    while ((u32)fileInfo->offset < (u32)(offset & ~(sectorSize - 1))) {
        fileInfo->offset += sectorSize;
        fileInfo->iBlock = fat[fileInfo->iBlock];
        if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
            return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
        }
    }
    fileInfo->offset = offset;
    *pcard = card;
    return CARD_RESULT_READY;
}

void fn_8018AF40(s32 chan, s32 result) { // read chain callback
    CARDControl* card = &__CARDBlock[chan];
    CARDFileInfo* fileInfo;
    CARDCallback callback;
    s32 sectorSize;
    s32 skip;

    if (result >= 0) {
        fileInfo = card->fileInfo;
        if (fileInfo->length < 0) {
            result = CARD_RESULT_CANCELED;
        } else {
            sectorSize = card->sectorSize;
            skip = ((fileInfo->offset + sectorSize) & ~(sectorSize - 1)) - fileInfo->offset;
            fileInfo->length -= skip;
            if (fileInfo->length > 0) {
                u16* fat = __CARDGetFatBlock(card);
                fileInfo->offset += skip;
                fileInfo->iBlock = fat[fileInfo->iBlock];
                if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
                    result = CARD_RESULT_BROKEN;
                } else {
                    s32 size = fileInfo->length < sectorSize ? fileInfo->length : sectorSize;
                    result = __CARDRead(chan, sectorSize * fileInfo->iBlock, size, card->workArea, fn_8018AF40);
                    if (result >= 0) {
                        return;
                    }
                }
            }
        }
    }
    callback = card->apiCallback;
    card->apiCallback = NULL;
    __CARDPutControlBlock(card, result);
    callback(chan, result);
}

s32 fn_8018B070(CARDFileInfo* fileInfo, void* buf, s32 length, s32 offset, CARDCallback callback) { // CARDRead
    CARDControl* card;
    CARDDir* ent;
    s32 result;
    s32 sectorSize;
    s32 addr;
    s32 size;

    if ((offset & (CARD_SEG_SIZE - 1)) != 0 || (length & (CARD_SEG_SIZE - 1)) != 0) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = __CARDSeek(fileInfo, length, offset, &card);
    if (result < 0) {
        return result;
    }
    ent = __CARDGetDirBlock(card) + fileInfo->fileNo;
    result = fn_8018A64C(card, ent);
    if (result == CARD_RESULT_NOPERM) {
        result = __CARDIsPublic(ent);
    }
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }
    DCInvalidateRange(buf, length);
    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    sectorSize = card->sectorSize;
    addr = fileInfo->offset & (sectorSize - 1);
    size = sectorSize - addr;
    if (length < size) {
        size = length;
    }
    result = __CARDRead(fileInfo->chan, addr + sectorSize * fileInfo->iBlock, size, buf, fn_8018AF40);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

void fn_8018B1B8(s32 chan, s32 result) { // write chain callback
    CARDControl* card = &__CARDBlock[chan];
    CARDFileInfo* fileInfo;
    CARDDir* ent;
    CARDCallback callback;

    if (result >= 0) {
        fileInfo = card->fileInfo;
        if (fileInfo->length < 0) {
            result = CARD_RESULT_CANCELED;
        } else {
            fileInfo->length -= card->sectorSize;
            if (fileInfo->length > 0) {
                u16* fat = __CARDGetFatBlock(card);
                fileInfo->offset += card->sectorSize;
                fileInfo->iBlock = fat[fileInfo->iBlock];
                if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
                    result = CARD_RESULT_BROKEN;
                } else {
                    result = __CARDEraseSector(chan, card->sectorSize * fileInfo->iBlock, fn_8018B328);
                    if (result >= 0) {
                        return;
                    }
                }
            } else {
                ent = __CARDGetDirBlock(card) + fileInfo->fileNo;
                ent->time = (u32)__div2i(OSGetTime(), OS_TIMER_CLOCK);
                callback = card->apiCallback;
                card->apiCallback = NULL;
                result = __CARDUpdateDir(chan, callback);
                if (result >= 0) {
                    return;
                }
            }
        }
    }
    callback = card->apiCallback;
    card->apiCallback = NULL;
    __CARDPutControlBlock(card, result);
    callback(chan, result);
}

void fn_8018B328(s32 chan, s32 result) { // erase callback of the write chain
    CARDControl* card = &__CARDBlock[chan];
    CARDCallback callback;

    if (result >= 0) {
        CARDFileInfo* fileInfo = card->fileInfo;
        result = __CARDWrite(chan, card->sectorSize * fileInfo->iBlock, card->sectorSize, card->workArea,
                             fn_8018B1B8);
        if (result >= 0) {
            return;
        }
    }
    callback = card->apiCallback;
    card->apiCallback = NULL;
    __CARDPutControlBlock(card, result);
    callback(chan, result);
}

} // extern "C"
