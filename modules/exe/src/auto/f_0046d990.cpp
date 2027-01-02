// c5d-cflags: -/EHsc +/GS-
// c5d-review: the functions named Draft_ are not finished and have no row; they stay because they call functions of this file.
// c5d-review: an aligned local that nothing uses gives a function the original's aligned frame.
// c5d-review: the wide string's assignment is declared under an own name with __declspec(noalias): the original's
// whole-program build saw that it doesn't keep the string's address, and holds the text in a register.
// c5d-review: #pragma comment keeps the functions, which only other files call.
// FireWorks' functions for whole files (FFileIO.cpp): delete, move and copy.
#include <windows.h>
#include <stdlib.h>

// The original has this file's name once per use.
// src: EXE [0x009f8e90]
extern const char g_szFile_009f8e90[];
// src: EXE [0x009f8ea0]
extern const char g_szFile_009f8ea0[];
// src: EXE [0x009f8ec0]
extern const char g_szFile_009f8ec0[];
// src: EXE [0x009f8ee0]
extern const char g_szFile_009f8ee0[];
// src: GUESS (confidence: medium) [0x0048f9b0]
void ReportLastError_0048f9b0(const char* szFile, int iLine, const char* szText);

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);

// The header of a string's text, narrow or wide.
// src: SDK (FString.h)
struct StringData_0046ccc0
{
    int m_iAllocLength;
    int m_iDataLength;
    unsigned short m_bLocked;
    unsigned short m_bFixed;
};
// src: SDK [0x060274cc]
extern "C" StringData_0046ccc0 s_FStringWInitData;
// src: GUESS (confidence: medium) [0x060274d8]
extern wchar_t* g_wszEmpty_00489900;
// src: GUESS (confidence: medium) [0x060274bc]
extern "C" StringData_0046ccc0 s_kEmpty_0040a570;
// src: GUESS (confidence: medium) [0x060274c8]
extern char g_empty_00435a30;

// Gives a string's memory back, unless it is the shared empty one or room that somebody else owns.
// src: GUESS (confidence: low)
__forceinline void ReleaseText_0046d990(StringData_0046ccc0* pkData, const StringData_0046ccc0* pkEmpty)
{
    if (pkData && pkData != pkEmpty && pkData->m_bFixed == 0)
    {
        if (!TryFreeSmallObject_0045dc20(pkData))
            free(pkData);
    }
}

// FireWorks' wide string.
// src: SDK (FString.h)
class FStringW_0046d990
{
public:
    // src: SDK (FString.h)
    __forceinline FStringW_0046d990() { m_szText = (wchar_t*)&g_wszEmpty_00489900; }
    // src: SDK (FString.h)
    __forceinline ~FStringW_0046d990() { ReleaseText_0046d990((StringData_0046ccc0*)m_szText - 1, &s_FStringWInitData); }
    // src: SDK (FString.h) [0x0045e2e0]
    __declspec(noalias) void Assign(const wchar_t* szText);
    // src: SDK (FString.h)
    __forceinline void Replace(wchar_t cOld, wchar_t cNew)
    {
        wchar_t* pwc = m_szText;
        wchar_t* pwcEnd = pwc + ((StringData_0046ccc0*)pwc - 1)->m_iDataLength;
        for (; pwc < pwcEnd; ++pwc)
        {
            if (*pwc == cOld)
                *pwc = cNew;
        }
    }
    // src: SDK (FString.h)
    __forceinline operator const wchar_t*() const { return m_szText; }

private:
    wchar_t* m_szText;  // src: SDK (FString.h)
};
// src: SDK (FString.h)
struct String_00464ce0;
// Room for a path next to a string.
// src: SDK (FString.h)
struct Buffer_00464ce0
{
    // src: SDK (FString.h) [0x00464ce0]
    Buffer_00464ce0(String_00464ce0& kString);

    StringData_0046ccc0 m_kData;     // src: SDK (FString.h)
    wchar_t m_awcText[MAX_PATH + 1];  // src: SDK (FString.h)
};

// Told about everything that happens to files.
// src: GUESS (confidence: low)
class File_0046ccc0;
// src: GUESS (confidence: low)
class FileWatcher_00490bf0
{
public:
    // src: GUESS (confidence: low) [0x00490bf0]
    int __cdecl Notify(int iEvent, File_0046ccc0* pkFile, ...);
};
// src: GUESS (confidence: low) [0x060274f0]
extern FileWatcher_00490bf0* g_pkFileWatcher_060274f0;

// Deletes a file; gives 1 if that failed.
// src: GUESS (confidence: medium) [0x0046db20]
int DeleteFileWide_0046db20(const wchar_t* szFile);
// src: GUESS (confidence: low)
int Draft_0046db20(const wchar_t* szFile)
{
    FStringW_0046d990 strFile;
    Buffer_00464ce0 kRoom((String_00464ce0&)strFile);
    strFile.Assign(szFile);
    strFile.Replace(L'/', L'\\');
    int iError;
    if (DeleteFileW(strFile))
        iError = 0;
    else
    {
        ReportLastError_0048f9b0(g_szFile_009f8ea0, 0x96d, 0);
        iError = 1;
    }
    if (g_pkFileWatcher_060274f0 && iError)
        g_pkFileWatcher_060274f0->Notify(1, 0, szFile, iError);
    return iError;
}
#pragma comment(linker, "/include:?Draft_0046db20@@YAHPB_W@Z")

