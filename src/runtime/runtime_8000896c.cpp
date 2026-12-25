// Second half of the CodeWarrior ExceptionPPC.cp, .text 0x8000896C..0x80009484.
// Functions are listed last-to-first (-inline auto,deferred reverses them).
// Retail names: fn_80009280 FindExceptionRecord, fn_800090C0 NextAction,
// fn_80008E78 PopStackFrame, fn_8000896C UnwindStack. The types are those of
// runtime_800080c0.cpp.

#include "PowerPC_EABI_Support/Runtime/Gecko_ExceptionPPC.h"
#include "PowerPC_EABI_Support/Runtime/NMWException.h"
#include "PowerPC_EABI_Support/Runtime/__ppc_eabi_linker.h"

typedef struct ThrowContext {
    struct {
        f64 fpr;
        f32 ps0, ps1;
    } FPR[32];             // 0x000
    s32 GPR[32];           // 0x200
    s32 CR;                // 0x280
    char* SP;              // 0x284
    char* FP;              // 0x288
    char* throwSP;         // 0x28C
    char* returnaddr;      // 0x290
    char* throwtype;       // 0x294
    void* location;        // 0x298
    void* dtor;            // 0x29C
    CatchInfo* catchinfo;  // 0x2A0
} ThrowContext;

typedef struct MWExceptionInfo {
    ExceptionTableSmall* exception_record; // 0x00
    char* current_function;                // 0x04
    char* action_pointer;                  // 0x08
    char* code_section;                    // 0x0C
    char* data_section;                    // 0x10
    char* TOC;                             // 0x14
} MWExceptionInfo;

typedef struct ActionIterator {
    MWExceptionInfo info; // 0x00
    char* current_SP;     // 0x18
    char* current_FP;     // 0x1C
    s32 current_R31;      // 0x20
} ActionIterator;

typedef struct ProcessInfo {
    __eti_init_info* exception_info;
    char* TOC;
    int active;
} ProcessInfo;

typedef struct FragmentInfo {
    ExceptionTableIndex* exception_start;
    ExceptionTableIndex* exception_end;
    char* code_start;
    char* code_end;
    char* data_start;
    char* data_end;
    char* TOC;
    int active;
} FragmentInfo;

typedef void (*DtorFunc)(void* object, s32 flags);
typedef void (*DeleteFunc)(void* object);

extern "C" {
extern ProcessInfo fragmentinfo[1];
void fn_80007528(void); // std::terminate
void fn_8000896C(ThrowContext* context, MWExceptionInfo* info, void* catcher);
exaction_type fn_800090C0(ActionIterator* iter);
void fn_80009280(char* returnaddr, MWExceptionInfo* info);
char* fn_80008E78(ThrowContext* context, MWExceptionInfo* info);
}

static inline int FindFragment(char* address, FragmentInfo* frag) {
    ProcessInfo* f = fragmentinfo;
    if (f->active) {
        __eti_init_info* eti;
        for (eti = f->exception_info; eti->code_size; eti++) {
            if (address >= (char*)eti->code_start && address < (char*)eti->code_start + eti->code_size) {
                frag->exception_start = (ExceptionTableIndex*)eti->eti_start;
                frag->exception_end = (ExceptionTableIndex*)eti->eti_end;
                frag->code_start = 0;
                frag->code_end = 0;
                frag->data_start = 0;
                frag->data_end = 0;
                frag->TOC = f->TOC;
                frag->active = f->active;
                return 1;
            }
        }
    }
    return 0;
}

