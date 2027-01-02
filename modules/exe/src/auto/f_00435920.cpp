// c5d-cflags: -/EHsc
// c5d-review: __forceinline marks the operator new that the original always has in line.
// c5d-review: #pragma comment keeps the function, which only other files call.
// Makes the network session for a kind of game.
#include <stdlib.h>
#include "FSmallObjectAllocator.h"

// The engine's operator new: small blocks come from its own allocator.
// src: GUESS (confidence: low)
__forceinline void* Allocate_00435920(size_t uiSize)
{
    FSmallObjectAllocator* pkAllocator = GetSmallObjectAllocator(1);
    void* pBlock;
    if (!pkAllocator || pkAllocator->m_bDisabled || !pkAllocator->GetAllocatorForSize(uiSize)
        || !(pBlock = pkAllocator->Allocate(uiSize)))
        pBlock = malloc(uiSize);
    return pBlock;
}

// A session of one kind (1).
// src: GUESS (confidence: low)
class LocalSession_00435920
{
public:
    // src: GUESS (confidence: low) [0x00432960]
    LocalSession_00435920(int iPlayer, int iListener, int iKind);
    // src: GUESS (confidence: low)
    __forceinline void* operator new(size_t uiSize) { return Allocate_00435920(uiSize); }

    char m_ac[0x5c];  // src: GUESS (confidence: low)
};
// A session of one kind (3).
// src: GUESS (confidence: low)
class LobbySession_00435920
{
public:
    // src: GUESS (confidence: low) [0x004361d0]
    LobbySession_00435920(int iPlayer, int iListener, int iKind);
    // src: GUESS (confidence: low)
    __forceinline void* operator new(size_t uiSize) { return Allocate_00435920(uiSize); }

    char m_ac[0xd0];  // src: GUESS (confidence: low)
};
// A session of any other kind.
// src: GUESS (confidence: low)
class NetSession_00435920
{
public:
    // src: GUESS (confidence: low) [0x00429de0]
    NetSession_00435920(int iPlayer, int iListener, int iKind);
    // src: GUESS (confidence: low)
    __forceinline void* operator new(size_t uiSize) { return Allocate_00435920(uiSize); }

    char m_ac[0x1c0];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class SessionMaker_00435920
{
public:
    // src: GUESS (confidence: low) [0x00435920]
    void* Make(int iPlayer, int iListener, int iKind);
};

void* SessionMaker_00435920::Make(int iPlayer, int iListener, int iKind)
{
    if (iKind == 1)
        return new LocalSession_00435920(iPlayer, iListener, iKind);
    if (iKind == 3)
        return new LobbySession_00435920(iPlayer, iListener, iKind);
    return new NetSession_00435920(iPlayer, iListener, iKind);
}
#pragma comment(linker, "/include:?Make@SessionMaker_00435920@@QAEPAXHHH@Z")