// Moves a file; gives 1 if that failed.
// src: GUESS (confidence: medium) [0x0046dc00]
int MoveFileWide_0046dc00(const wchar_t* szFrom, const wchar_t* szTo);

// Copies a file; gives 1 if that failed.
// src: GUESS (confidence: medium) [0x0046dd30]
int CopyFileWide_0046dd30(const wchar_t* szFrom, const wchar_t* szTo, bool bOverwrite)
{
    FStringW_0046d990 strFrom;
    Buffer_00464ce0 kFromRoom((String_00464ce0&)strFrom);
    FStringW_0046d990 strTo;
    Buffer_00464ce0 kToRoom((String_00464ce0&)strTo);
    strFrom.Assign(szFrom);
    strFrom.Replace(L'/', L'\\');
    strTo.Assign(szTo);
    strTo.Replace(L'/', L'\\');
    int iError;
    if (CopyFileW(strFrom, strTo, !bOverwrite))
        iError = 0;
    else
    {
        ReportLastError_0048f9b0(g_szFile_009f8ee0, 0xa83, 0);
        iError = 1;
    }
    return iError;
}

// FireWorks' narrow string.
// src: SDK (FString.h)
class FStringRef_0040a6b0
{
public:
    // src: SDK (FString.h) [0x0040a6b0]
    void Release();
};
// src: GUESS (confidence: low)
class Text_00422de0
{
public:
    // src: SDK (FString.h) [0x00422de0]
    Text_00422de0& operator=(const char* szText);
};
// src: SDK (FString.h)
class FStringA_0046e640
{
public:
    // The drive of a path, with its colon.
    // src: SDK (FString.h) [0x0045ebe0]
    void ExtractDriveLetter(FStringA_0046e640& strDrive) const;
};
// src: SDK (FString.h)
class FStringA_0046d990
{
public:
    // src: SDK (FString.h)
    __forceinline FStringA_0046d990() : m_szText(&g_empty_00435a30) {}
    // src: SDK (FString.h)
    __forceinline ~FStringA_0046d990()
    {
        ReleaseText_0046d990((StringData_0046ccc0*)m_szText - 1, &s_kEmpty_0040a570);
        m_szText = &g_empty_00435a30;
    }
    // src: SDK (FString.h)
    __forceinline void Replace(char cOld, char cNew)
    {
        char* pcEnd = m_szText + ((StringData_0046ccc0*)m_szText - 1)->m_iDataLength;
        for (char* pc = m_szText; pc < pcEnd; ++pc)
        {
            if (*pc == cOld)
                *pc = cNew;
        }
    }
    // src: SDK (FString.h)
    __forceinline operator const char*() const { return m_szText; }

    char* m_szText;  // src: SDK (FString.h)
};
// Room for a path next to a string.
// src: SDK (FString.h)
struct Room_0046d990
{
    // src: SDK (FString.h)
    __forceinline Room_0046d990(FStringA_0046d990& str)
    {
        m_kData.m_bLocked = 0;
        m_kData.m_bFixed = 1;
        m_kData.m_iAllocLength = MAX_PATH;
        m_kData.m_iDataLength = 0;
        m_acText[0] = 0;
        ((FStringRef_0040a6b0&)str).Release();
        str.m_szText = (char*)(&m_kData + 1);
    }

    StringData_0046ccc0 m_kData;  // src: SDK (FString.h)
    char m_acText[MAX_PATH];      // src: SDK (FString.h)
};

// Deletes a file; gives 1 if that failed.
// src: GUESS (confidence: medium) [0x0046d990]
int DeleteFile_0046d990(const char* szFile)
{
    FStringA_0046d990 strPath;
    Room_0046d990 kPathRoom(strPath);
    FStringA_0046d990 strDrive;
    Room_0046d990 kDriveRoom(strDrive);
    (Text_00422de0&)strPath = szFile;
    strPath.Replace('/', '\\');
    ((const FStringA_0046e640&)strPath).ExtractDriveLetter((FStringA_0046e640&)strDrive);
    int iError;
    if (DeleteFileA(strPath))
        iError = 0;
    else
    {
        ReportLastError_0048f9b0(g_szFile_009f8e90, 0x957, 0);
        iError = 1;
    }
    if (g_pkFileWatcher_060274f0 && iError)
        g_pkFileWatcher_060274f0->Notify(1, 0, szFile, iError);
    return iError;
}
#pragma comment(linker, "/include:?DeleteFile_0046d990@@YAHPBD@Z")
// Only a stand-in for the functions that call these; its frame is aligned like the real ones'.
// src: GUESS (confidence: low)
struct Aligned_0046d990
{
    // src: GUESS (confidence: low)
    Aligned_0046d990();
    __declspec(align(8)) char m_ac00[16];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__declspec(dllexport) int CallFiles_0046d990(const wchar_t* szFrom, const wchar_t* szTo, bool bOverwrite)
{
    Aligned_0046d990 kFrame;
    return DeleteFileWide_0046db20(szFrom) + MoveFileWide_0046dc00(szFrom, szTo) + CopyFileWide_0046dd30(szFrom, szTo, bOverwrite);
}