// Looks up the exception table entry and action list covering returnaddr.
extern "C" void fn_80009280(char* returnaddr, MWExceptionInfo* info) {
    FragmentInfo frag;
    ExceptionTableIndex* table;
    s32 lo, hi;
    u32 address;

    info->exception_record = 0;
    info->action_pointer = 0;
    if (!FindFragment(returnaddr, &frag)) return;

    info->code_section = frag.code_start;
    info->data_section = frag.data_start;
    info->TOC = frag.TOC;
    address = returnaddr - frag.code_start;
    table = frag.exception_start;
    lo = 0;
    hi = frag.exception_end - table;

    while (lo <= hi) {
        s32 mid = (lo + hi) / 2;
        ExceptionTableIndex* p = &table[mid];
        if (address < p->functionoffset) {
            hi = mid - 1;
        } else if (address > p->functionoffset + ETI_GetFunctionSize(p->eti_field)) {
            lo = mid + 1;
        } else {
            u32 offset;
            ExceptionTableSmall* record;
            info->current_function = frag.code_start + p->functionoffset;
            info->exception_record =
                (ExceptionTableSmall*)(ETI_GetDirectStore(p->eti_field) ? (char*)&p->exceptionoffset
                                                                        : frag.data_start + p->exceptionoffset);
            record = info->exception_record;
            offset = address - p->functionoffset;
            if (ET_IsLargeTable(record->et_field)) {
                ExceptionRangeLarge* range = ((ExceptionTableLarge*)record)->ranges;
                for (; range->start != 0; range++) {
                    u32 end = range->start + range->size * 4;
                    if (range->start <= offset && end >= offset) {
                        info->action_pointer = (char*)record + range->action;
                        break;
                    }
                }
            } else {
                ExceptionRangeSmall* range = record->ranges;
                for (; range->start != 0; range++) {
                    if (range->start <= offset && range->end >= offset) {
                        info->action_pointer = (char*)record + range->action;
                        break;
                    }
                }
            }
            break;
        }
    }
}

// Steps to the next action, popping frames as each action list ends.
extern "C" exaction_type fn_800090C0(ActionIterator* iter) {
    exaction_type action;
    for (;;) {
        if (iter->info.action_pointer == 0 ||
            (((ex_branch*)iter->info.action_pointer)->action & EXACTION_ENDBIT)) {
            u16 field = iter->info.exception_record->et_field;
            char** sp = *(char***)iter->current_SP;
            if (ET_GetSavedGPRs(field)) {
                iter->current_R31 = *(s32*)((char*)sp - ET_GetSavedFPRs(field) * 8 - 4);
            }
            fn_80009280(sp[1], &iter->info);
            if (iter->info.exception_record == 0) fn_80007528();
            iter->current_SP = (char*)sp;
            iter->current_FP = ET_GetHasFramePtr(iter->info.exception_record->et_field) ? (char*)iter->current_R31
                                                                                        : iter->current_SP;
            if (iter->info.action_pointer == 0) continue;
        } else {
            switch (((ex_branch*)iter->info.action_pointer)->action) {
            case EXACTION_DESTROYLOCAL:
                iter->info.action_pointer += sizeof(ex_destroylocal);
                break;
            case EXACTION_DESTROYLOCALCOND:
                iter->info.action_pointer += sizeof(ex_destroylocalcond);
                break;
            case EXACTION_DESTROYLOCALPOINTER:
                iter->info.action_pointer += sizeof(ex_destroylocalpointer);
                break;
            case EXACTION_DESTROYLOCALARRAY:
                iter->info.action_pointer += sizeof(ex_destroylocalarray);
                break;
            case EXACTION_DESTROYBASE:
            case EXACTION_DESTROYMEMBER:
                iter->info.action_pointer += sizeof(ex_destroymember);
                break;
            case EXACTION_DESTROYMEMBERCOND:
                iter->info.action_pointer += sizeof(ex_destroymembercond);
                break;
            case EXACTION_DESTROYMEMBERARRAY:
                iter->info.action_pointer += sizeof(ex_destroymemberarray);
                break;
            case EXACTION_DELETEPOINTER:
                iter->info.action_pointer += sizeof(ex_deletepointer);
                break;
            case EXACTION_DELETEPOINTERCOND:
                iter->info.action_pointer += sizeof(ex_deletepointercond);
                break;
            case EXACTION_CATCHBLOCK:
                iter->info.action_pointer += sizeof(ex_catchblock);
                break;
            case EXACTION_CATCHBLOCK_32:
                iter->info.action_pointer += sizeof(ex_catchblock_32);
                break;
            case EXACTION_ACTIVECATCHBLOCK:
                iter->info.action_pointer += sizeof(ex_activecatchblock);
                break;
            case EXACTION_SPECIFICATION:
                iter->info.action_pointer +=
                    sizeof(ex_specification) + ((ex_specification*)iter->info.action_pointer)->specs * 4;
                break;
            default:
                fn_80007528();
                break;
            }
        }
        break;
    }
    action = ((ex_branch*)iter->info.action_pointer)->action & EXACTION_MASK;
    if (action == EXACTION_BRANCH) {
        iter->info.action_pointer =
            (char*)iter->info.exception_record + ((ex_branch*)iter->info.action_pointer)->target;
        action = ((ex_branch*)iter->info.action_pointer)->action & EXACTION_MASK;
    }
    return action;
}

