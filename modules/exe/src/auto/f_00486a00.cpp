// c5d-cflags: -/EHsc
// c5d-review: the linker comment at the end keeps the function; only its class's table of virtual functions leads to it.
// Opens a file by its wide name for the engine.
#include <stdlib.h>
#include "FMemory.h"

// The game's allocator for small blocks (see FMemory.h), or malloc if that has no room.
// src: GUESS (confidence: low)
__forceinline void* AllocateBlock_00486a00(size_t uiSize)
{
    FSmallObjectAllocator* pkAllocator = GetSmallObjectAllocator(1);
    void* pBlock;
    if (!pkAllocator || pkAllocator->m_bDisabled || !pkAllocator->GetAllocatorForSize(uiSize) ||
        !(pBlock = pkAllocator->Allocate(uiSize)))
        pBlock = malloc(uiSize);
    return pBlock;
}
// The engine's file, see f_00461b30.cpp.
// src: SDK (FFile.h)
class FFile
{
public:
    // src: GUESS (confidence: medium) [0x00461b30]
    FFile(const wchar_t* wszName, int iMode, unsigned int uiA, unsigned int uiB);
    // src: GUESS (confidence: low)
    static __forceinline void* operator new(size_t uiSize) { return AllocateBlock_00486a00(uiSize); }

    int m_ai00[0x90];  // src: GUESS (confidence: low)
};

// What opens files (see f_004869a0.cpp).
// src: GUESS (confidence: low)
class Opener_00486a00
{
public:
    // src: GUESS (confidence: low) [0x00486a00]
    virtual FFile* Open(const wchar_t* wszName, int iMode, unsigned int uiA, unsigned int uiB);
};

FFile* Opener_00486a00::Open(const wchar_t* wszName, int iMode, unsigned int uiA, unsigned int uiB)
{
    return new FFile(wszName, iMode, uiA, uiB);
}
#pragma comment(linker, "/include:?Open@Opener_00486a00@@UAEPAVFFile@@PB_WHII@Z")
