// c5d-cflags: -/EHsc +/GS-
// c5d-review: __forceinline marks the operator new[] and delete[] that the original always has in line.
// Reads a text from a data stream into a string of the standard library.
#include <stdlib.h>
#include <string>
#include "FSmallObjectAllocator.h"

// The engine's operator new[]: small blocks come from its own allocator.
// src: GUESS (confidence: low)
__forceinline void* AllocateArray_00478d30(size_t uiSize)
{
    if (uiSize == 0)
        uiSize = 1;
    FSmallObjectAllocator* pkAllocator = GetSmallObjectAllocator(1);
    void* pBlock;
    if (!pkAllocator || pkAllocator->m_bDisabled || !pkAllocator->GetAllocatorForSize(uiSize)
        || !(pBlock = pkAllocator->Allocate(uiSize)))
        pBlock = malloc(uiSize);
    return pBlock;
}

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);
// The engine's operator delete[].
// src: GUESS (confidence: low)
__forceinline void FreeArray_00478d30(void* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        free(pBlock);
}
// The library's runtime_error, with its constructor and destructor left as calls.
// src: GUESS (confidence: low)
class RuntimeError_00478d30
{
public:
    // src: GUESS (confidence: low) [0x00406220]
    RuntimeError_00478d30(const std::string& strMessage);
    // src: GUESS (confidence: low) [0x00406280]
    virtual ~RuntimeError_00478d30();

    int m_ai04[8];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Stream_00478d30
{
public:
    virtual void v00();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void ReadBytes(unsigned int uiSize, void* pData);
    virtual void v02();  // src: GUESS (confidence: low)
    virtual void v03();  // src: GUESS (confidence: low)
    virtual void v04();  // src: GUESS (confidence: low)
    virtual void v05();  // src: GUESS (confidence: low)
    virtual void v06();  // src: GUESS (confidence: low)
    virtual void v07();  // src: GUESS (confidence: low)
    virtual void v08();  // src: GUESS (confidence: low)
    virtual void v09();  // src: GUESS (confidence: low)
    virtual void v10();  // src: GUESS (confidence: low)
    virtual void v11();  // src: GUESS (confidence: low)
    virtual void v12();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual int GetBytesLeft();
    virtual void v14();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void Fail(const RuntimeError_00478d30& kError);

    // src: GUESS (confidence: low) [0x004795d0]
    void ReadInt(int* piValue);
};

// The program holds two copies of this text, "FDataStream ReadString error".
// src: EXE [0x009f84e4]
extern const char g_szError_009f84e4[];
// src: GUESS (confidence: low)
__forceinline RuntimeError_00478d30 MakeError_00478d30(const char* szMessage)
{
    std::string strMessage(szMessage);
    return RuntimeError_00478d30(strMessage);
}

// Gives back the length, or 0 when the stream has no such text.
// src: GUESS (confidence: low) [0x00478d30]
int __stdcall ReadString_00478d30(Stream_00478d30& kStream, std::string& strText)
{
    int iLength;
    kStream.ReadInt(&iLength);
    strText.clear();
    if (iLength > 0 && iLength <= kStream.GetBytesLeft())
    {
        char* szBuffer = (char*)AllocateArray_00478d30(iLength);
        kStream.ReadBytes(iLength, szBuffer);
        strText.assign(szBuffer, iLength);
        FreeArray_00478d30(szBuffer);
        return iLength;
    }
    if (iLength < 0 || iLength > kStream.GetBytesLeft())
    {
        RuntimeError_00478d30 kError = MakeError_00478d30(g_szError_009f84e4);
        kStream.Fail(kError);
    }
    return 0;
}
