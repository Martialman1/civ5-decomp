// c5d-cflags: -/EHsc
// c5d-review: the exported caller only stands in for the real one; its aligned local lets the function know
// that the stack is aligned. The two sizes are in a struct with an unused member,
// because the original's frame has four more bytes than they need.
// Gets the user's name on this computer and the computer's name, with an @ between.
#include <windows.h>
#include <string.h>

// src: GUESS (confidence: low) [0x0048f9b0]
void ReportLastError_0048f9b0(const char* szFile, int iLine, const char* szFunction);

// src: GUESS (confidence: low) [0x0048fc40]
__declspec(noinline) bool GetUserAtComputer_0048fc40(char* szName)
{
    // src: GUESS (confidence: low)
    struct Sizes
    {
        int m_iUnused;     // src: GUESS (confidence: low)
        DWORD m_uiSize;    // src: GUESS (confidence: low)
        DWORD m_uiLeft;    // src: GUESS (confidence: low)
    } kSizes;
    kSizes.m_uiSize = 0x111;
    bool bDone = GetUserNameA(szName, &kSizes.m_uiSize) == 1;
    if (bDone)
    {
        const unsigned int uiLength = strnlen(szName, kSizes.m_uiSize);
        if (uiLength < 0x10f)
        {
            char* const szHost = &szName[uiLength + 1];
            szName[uiLength] = '@';
            szName[uiLength + 1] = '\0';
            kSizes.m_uiLeft = 0x10f - uiLength;
            bDone = GetComputerNameA(szHost, &kSizes.m_uiLeft) == 1;
        }
        else
            bDone = false;
    }
    if (!bDone)
        ReportLastError_0048f9b0("..\\FUser.cpp", 0x66, "FGetUserName");
    return bDone;
}

// src: GUESS (confidence: low)
__declspec(dllexport) bool NameCaller_0048fc40(char* szName)
{
    __declspec(align(8)) int iUnused = 0;
    return GetUserAtComputer_0048fc40(szName);
}
