// c5d-cflags: -/EHsc +/GS-
// Goes to the program's own folder.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

// src: GUESS (confidence: low)
bool TryFreeSmallObject_0045dc20(void* pBlock);

// Gives a block back to where it came from.
// src: GUESS (confidence: low)
__forceinline void FireFree_004669b0(void* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        free(pBlock);
}

// The header of a string's text.
// src: SDK (FString.h)
struct StringData_004669b0
{
    int m_iAllocLength;         // src: SDK (FString.h)
    int m_iDataLength;          // src: SDK (FString.h)
    unsigned short m_bLocked;   // src: SDK (FString.h)
    unsigned short m_bFixed;    // src: SDK (FString.h)
};
// src: SDK [0x060274bc]
extern "C" StringData_004669b0 s_FStringAInitData;

// FireWorks' narrow string (FString.h); only what this file needs.
// src: SDK (FString.h)
class FStringA
{
public:
    // Lends out a string's buffer for as long as it lives.
    // src: SDK (FString.h)
    class FBuffer
    {
    public:
        // The constructor of f_0045e470.cpp with its body in place; it has one argument less here because that file
        // holds the other one.
        // src: SDK (FString.h)
        __forceinline FBuffer(FStringA& str, int iMinBufLength) : m_kString(str)
        {
            m_bNullTerminated = true;
            m_iLength = iMinBufLength;
            m_pszBuffer = str.GetBuffer_004669b0(iMinBufLength);
        }
        // src: SDK (FString.h) [0x0045e4c0]
        ~FBuffer();
        // src: SDK (FString.h)
        __forceinline operator char*() const { return m_pszBuffer; }

        bool m_bNullTerminated;  // src: GUESS (confidence: medium)
        FStringA& m_kString;     // src: GUESS (confidence: medium)
        int m_iLength;           // src: GUESS (confidence: medium)
        char* m_pszBuffer;       // src: SDK (FString.h)
    };

    // src: SDK (FString.h)
    __forceinline char* GetBuffer_004669b0(int iMinBufLength)
    {
        if (GetData_004669b0()->m_bLocked == 0)
        {
            if (iMinBufLength > GetData_004669b0()->m_iAllocLength)
            {
                const int iLength = GetData_004669b0()->m_iDataLength;
                SetLength(iMinBufLength);
                GetData_004669b0()->m_iDataLength = iLength;
            }
            GetData_004669b0()->m_bLocked = 1;
            return m_pszString;
        }
        return 0;
    }

protected:
    // src: SDK (FString.h)
    __forceinline StringData_004669b0* GetData_004669b0() const { return (StringData_004669b0*)m_pszString - 1; }
    // src: SDK (FString.h) [0x00460580]
    void SetLength(size_t iLength);

    char* m_pszString;  // src: SDK (FString.h)
};

// A string that is a local variable.
// src: GUESS (confidence: low)
class String_004669b0 : public FStringA
{
public:
    // src: SDK (FString.h)
    __forceinline String_004669b0() { m_pszString = (char*)(&s_FStringAInitData + 1); }
    // src: SDK (FString.h)
    int GetLength() const { return GetData_004669b0()->m_iDataLength; }
    // src: SDK (FString.h)
    const char* c_str() const { return m_pszString; }
    // src: SDK (FString.h)
    __forceinline ~String_004669b0()
    {
        StringData_004669b0* pkData = GetData_004669b0();
        if (pkData && pkData != &s_FStringAInitData && !pkData->m_bFixed)
        {
            FireFree_004669b0(pkData);
        }
    }
};

// The names that two of the string's functions have in other files.
// src: GUESS (confidence: low)
class FStringRef_0040a6b0
{
public:
    // src: SDK (FString.h) [0x0040a6b0]
    void Release();
};
// src: GUESS (confidence: low)
class String_0045d900
{
public:
    // Cuts a path down to its folder.
    // src: GUESS (confidence: medium) [0x00465e10]
    void CutToFolder();
};
// Gives a string some room of its own on the stack.
// src: SDK (FString.h)
template <int SIZE> class FixedBuffer_004669b0
{
public:
    // src: SDK (FString.h)
    __forceinline FixedBuffer_004669b0(FStringA& kString)
    {
        m_kData.m_bLocked = 0;
        m_kData.m_bFixed = 1;
        m_kData.m_iAllocLength = SIZE;
        m_kData.m_iDataLength = 0;
        m_szText[0] = 0;
        ((FStringRef_0040a6b0&)kString).Release();
        *(char**)&kString = m_szText;
    }

    StringData_004669b0 m_kData;  // src: SDK (FString.h)
    char m_szText[SIZE];          // src: SDK (FString.h)
};

// The base part of the application.
// src: GUESS (confidence: low)
class Base_0049cd90
{
public:
    // src: GUESS (confidence: low) [0x004669b0]
    void Init_004669b0(bool bGoToFolder);
};

void Base_0049cd90::Init_004669b0(bool bGoToFolder)
{
    if (bGoToFolder)
    {
        String_004669b0 strFolder;
        FixedBuffer_004669b0<MAX_PATH> kRoom(strFolder);
        GetModuleFileNameA(0, FStringA::FBuffer(strFolder, MAX_PATH), MAX_PATH);
        ((String_0045d900&)strFolder).CutToFolder();
        if (strFolder.GetLength() != 0)
            SetCurrentDirectoryA(strFolder.c_str());
    }
}