// Restores the non-volatile registers of the current frame into context and
// returns the return address into the caller.
extern "C" char* fn_80008E78(ThrowContext* context, MWExceptionInfo* info) {
    u16 field = info->exception_record->et_field;
    char** callerSP = *(char***)context->SP;
    s32 ps = ET_HasElfVector(field);
    s32 count = ET_GetSavedFPRs(field);
    char* area;
    s32* gprs;
    s32 i, j;

    if (ps) {
        area = (char*)callerSP - count * 16;
    } else {
        area = (char*)callerSP - count * 8;
    }
    if (ps) {
        char* src = area;
        for (i = 32 - count; i < 32; i++, src += 16) {
            context->FPR[i].ps0 = *(f32*)(src + 8);
            context->FPR[i].ps1 = *(f32*)(src + 12);
            context->FPR[i].fpr = *(f64*)src;
        }
    } else {
        f64* src = (f64*)area;
        for (i = 32 - count; i < 32; i++) {
            context->FPR[i].fpr = *src++;
        }
    }

    j = ET_GetSavedGPRs(info->exception_record->et_field);
    gprs = (s32*)(area - j * 4);
    for (i = 32 - j; i < 32; i++) {
        context->GPR[i] = *gprs++;
    }
    context->SP = (char*)callerSP;
    return callerSP[1];
}

#define ACTION(T) ((T*)info->action_pointer)
#define LOCAL(T, offset) (*(T*)(context->FP + (offset)))

