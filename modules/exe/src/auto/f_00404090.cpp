// c5d-cflags: +/GS-
// c5d-review: allocate_task (0x00403110) stands here with its body, which matches there too: the linker has to see it to
// pick the registers of this call.
// c5d-review: inline asm; TBB 2.x's ia32 Windows fetch-and-store (__TBB_machine_fetchstore4) is
// written that way in TBB itself, and the operands round-trip through the stack as a result.
// c5d-review: an exported caller of allocate_task stands in for its real other ones, so that all its arguments stay; one of
// the function itself does so for its real one (0x00402f50), so that the linker keeps the function's own stack alignment.
// c5d-review: iUnused is never read. The original has an 8-byte aligned frame, so its code has some aligned local that the
// compiler dropped; this stands for it.
// tbb::internal::GenericScheduler::local_spawn_root_and_wait: hangs a list of tasks under an empty one of their own, runs
// them and waits until they are done.
#include <new>
#include "tbb/GenericScheduler.h"

// src: LIB (TBB ITT notify hooks) [0x00b420cc]
extern void (*g_pfnAcquired_00403d00)(volatile void* pObject);

// The functions of an empty task.
// src: GUESS (confidence: low) [0x00a14070]
extern void* vt_00b82570;

namespace tbb {
namespace internal {

// src: LIB [0x004019a0]
void* NFS_Allocate(size_t n, size_t element_size, void* hint);

// src: GUESS (confidence: medium)
const unsigned int QUICK_TASK_SIZE_00404090 = 0x100 - sizeof(task_prefix);

// src: LIB (TBB __TBB_machine_fetchstore4)
inline long MachineFetchStore4_00404090(volatile void* location, long value)
{
    long result;
    volatile long* p = (long*)location;
    __asm
    {
        mov edx, p
        mov eax, value
        lock xchg [edx], eax
        mov result, eax
    }
    return result;
}

// The scheduler's own members, with the ones the shared header doesn't have.
// src: LIB
class Scheduler_00404090 : public GenericScheduler
{
public:
    // src: LIB [0x00403110]
    task& allocate_task(unsigned int number_of_bytes, task* parent, void* context);
};

task& Scheduler_00404090::allocate_task(unsigned int number_of_bytes, task* parent, void* context)
{
    task* t = free_list;
    if (number_of_bytes <= QUICK_TASK_SIZE_00404090)
    {
        if (t)
        {
            free_list = t->prefix().next;
        }
        else if (return_list)
        {
            t = (task*)MachineFetchStore4_00404090(&return_list, 0);
            if (g_pfnAcquired_00403d00)
                g_pfnAcquired_00403d00(&return_list);
            free_list = t->prefix().next;
        }
        else
        {
            t = (task*)((char*)NFS_Allocate(0x100, 1, 0) + sizeof(task_prefix));
            t->prefix().origin = this;
            ++small_task_count;
        }
    }
    else
    {
        t = (task*)((char*)NFS_Allocate(number_of_bytes + sizeof(task_prefix), 1, 0) + sizeof(task_prefix));
        t->prefix().origin = 0;
    }
    task_prefix& p = t->prefix();
    p.context = context;
    p.parent = parent;
    p.owner = this;
    p.ref_count = 0;
    p.depth = 0;
    p.extra_state = 0;
    p.affinity = 0;
    p.state = task::allocated;
    return *t;
}

// A task that does nothing.
// src: LIB
class empty_task_00404090 : public task
{
public:
    // src: LIB
    __forceinline empty_task_00404090() { prefix().extra_state = 1; m_vtable = &vt_00b82570; }

    void* m_vtable;  // src: GUESS (confidence: high)
};

// Holds an empty task as long as it is needed.
// src: LIB
class auto_empty_task_00404090
{
public:
    // src: LIB
    __forceinline auto_empty_task_00404090(Scheduler_00404090* s, void* context)
        : my_task(new (&s->allocate_task(sizeof(empty_task_00404090), 0, context)) empty_task_00404090),
            my_scheduler(s) {}
    // src: LIB
    __forceinline ~auto_empty_task_00404090() { my_scheduler->free_task(*my_task); }

    task* my_task;                     // src: LIB
    Scheduler_00404090* my_scheduler;  // src: LIB
};

}  // namespace internal
}  // namespace tbb

// src: GUESS (confidence: low)
class Scheduler_005f01ce0
{
public:
    // src: LIB [0x00403da0]
    void Run_00403da0(void* pFirst, void* pSecond);
};
// src: LIB
class RootScheduler_00404090
{
public:
    // src: LIB
    virtual void spawn(tbb::task& first, tbb::task*& next);
    // src: LIB
    virtual void wait_for_all(tbb::task& parent, tbb::task* child);
    // src: LIB [0x00404090]
    void local_spawn_root_and_wait(tbb::task& first, tbb::task*& next);
};

void RootScheduler_00404090::local_spawn_root_and_wait(tbb::task& first, tbb::task*& next)
{
    __declspec(align(8)) int iUnused = 0;
    tbb::internal::auto_empty_task_00404090 dummy((tbb::internal::Scheduler_00404090*)this, first.prefix().context);
    int n = 0;
    for (tbb::task* t = &first;; t = t->prefix().next)
    {
        ++n;
        t->prefix().parent = dummy.my_task;
        if (&t->prefix().next == &next)
            break;
    }
    dummy.my_task->prefix().ref_count = n + 1;
    if (n > 1)
        ((Scheduler_005f01ce0*)this)->Run_00403da0(first.prefix().next, &next);
    wait_for_all(*dummy.my_task, &first);
}

// src: GUESS (confidence: low)
__declspec(dllexport) tbb::task* AllocateCaller_00404090(tbb::internal::Scheduler_00404090* pSchedulers, unsigned int n,
                                                         tbb::task* parent, void* context, int i)
{
    return &pSchedulers[i].allocate_task(n, parent, context) + i;
}

// src: GUESS (confidence: low)
__declspec(dllexport) void RunCaller_00404090(RootScheduler_00404090* s, tbb::task& first, tbb::task*& next)
{
    s->local_spawn_root_and_wait(first, next);
}
