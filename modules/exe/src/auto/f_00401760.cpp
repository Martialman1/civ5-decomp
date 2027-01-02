// c5d-cflags: +/Oy- +/GS-
// c5d-review: inline asm; TBB 2.x's ia32 Windows atomics (compare-and-swap, fetch-and-add, pause) are written that way
// in TBB itself, and the operands round-trip through the stack as a result.
// tbb::spin_rw_mutex_v3::internal_upgrade: makes the only reader the writer. Answers false when it had to give the mutex
// up in between.
#include <windows.h>

// src: GUESS (confidence: low)
class SpinLock_00401850;

// ITT notification hooks, called when set.
// src: GUESS (confidence: low) [0x00b420c4]
extern void (*g_pfnOnPrepare_00b420c4)(SpinLock_00401850* lock);
// src: GUESS (confidence: low) [0x00b420cc]
extern void (*g_pfnOnLock_00b420cc)(SpinLock_00401850* lock);
// src: GUESS (confidence: low) [0x00b420d0]
extern void (*g_pfnReleasing_00402100)(volatile void* lock);

// src: LIB (Threading Building Blocks)
static __forceinline void __TBB_machine_pause(__int32 delay)
{
    __asm
    {
        mov eax, delay
    again:
        pause
        add eax, -1
        jne again
    }
}

// src: LIB (Threading Building Blocks)
static __forceinline long MachineCmpSwp4_00401760(volatile void* ptr, long value, long comparand)
{
    long result;
    volatile long* p = (long*)ptr;
    __asm
    {
        mov edx, p
        mov ecx, value
        mov eax, comparand
        lock cmpxchg [edx], ecx
        mov result, eax
    }
    return result;
}

// src: LIB (Threading Building Blocks)
static __forceinline long MachineFetchAdd4_00401760(volatile void* ptr, long addend)
{
    long result;
    volatile long* p = (long*)ptr;
    __asm
    {
        mov edx, p
        mov eax, addend
        lock xadd [edx], eax
        mov result, eax
    }
    return result;
}

// src: LIB (Threading Building Blocks)
class atomic_backoff
{
public:
    // src: LIB
    __forceinline atomic_backoff() : count(1) {}
    // src: LIB
    __forceinline void pause()
    {
        if (count <= 16)
        {
            __TBB_machine_pause(count);
            count *= 2;
        }
        else
            SwitchToThread();
    }
    // src: LIB
    __forceinline void reset() { count = 1; }

private:
    int count;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class SpinLock_00401850
{
public:
    // src: LIB [0x00401630]
    bool AcquireWriter();
};

// src: LIB
namespace tbb
{
// src: LIB (TBB spin_rw_mutex_v3)
class spin_rw_mutex_00469700
{
private:
    // src: LIB [0x00401760]
    bool internal_upgrade();
    // Gives up the reader's part again.
    // src: LIB
    __forceinline void internal_release_reader()
    {
        if (g_pfnReleasing_00402100)
            g_pfnReleasing_00402100(this);
        MachineFetchAdd4_00401760(&state, -(long)ONE_READER);
    }

    // src: GUESS (confidence: low)
    enum
    {
        WRITER = 1,
        WRITER_PENDING = 2,
        READERS = ~(WRITER | WRITER_PENDING),
        ONE_READER = 4
    };

    long state;  // src: LIB
};

bool spin_rw_mutex_00469700::internal_upgrade()
{
    long s = state;
    // Possible as long as no other writer waits, or this is the only reader.
    while ((s & READERS) == ONE_READER || !(s & WRITER_PENDING))
    {
        const long old_s = s;
        if ((s = MachineCmpSwp4_00401760(&state, s | WRITER | WRITER_PENDING, s)) == old_s)
        {
            atomic_backoff backoff;
            if (g_pfnOnPrepare_00b420c4)
                g_pfnOnPrepare_00b420c4((SpinLock_00401850*)this);
            while ((state & READERS) != ONE_READER)
                backoff.pause();
            MachineFetchAdd4_00401760(&state, -(long)(ONE_READER + WRITER_PENDING));
            if (g_pfnOnLock_00b420cc)
                g_pfnOnLock_00b420cc((SpinLock_00401850*)this);
            return true;
        }
    }
    internal_release_reader();
    return ((SpinLock_00401850*)this)->AcquireWriter();
}
}
