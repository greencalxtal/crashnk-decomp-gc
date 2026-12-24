// Dolphin SDK: DSPAddTask and DSPAssertTask, .text 0x80184C8C..0x80184DC4.
#include "dolphin/dsp.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os.h"

extern "C" {

extern DSPTaskInfo *__DSP_rude_task;
extern BOOL __DSP_rude_task_pending;

static void AssertDSPInt(void)
{
    BOOL old = OSDisableInterrupts();

    __DSPRegs[5] = (__DSPRegs[5] & ~0xA8) | 2;
    OSRestoreInterrupts(old);
}

DSPTaskInfo *DSPAddTask(DSPTaskInfo *task)
{
    BOOL old = OSDisableInterrupts();

    __DSP_insert_task(task);
    task->state = DSP_TASK_STATE_INIT;
    task->flags = DSP_TASK_FLAG_ATTACHED;
    OSRestoreInterrupts(old);
    if (task == __DSP_first_task) {
        __DSP_boot_task(task);
    }
    return task;
}

DSPTaskInfo *DSPAssertTask(DSPTaskInfo *task)
{
    BOOL old = OSDisableInterrupts();

    if (__DSP_curr_task == task) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = TRUE;
        OSRestoreInterrupts(old);
        return task;
    }
    if (task->priority < __DSP_curr_task->priority) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = TRUE;
        if (__DSP_curr_task->state == DSP_TASK_STATE_RUN) {
            AssertDSPInt();
        }
        OSRestoreInterrupts(old);
        return task;
    }
    OSRestoreInterrupts(old);
    return NULL;
}
}
