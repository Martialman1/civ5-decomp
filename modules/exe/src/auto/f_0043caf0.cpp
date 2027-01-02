// c5d-cflags: -/EHsc
// c5d-review: the exported caller only stands in for the real one.
// Makes a network session for an observer.
#include <stdlib.h>
#include "FSmallObjectAllocator.h"

// FireWorks' operator new: small blocks come from its own allocator.
// src: GUESS (confidence: low)
__forceinline void* Allocate_0043caf0(size_t uiSize)
{
    FSmallObjectAllocator* pkAllocator = GetSmallObjectAllocator(1);
    void* pBlock;
    if (!pkAllocator || pkAllocator->m_bDisabled || !pkAllocator->GetAllocatorForSize(uiSize)
        || !(pBlock = pkAllocator->Allocate(uiSize)))
        pBlock = malloc(uiSize);
    return pBlock;
}

// src: GUESS (confidence: low)
class Observer_00444970;
// src: GUESS (confidence: low)
class FNetSession_004455a0
{
public:
    // src: GUESS (confidence: low) [0x00444970]
    FNetSession_004455a0(int iSession, Observer_00444970* pkObserver);
    // src: GUESS (confidence: low)
    static __forceinline void* operator new(size_t uiSize) { return Allocate_0043caf0(uiSize); }
    // src: GUESS (confidence: low)
    static void operator delete(void*) {}

    int m_ai00[0x2c]; // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Observer_00444970
{
public:
    // src: GUESS (confidence: low)
    virtual void* Delete(unsigned int uiFlags);

    FNetSession_004455a0* m_pkSession; // src: GUESS (confidence: low)
};
// The number for the next session.
// src: GUESS (confidence: low) [0x060273ec]
extern int g_iNextSession_060273ec;

// src: GUESS (confidence: low)
__forceinline FNetSession_004455a0* New_0043caf0(int iSession, Observer_00444970* const pkObserver)
{
    return new FNetSession_004455a0(iSession, pkObserver);
}

// src: GUESS (confidence: low) [0x0043caf0]
FNetSession_004455a0* MakeSession_0043caf0(Observer_00444970* pkObserver)
{
    FNetSession_004455a0* pkSession = New_0043caf0(g_iNextSession_060273ec, pkObserver);
    if (pkObserver)
        pkObserver->m_pkSession = pkSession;
    return pkSession;
}

// src: GUESS (confidence: low)
__declspec(dllexport) FNetSession_004455a0* MakeCaller_0043caf0(Observer_00444970* pkObserver)
{
    return MakeSession_0043caf0(pkObserver);
}
