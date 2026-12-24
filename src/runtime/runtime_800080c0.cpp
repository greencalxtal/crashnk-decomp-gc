// First half of the CodeWarrior ExceptionPPC.cp, .text 0x800080C0..0x8000896C:
// throw dispatch, end of catch, unexpected exceptions and the
// std::bad_exception destructor. Functions are listed last-to-first (-inline
// auto,deferred reverses them). The context save and restore (fn_800081C4,
// fn_800080C0) have no C form and stay `asm` as in the library.
// All code matches; in extab, mwcc leaves two padding bytes of a catch record
// undefined (retail 0255), so the unit cannot link as Matching.
//
// Retail names: fn_80008910 bad_exception::~bad_exception, fn_8000875C
// __unexpected, fn_8000834C ExPPC_ThrowHandler, fn_800081C4 __throw,
// fn_800080C0 ExPPC_LongJump.

#include "PowerPC_EABI_Support/Runtime/Gecko_ExceptionPPC.h"
#include "PowerPC_EABI_Support/Runtime/MWCPlusPlusLib.h"
#include "PowerPC_EABI_Support/Runtime/NMWException.h"

typedef struct ThrowContext {
    struct {
        f64 fpr;
        f64 ps;
    } FPR[32];             // 0x000
    s32 GPR[32];           // 0x200
    s32 CR;                // 0x280
    char* SP;              // 0x284
    char* FP;              // 0x288
    char* throwSP;         // 0x28C
    char* returnaddr;      // 0x290
    char* throwtype;       // 0x294: 0 is a rethrow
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

struct BadException {
    void* vtable;
};

extern "C" {
extern char lbl_801EE94C[];  // std::exception vtable
extern char lbl_801EEA38[];  // std::bad_exception vtable

void fn_80006E00(void* p);                                                          // operator delete
char fn_800072D4(const char* throwtype, const char* catchtype, s32* offset);        // __throw_catch_compare
void fn_80007500(void);                                                             // std::unexpected
void fn_80007528(void);                                                             // std::terminate
void fn_8000896C(ThrowContext* context, MWExceptionInfo* info, void* catcher);      // UnwindStack
exaction_type fn_800090C0(ActionIterator* iter);                                    // NextAction
void fn_80009280(char* returnaddr, MWExceptionInfo* info);                          // FindExceptionRecord

void fn_800080C0(register ThrowContext* context, register char* newRTOC, register char* newPC);
void fn_800081C4(const char* throwtype, void* location, void* dtor);
void fn_8000834C(ThrowContext* context);
}

extern "C" BadException* fn_80008910(BadException* self, s16 flags) {
    if (self) {
        self->vtable = lbl_801EEA38;
        if (self) {
            self->vtable = lbl_801EE94C;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

static inline int IsInSpecification(const char* extype, ex_specification* spec) {
    s32 i;
    s32 offset;
    for (i = 0; i < spec->specs; i++) {
        if (fn_800072D4(extype, spec->spec[i], &offset)) return 1;
    }
    return 0;
}

// throw std::bad_exception();
#define THROW_BAD_EXCEPTION(e)   \
    (e).vtable = lbl_801EE94C;   \
    (e).vtable = lbl_801EEA38;   \
    fn_800081C4("!std::exception!!std::bad_exception!!", &(e), (void*)fn_80008910)

// Runs std::unexpected; what it throws must be in the function's exception
// specification, or be replaced by bad_exception if that is allowed.
extern "C" void fn_8000875C(CatchInfo* catchinfo) {
    ex_specification* unexp = (ex_specification*)catchinfo->stacktop;
#pragma exception_magic
    try {
        fn_80007500();
    } catch (...) {
        if (IsInSpecification((char*)((CatchInfo*)&__exception_magic)->typeinfo, unexp)) {
            fn_800081C4(0, 0, 0);
        }
        if (IsInSpecification("!bad_exception!!", unexp)) {
            BadException e;
            THROW_BAD_EXCEPTION(e);
        }
        if (IsInSpecification("!std::bad_exception!!", unexp)) {
            BadException e;
            THROW_BAD_EXCEPTION(e);
        }
    }
    fn_80007528();
}

static inline exaction_type CurrentAction(const ActionIterator* iter) {
    if (iter->info.action_pointer == 0) return EXACTION_ENDOFLIST;
    return *(exaction_type*)iter->info.action_pointer & EXACTION_MASK;
}

static inline void SetupCatchInfo(ThrowContext* context, s32 cinfo_ref, const s32* offset) {
    CatchInfo* catchinfo = (CatchInfo*)(context->FP + cinfo_ref);
    catchinfo->location = context->location;
    catchinfo->typeinfo = context->throwtype;
    catchinfo->dtor = context->dtor;
    if (*context->throwtype == '*') {
        catchinfo->sublocation = &catchinfo->pointercopy;
        catchinfo->pointercopy = *(s32*)context->location + *offset;
    } else {
        catchinfo->sublocation = (char*)context->location + *offset;
    }
}

static inline void HandleUnexpected(ThrowContext* context, MWExceptionInfo* info, ex_specification* unexp) {
    CatchInfo* catchinfo;
#pragma exception_terminate
    fn_8000896C(context, info, unexp);
    catchinfo = (CatchInfo*)(context->FP + unexp->cinfo_ref);
    catchinfo->location = context->location;
    catchinfo->typeinfo = context->throwtype;
    catchinfo->dtor = context->dtor;
    catchinfo->stacktop = unexp;
    fn_800080C0(context, info->TOC, info->current_function + unexp->pcoffset);
}

// Finds the handler for the exception in `context`, unwinds to it and jumps
// there. Does not return.
extern "C" void fn_8000834C(ThrowContext* context) {
    ActionIterator iter;
    MWExceptionInfo info;
    s32 offset;
    exaction_type action;

    fn_80009280(context->returnaddr, &info);
    if (info.exception_record == 0) fn_80007528();
    context->FP = ET_GetHasFramePtr(info.exception_record->et_field) ? (char*)context->GPR[31] : context->SP;

    if (context->throwtype == 0) {
        // rethrow: take the exception from the innermost active catch block
        iter.info = info;
        iter.current_SP = context->SP;
        iter.current_FP = context->FP;
        iter.current_R31 = context->GPR[31];
        for (action = CurrentAction(&iter);; action = fn_800090C0(&iter)) {
            switch (action) {
            case EXACTION_ENDOFLIST:
            case EXACTION_DESTROYLOCAL:
            case EXACTION_DESTROYLOCALCOND:
            case EXACTION_DESTROYLOCALPOINTER:
            case EXACTION_DESTROYLOCALARRAY:
            case EXACTION_DESTROYBASE:
            case EXACTION_DESTROYMEMBER:
            case EXACTION_DESTROYMEMBERCOND:
            case EXACTION_DESTROYMEMBERARRAY:
            case EXACTION_DELETEPOINTER:
            case EXACTION_DELETEPOINTERCOND:
            case EXACTION_CATCHBLOCK:
            case EXACTION_SPECIFICATION:
            case EXACTION_CATCHBLOCK_32:
                continue;
            case EXACTION_ACTIVECATCHBLOCK:
                break;
            case EXACTION_BRANCH:
            case EXACTION_TERMINATE:
            default:
                fn_80007528();
                break;
            }
            break;
        }
        CatchInfo* catchinfo =
            (CatchInfo*)(iter.current_FP + ((ex_activecatchblock*)iter.info.action_pointer)->cinfo_ref);
        context->throwtype = (char*)catchinfo->typeinfo;
        context->location = catchinfo->location;
        context->dtor = 0;
        context->catchinfo = catchinfo;
    } else {
        context->catchinfo = 0;
    }

    iter.info = info;
    iter.current_SP = context->SP;
    iter.current_FP = context->FP;
    iter.current_R31 = context->GPR[31];
    for (action = CurrentAction(&iter);; action = fn_800090C0(&iter)) {
        switch (action) {
        case EXACTION_ENDOFLIST:
        case EXACTION_DESTROYLOCAL:
        case EXACTION_DESTROYLOCALCOND:
        case EXACTION_DESTROYLOCALPOINTER:
        case EXACTION_DESTROYLOCALARRAY:
        case EXACTION_DESTROYBASE:
        case EXACTION_DESTROYMEMBER:
        case EXACTION_DESTROYMEMBERCOND:
        case EXACTION_DESTROYMEMBERARRAY:
        case EXACTION_DELETEPOINTER:
        case EXACTION_DELETEPOINTERCOND:
        case EXACTION_ACTIVECATCHBLOCK:
            continue;
        case EXACTION_CATCHBLOCK_32:
            if (fn_800072D4(context->throwtype, ((ex_catchblock_32*)iter.info.action_pointer)->catch_type, &offset)) {
                break;
            }
            continue;
        case EXACTION_CATCHBLOCK:
            if (fn_800072D4(context->throwtype, ((ex_catchblock*)iter.info.action_pointer)->catch_type, &offset)) {
                break;
            }
            continue;
        case EXACTION_SPECIFICATION:
            if (!IsInSpecification(context->throwtype, (ex_specification*)iter.info.action_pointer)) {
                HandleUnexpected(context, &info, (ex_specification*)iter.info.action_pointer);
            }
            continue;
        case EXACTION_BRANCH:
        case EXACTION_TERMINATE:
        default:
            fn_80007528();
            break;
        }
        break;
    }

    if (action == EXACTION_CATCHBLOCK_32) {
        ex_catchblock_32* block = (ex_catchblock_32*)iter.info.action_pointer;
        fn_8000896C(context, &info, block);
        SetupCatchInfo(context, block->cinfo_ref, &offset);
        fn_800080C0(context, info.TOC, info.current_function + block->catch_pcoffset);
    } else {
        ex_catchblock* block = (ex_catchblock*)iter.info.action_pointer;
        fn_8000896C(context, &info, block);
        SetupCatchInfo(context, block->cinfo_ref, &offset);
        fn_800080C0(context, info.TOC, info.current_function + block->catch_pcoffset);
    }
}

// Destroys the caught object; the compiler calls it at the end of a catch.
extern "C" void __end__catch(CatchInfo* catchinfo) {
    if (catchinfo->location && catchinfo->dtor) {
        DTORCALL_COMPLETE(catchinfo->dtor, catchinfo->location);
    }
}

// clang-format off
// Saves the caller's registers in a ThrowContext and looks for a handler.
asm void fn_800081C4(const char* throwtype, void* location, void* dtor)
{
    nofralloc
    stwu    r1, -0x2C0(r1)
    mflr    r0
    stw     r0, 0x2C4(r1)
    stw     r3, 0x8(r1)
    stw     r4, 0xC(r1)
    stw     r5, 0x10(r1)
    stmw    r13, 0x24C(r1)      // context (r1 + 0x18).GPR[13]
    stfd    fp14, 0xF8(r1)
    addi    r3, r1, 0x100
    psq_stx fp14, 0, r3, 0, 0
    stfd    fp15, 0x108(r1)
    addi    r3, r1, 0x110
    psq_stx fp15, 0, r3, 0, 0
    stfd    fp16, 0x118(r1)
    addi    r3, r1, 0x120
    psq_stx fp16, 0, r3, 0, 0
    stfd    fp17, 0x128(r1)
    addi    r3, r1, 0x130
    psq_stx fp17, 0, r3, 0, 0
    stfd    fp18, 0x138(r1)
    addi    r3, r1, 0x140
    psq_stx fp18, 0, r3, 0, 0
    stfd    fp19, 0x148(r1)
    addi    r3, r1, 0x150
    psq_stx fp19, 0, r3, 0, 0
    stfd    fp20, 0x158(r1)
    addi    r3, r1, 0x160
    psq_stx fp20, 0, r3, 0, 0
    stfd    fp21, 0x168(r1)
    addi    r3, r1, 0x170
    psq_stx fp21, 0, r3, 0, 0
    stfd    fp22, 0x178(r1)
    addi    r3, r1, 0x180
    psq_stx fp22, 0, r3, 0, 0
    stfd    fp23, 0x188(r1)
    addi    r3, r1, 0x190
    psq_stx fp23, 0, r3, 0, 0
    stfd    fp24, 0x198(r1)
    addi    r3, r1, 0x1A0
    psq_stx fp24, 0, r3, 0, 0
    stfd    fp25, 0x1A8(r1)
    addi    r3, r1, 0x1B0
    psq_stx fp25, 0, r3, 0, 0
    stfd    fp26, 0x1B8(r1)
    addi    r3, r1, 0x1C0
    psq_stx fp26, 0, r3, 0, 0
    stfd    fp27, 0x1C8(r1)
    addi    r3, r1, 0x1D0
    psq_stx fp27, 0, r3, 0, 0
    stfd    fp28, 0x1D8(r1)
    addi    r3, r1, 0x1E0
    psq_stx fp28, 0, r3, 0, 0
    stfd    fp29, 0x1E8(r1)
    addi    r3, r1, 0x1F0
    psq_stx fp29, 0, r3, 0, 0
    stfd    fp30, 0x1F8(r1)
    addi    r3, r1, 0x200
    psq_stx fp30, 0, r3, 0, 0
    stfd    fp31, 0x208(r1)
    addi    r3, r1, 0x210
    psq_stx fp31, 0, r3, 0, 0
    mfcr    r3
    stw     r3, 0x298(r1)       // CR
    lwz     r3, 0x0(r1)
    lwz     r4, 0x4(r3)
    stw     r3, 0x29C(r1)       // SP
    stw     r3, 0x2A4(r1)       // throwSP
    stw     r4, 0x2A8(r1)       // returnaddr
    lwz     r3, 0x8(r1)
    stw     r3, 0x2AC(r1)       // throwtype
    lwz     r3, 0xC(r1)
    stw     r3, 0x2B0(r1)       // location
    lwz     r3, 0x10(r1)
    stw     r3, 0x2B4(r1)       // dtor
    addi    r3, r1, 0x18
    bl      fn_8000834C
    nop
    lwz     r0, 0x2C4(r1)
    mtlr    r0
    addi    r1, r1, 0x2C0
    blr
}

// Restores the registers of `context` and continues at newPC on the stack of
// the throwing function.
asm void fn_800080C0(register ThrowContext* context, register char* newRTOC, register char* newPC)
{
    nofralloc
    mr      r8, newPC
    mr      r2, newRTOC
    lwz     r0, ThrowContext.CR(context)
    mtcrf   255, r0
    lmw     r13, 0x234(context)
    addi    r7, context, 0xE8
    psq_lx  fp14, 0, r7, 0, 0
    lfd     fp14, 0xE0(context)
    addi    r7, context, 0xF8
    psq_lx  fp15, 0, r7, 0, 0
    lfd     fp15, 0xF0(context)
    addi    r7, context, 0x108
    psq_lx  fp16, 0, r7, 0, 0
    lfd     fp16, 0x100(context)
    addi    r7, context, 0x118
    psq_lx  fp17, 0, r7, 0, 0
    lfd     fp17, 0x110(context)
    addi    r7, context, 0x128
    psq_lx  fp18, 0, r7, 0, 0
    lfd     fp18, 0x120(context)
    addi    r7, context, 0x138
    psq_lx  fp19, 0, r7, 0, 0
    lfd     fp19, 0x130(context)
    addi    r7, context, 0x148
    psq_lx  fp20, 0, r7, 0, 0
    lfd     fp20, 0x140(context)
    addi    r7, context, 0x158
    psq_lx  fp21, 0, r7, 0, 0
    lfd     fp21, 0x150(context)
    addi    r7, context, 0x168
    psq_lx  fp22, 0, r7, 0, 0
    lfd     fp22, 0x160(context)
    addi    r7, context, 0x178
    psq_lx  fp23, 0, r7, 0, 0
    lfd     fp23, 0x170(context)
    addi    r7, context, 0x188
    psq_lx  fp24, 0, r7, 0, 0
    lfd     fp24, 0x180(context)
    addi    r7, context, 0x198
    psq_lx  fp25, 0, r7, 0, 0
    lfd     fp25, 0x190(context)
    addi    r7, context, 0x1A8
    psq_lx  fp26, 0, r7, 0, 0
    lfd     fp26, 0x1A0(context)
    addi    r7, context, 0x1B8
    psq_lx  fp27, 0, r7, 0, 0
    lfd     fp27, 0x1B0(context)
    addi    r7, context, 0x1C8
    psq_lx  fp28, 0, r7, 0, 0
    lfd     fp28, 0x1C0(context)
    addi    r7, context, 0x1D8
    psq_lx  fp29, 0, r7, 0, 0
    lfd     fp29, 0x1D0(context)
    addi    r7, context, 0x1E8
    psq_lx  fp30, 0, r7, 0, 0
    lfd     fp30, 0x1E0(context)
    addi    r7, context, 0x1F8
    psq_lx  fp31, 0, r7, 0, 0
    lfd     fp31, 0x1F0(context)
    mtlr    r8
    lwz     r1, ThrowContext.throwSP(context)
    lwz     r3, ThrowContext.SP(context)
    lwz     r3, 0x0(r3)
    stw     r3, 0x0(r1)
    blr
}
// clang-format on