// Runs the destructors of every action up to the one at `catcher`.
extern "C" void fn_8000896C(ThrowContext* context, MWExceptionInfo* info, void* catcher) {
    for (;;) {
        exaction_type action;

        if (info->action_pointer == 0) {
            fn_80009280(fn_80008E78(context, info), info);
            if (info->exception_record == 0) fn_80007528();
            context->FP = ET_GetHasFramePtr(info->exception_record->et_field) ? (char*)context->GPR[31] : context->SP;
            continue;
        }

        action = ACTION(ex_branch)->action;
        switch (action & EXACTION_MASK) {
        case EXACTION_BRANCH:
            info->action_pointer = (char*)info->exception_record + ACTION(ex_branch)->target;
            break;
        case EXACTION_DESTROYLOCAL: {
            ex_destroylocal* a = ACTION(ex_destroylocal);
            ((DtorFunc)a->dtor)(context->FP + a->local, -1);
            info->action_pointer += sizeof(ex_destroylocal);
            break;
        }
        case EXACTION_DESTROYLOCALCOND: {
            ex_destroylocalcond* a = ACTION(ex_destroylocalcond);
            s8 cond = ex_destroylocalcond_GetRegCond(a->dlc_field) ? (s8)context->GPR[a->cond] : LOCAL(s8, a->cond);
            if (cond) ((DtorFunc)a->dtor)(context->FP + a->local, -1);
            info->action_pointer += sizeof(ex_destroylocalcond);
            break;
        }
        case EXACTION_DESTROYLOCALPOINTER: {
            ex_destroylocalpointer* a = ACTION(ex_destroylocalpointer);
            void* p = ex_destroylocalpointer_GetRegPointer(a->dlp_field) ? (void*)context->GPR[a->pointer]
                                                                         : LOCAL(void*, a->pointer);
            ((DtorFunc)a->dtor)(p, -1);
            info->action_pointer += sizeof(ex_destroylocalpointer);
            break;
        }
        case EXACTION_DESTROYLOCALARRAY: {
            ex_destroylocalarray* a = ACTION(ex_destroylocalarray);
            s32 n = a->elements;
            s32 size = a->element_size;
            char* p = context->FP + a->localarray + size * n;
            for (; n > 0; n--) {
                p -= size;
                ((DtorFunc)a->dtor)(p, -1);
            }
            info->action_pointer += sizeof(ex_destroylocalarray);
            break;
        }
        case EXACTION_DESTROYBASE: {
            ex_destroymember* a = ACTION(ex_destroymember);
            char* p = ex_destroymember_GetRegPointer(a->dm_field) ? (char*)context->GPR[a->objectptr]
                                                                  : LOCAL(char*, a->objectptr);
            ((DtorFunc)a->dtor)(p + a->offset, 0);
            info->action_pointer += sizeof(ex_destroymember);
            break;
        }
        case EXACTION_DESTROYMEMBER: {
            ex_destroymember* a = ACTION(ex_destroymember);
            char* p = ex_destroymember_GetRegPointer(a->dm_field) ? (char*)context->GPR[a->objectptr]
                                                                  : LOCAL(char*, a->objectptr);
            ((DtorFunc)a->dtor)(p + a->offset, -1);
            info->action_pointer += sizeof(ex_destroymember);
            break;
        }
        case EXACTION_DESTROYMEMBERCOND: {
            ex_destroymembercond* a = ACTION(ex_destroymembercond);
            char* p = ex_destroymembercond_GetRegPointer(a->dmc_field) ? (char*)context->GPR[a->objectptr]
                                                                       : LOCAL(char*, a->objectptr);
            s16 cond = ex_destroymembercond_GetRegCond(a->dmc_field) ? (s16)context->GPR[a->cond] : LOCAL(s16, a->cond);
            if (cond) ((DtorFunc)a->dtor)(p + a->offset, 0);
            info->action_pointer += sizeof(ex_destroymembercond);
            break;
        }
        case EXACTION_DESTROYMEMBERARRAY: {
            ex_destroymemberarray* a = ACTION(ex_destroymemberarray);
            char* p = ex_destroymemberarray_GetRegPointer(a->dma_field) ? (char*)context->GPR[a->objectptr]
                                                                        : LOCAL(char*, a->objectptr);
            s32 n = a->elements;
            s32 size = a->element_size;
            p = p + a->offset + size * n;
            for (; n > 0; n--) {
                p -= size;
                ((DtorFunc)a->dtor)(p, -1);
            }
            info->action_pointer += sizeof(ex_destroymemberarray);
            break;
        }
        case EXACTION_DELETEPOINTER: {
            ex_deletepointer* a = ACTION(ex_deletepointer);
            void* p = ex_deletepointer_GetRegPointer(a->dp_field) ? (void*)context->GPR[a->objectptr]
                                                                  : LOCAL(void*, a->objectptr);
            ((DeleteFunc)a->deletefunc)(p);
            info->action_pointer += sizeof(ex_deletepointer);
            break;
        }
        case EXACTION_DELETEPOINTERCOND: {
            ex_deletepointercond* a = ACTION(ex_deletepointercond);
            void* p = ex_deletepointercond_GetRegPointer(a->dpc_field) ? (void*)context->GPR[a->objectptr]
                                                                       : LOCAL(void*, a->objectptr);
            s8 cond = ex_deletepointercond_GetRegCond(a->dpc_field) ? (s8)context->GPR[a->cond] : LOCAL(s8, a->cond);
            if (cond) ((DeleteFunc)a->deletefunc)(p);
            info->action_pointer += sizeof(ex_deletepointercond);
            break;
        }
        case EXACTION_CATCHBLOCK:
            if (catcher == info->action_pointer) return;
            info->action_pointer += sizeof(ex_catchblock);
            break;
        case EXACTION_CATCHBLOCK_32:
            if (catcher == info->action_pointer) return;
            info->action_pointer += sizeof(ex_catchblock_32);
            break;
        case EXACTION_ACTIVECATCHBLOCK: {
            CatchInfo* catchinfo = (CatchInfo*)(context->FP + ACTION(ex_activecatchblock)->cinfo_ref);
            if (catchinfo->dtor) {
                if (context->location == catchinfo->location) {
                    context->dtor = catchinfo->dtor;
                } else {
                    ((DtorFunc)catchinfo->dtor)(catchinfo->location, -1);
                }
            }
            info->action_pointer += sizeof(ex_activecatchblock);
            break;
        }
        case EXACTION_SPECIFICATION:
            if (catcher == info->action_pointer) return;
            info->action_pointer += sizeof(ex_specification) + ACTION(ex_specification)->specs * 4;
            break;
        default:
            fn_80007528();
            break;
        }
        if (action & EXACTION_ENDBIT) info->action_pointer = 0;
    }
}
