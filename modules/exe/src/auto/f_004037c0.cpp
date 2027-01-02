// c5d-cflags: -/EHsc +/GS-
// c5d-review: the exported caller only stands in for the real one (0x00403830), so the linker picks the calling convention.
// c5d-review: LockByte_004037c0 is a second name of 0x00402670: under the first one the linker changes that function too.
// tbb::internal::GenericScheduler: looks through the task groups that one scheduler's thread made, and cancels those below
// a cancelled one.
#include <intrin.h>

// src: LIB (TBB spin_mutex) [0x00402670]
unsigned int LockByte_004037c0(unsigned char& flag);
namespace tbb
{
namespace internal
{
// src: LIB
struct scheduler_list_node_t
{
    scheduler_list_node_t* my_prev;  // src: LIB
    scheduler_list_node_t* my_next;  // src: LIB
};
}  // namespace internal
}  // namespace tbb

// src: LIB (TBB __TBB_load_with_acquire)
template <typename T> __forceinline T LoadWithAcquire_004037c0(const volatile T& location)
{
    T to_return = location;
    _ReadWriteBarrier();
    return to_return;
}

// src: LIB (TBB spin_mutex::scoped_lock)
class ByteLock_004037c0
{
public:
    // src: LIB
    __forceinline ByteLock_004037c0(unsigned char& flag) : m_ucUnlock((unsigned char)LockByte_004037c0(flag)),
        m_pFlag(&flag) {}
    // src: LIB
    __forceinline ~ByteLock_004037c0()
    {
        if (m_pFlag)
        {
            _ReadWriteBarrier();
            *m_pFlag = m_ucUnlock;
        }
    }

    unsigned char* m_pFlag;    // src: LIB
    unsigned char m_ucUnlock;  // src: LIB
};

// src: LIB
class task_group_context_004037c0
{
public:
    // When a group above this one is cancelled, cancels all from here up to it.
    // src: LIB
    __forceinline void propagate_cancellation_from_ancestors()
    {
        task_group_context_004037c0* parent = my_parent;
        while (parent && !parent->my_cancellation_requested)
            parent = parent->my_parent;
        if (parent)
        {
            task_group_context_004037c0* ctx = this;
            do
            {
                ctx->my_cancellation_requested = 1;
                ctx = ctx->my_parent;
            } while (ctx != parent);
        }
    }

    int m_i00;                               // src: GUESS (confidence: low)
    task_group_context_004037c0* my_parent;  // +0x04  src: LIB
    tbb::internal::scheduler_list_node_t my_node;               // +0x08  src: LIB
    char m_ac10[0x6c];                       // src: GUESS (confidence: low)
    int my_cancellation_requested;           // +0x7c  src: LIB
};

namespace tbb
{
namespace internal
{
// src: LIB
class Scheduler_004037c0
{
public:
    // src: GUESS (confidence: low) [0x004037c0]
    void PropagateOwn_004037c0();

    char m_ac000[0x118];                  // src: GUESS (confidence: low)
    void* arena;                          // +0x118  src: LIB
    char m_ac11c[0x1c0 - 0x11c];          // src: GUESS (confidence: low)
    scheduler_list_node_t context_list_head;  // +0x1c0  src: LIB
    unsigned char context_list_mutex;     // +0x1c8  src: LIB
    scheduler_list_node_t my_node;            // +0x1cc  src: LIB
    unsigned int local_cancel_count;               // +0x1d4  src: LIB
};

void Scheduler_004037c0::PropagateOwn_004037c0()
{
    ByteLock_004037c0 lock(context_list_mutex);
    scheduler_list_node_t* node = LoadWithAcquire_004037c0(context_list_head.my_next);
    while (node != &context_list_head)
    {
        task_group_context_004037c0& ctx = *(task_group_context_004037c0*)((char*)node - 8);
        if (!ctx.my_cancellation_requested)
            ctx.propagate_cancellation_from_ancestors();
        node = node->my_next;
    }
}
}  // namespace internal
}  // namespace tbb

// src: GUESS (confidence: low)
__declspec(dllexport) void PropagateCaller_004037c0(tbb::internal::Scheduler_004037c0** ppSchedulers,
                                                    unsigned int uiCount)
{
    for (unsigned int i = 0; i < uiCount; ++i)
        ppSchedulers[i]->PropagateOwn_004037c0();
}
