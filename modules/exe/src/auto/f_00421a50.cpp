// c5d-cflags: -/EHsc +/GS-
// c5d-review: one destructor of the library is written out with __forceinline, because the original has it inlined.
// Destructor of a socket with a queue of waiting data: the library's deque with the game's allocator.
#include "FSmallObjectFree_0045dc20.h"
#include <deque>
#include <stdlib.h>

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);
// The game's operator delete[].
// src: GUESS (confidence: low)
inline void FreeBlock_00421f40(void* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        free(pBlock);
}

// src: GUESS (confidence: low)
template <typename T>
class Allocator_00421f40 : public std::allocator<T>
{
public:
    // src: LIB
    template <typename U> struct rebind { typedef Allocator_00421f40<U> other; };
    // src: LIB
    Allocator_00421f40() {}
    // src: LIB
    template <typename U> Allocator_00421f40(const Allocator_00421f40<U>&) {}
    // src: GUESS (confidence: low)
    __forceinline void deallocate(T* pkBlock, size_t)
    {
        if (!TryFreeForced_0045dc20(pkBlock))
            free(pkBlock);
    }
};
// The same for the list of blocks, which is let go of with a call.
// src: GUESS (confidence: low)
template <typename T>
class Allocator_00421f40<T*> : public std::allocator<T*>
{
public:
    // src: LIB
    template <typename U> struct rebind { typedef Allocator_00421f40<U> other; };
    // src: LIB
    Allocator_00421f40() {}
    // src: LIB
    template <typename U> Allocator_00421f40(const Allocator_00421f40<U>&) {}
    // src: GUESS (confidence: low)
    __forceinline void deallocate(T** ppkBlocks, size_t) { FreeBlock_00421f40(ppkBlocks); }
};
// One waiting block of data. src: GUESS (confidence: low)
struct Waiting_00421f40
{
    // src: GUESS (confidence: low)
    inline ~Waiting_00421f40()
    {
        if (m_pData)
            FreeBlock_00421f40(m_pData);
    }

    void* m_pData;  // src: GUESS (confidence: low)
    int m_ai04[2];  // src: GUESS (confidence: low)
};


// The library's destructor of a container's own small block, written out so that it is always inlined.
// src: LIB
template <>
__forceinline std::_Container_base_aux_alloc_real<Allocator_00421f40<Waiting_00421f40> >::~_Container_base_aux_alloc_real()
{
    FreeBlock_00421f40(*(void**)this);
}

// The socket's class under the name that the file with Close gives it.
// src: GUESS (confidence: low)
class Socket_0042dff0
{
public:
    // src: GUESS (confidence: low) [0x0042e090]
    void Close();
};

// FireWorks' socket.
// src: GUESS (confidence: low)
class Socket_00421a50
{
public:
    // src: GUESS (confidence: low)
    __forceinline Socket_00421a50() : m_pData(0) {}
    // src: GUESS (confidence: low)
    virtual __forceinline ~Socket_00421a50()
    {
        ((Socket_0042dff0*)this)->Close();
        if (m_pData)
        {
            FreeBlock_00421f40(m_pData);
            m_pData = 0;
        }
    }

    int m_ai04[4]; // src: GUESS (confidence: low)
    void* m_pData; // src: GUESS (confidence: low)
};

// A socket with a queue of the data that waits to be sent.
// src: GUESS (confidence: low)
class Channel_00421a50 : public Socket_00421a50
{
public:
    // src: GUESS (confidence: low)
    virtual __forceinline ~Channel_00421a50() {}

    int m_i18; // src: GUESS (confidence: low)
    std::deque<Waiting_00421f40, Allocator_00421f40<Waiting_00421f40> > m_kWaiting; // src: GUESS (confidence: low)
};

// Ends a channel without freeing its memory; the class under the name that f_00421ab0.cpp gives it.
// src: GUESS (confidence: low)
class Base_00421a50
{
public:
    // src: GUESS (confidence: low) [0x00421a50]
    void Destroy();
};
void Base_00421a50::Destroy()
{
    ((Channel_00421a50*)this)->Channel_00421a50::~Channel_00421a50();
}
