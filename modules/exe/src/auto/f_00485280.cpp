// c5d-cflags: -/EHsc
// c5d-review: the #pragma at the end keeps Load in the link. Parse is also in f_00485360.cpp, where it gives an int; its caller
// shows that it gives a bool.
// Reads a table of strings from a file of comma-separated text.
#include <stdlib.h>
#include <string.h>
#include "FSmallObjectAllocator.h"

// The shared empty text.
// src: GUESS (confidence: medium) [0x060274c8]
extern char g_empty_00435a30;
// src: GUESS (confidence: low) [0x060274d8]
extern wchar_t g_wszEmpty_00489900[];
// src: GUESS (confidence: low)
struct WideText_00485280
{
    // src: GUESS (confidence: low)
    __forceinline WideText_00485280() { m_pwszText = g_wszEmpty_00489900; }
    wchar_t* m_pwszText;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Name_00485280
{
    // src: GUESS (confidence: low)
    __forceinline Name_00485280() { m_pszText = &g_empty_00435a30; }
    char* m_pszText;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Buffer_00485280
{
public:
    // src: GUESS (confidence: low) [0x00464ce0]
    Buffer_00485280(WideText_00485280& kString);
    int m_ai00[0x86];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00a1a3b4]
class FileBase_00485280
{
public:
    // src: GUESS (confidence: low)
    __forceinline FileBase_00485280() : m_kBuffer(m_kName)
    {
        m_hFile = 0;
        m_i0c = 0;
    }
    // src: GUESS (confidence: low) [0x00444310]
    virtual ~FileBase_00485280();
    int m_i04;                  // src: GUESS (confidence: low)
    void* m_hFile;              // src: GUESS (confidence: low)
    int m_i0c;                  // src: GUESS (confidence: low)
    WideText_00485280 m_kName;  // src: GUESS (confidence: low)
    Buffer_00485280 m_kBuffer;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;      // src: GUESS (confidence: low)
    int m_i230;                 // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class PackedFile_00485280 : public FileBase_00485280
{
public:
    // src: GUESS (confidence: low)
    __forceinline PackedFile_00485280()
    {
        m_i238 = 0;
        m_i23c = 0;
        m_i234 = 0;
    }
    // src: GUESS (confidence: low)
    virtual ~PackedFile_00485280();
    // src: GUESS (confidence: medium) [0x00461c10]
    int Open(const char* szName, int iMode, int iA, int iB);
    int m_i234;  // src: GUESS (confidence: low)
    int m_i238;  // src: GUESS (confidence: low)
    int m_i23c;  // src: GUESS (confidence: low)
};
class TextFile_00485280;
// The text file's functions by the names they have in its own file.
// src: GUESS (confidence: low)
class TextFile_00483610
{
public:
    // src: GUESS (confidence: low) [0x00483610]
    void Start(bool bWrite, int iEncoding);
};
// A file of text lines.
// src: GUESS (confidence: low) [0x00a1a5d0]
class TextFile_00485280 : public PackedFile_00485280
{
public:
    // src: GUESS (confidence: low)
    __forceinline TextFile_00485280()
    {
        m_i240 = 0;
        m_i244 = 0;
        m_i250 = 0;
        m_i254 = 0;
    }
    // src: GUESS (confidence: low) [0x004678b0]
    virtual ~TextFile_00485280();
    // src: GUESS (confidence: low)
    void Start(bool bWrite) { ((TextFile_00483610*)this)->Start(bWrite, 0); }
    int m_i240;                   // src: GUESS (confidence: low)
    int m_i244;                   // src: GUESS (confidence: low)
    Name_00485280 m_strName;      // src: GUESS (confidence: low)
    WideText_00485280 m_strPath;  // src: GUESS (confidence: low)
    int m_i250;                   // src: GUESS (confidence: low)
    int m_i254;                   // src: GUESS (confidence: low)
};

// FireWorks' operator new: small blocks from the small-object allocator, the rest from malloc.
// src: GUESS (confidence: low)
__forceinline void* FireMalloc_00485280(size_t uiSize)
{
    if (uiSize == 0)
        uiSize = 1;
    FSmallObjectAllocator* pAllocator = GetSmallObjectAllocator(1);
    void* p;
    if (!pAllocator || pAllocator->m_bDisabled || !pAllocator->GetAllocatorForSize(uiSize)
        || !(p = pAllocator->Allocate(uiSize)))
        p = malloc(uiSize);
    return p;
}

// FireWorks' narrow string (FString.h); only what this file needs.
// src: SDK (FString.h)
class String_00485280
{
public:
    // src: SDK (FString.h)
    int GetLength() const { return ((const int*)m_pszString)[-2]; }
    // src: SDK (FString.h)
    const char* c_str() const { return m_pszString; }

private:
    const char* m_pszString;  // src: SDK (FString.h)
};

// The table under the name that f_004850f0.cpp gives it.
// src: GUESS (confidence: low)
class Value_004850f0
{
public:
    // src: GUESS (confidence: low) [0x004850f0]
    void Reset();
};

// A table read from comma-separated text.
// src: GUESS (confidence: low)
struct StringGrid_00485160
{
    // src: GUESS (confidence: medium) [0x00485280]
    bool Load(const char* szFile);
    // src: GUESS (confidence: medium) [0x00485360]
    bool Parse(const String_00485280& strText);
    // src: GUESS (confidence: low) [0x004856a0]
    void AllocateCells();
    // src: GUESS (confidence: medium)
    void SetCell(int iRow, int iColumn, int iOffset)
    {
        const int iCell = m_usNumColumns * iRow + iColumn;
        switch (m_ucCellSize)
        {
        case 1:
            ((unsigned char*)m_pCells)[iCell] = (unsigned char)iOffset;
            break;
        case 2:
            ((unsigned short*)m_pCells)[iCell] = (unsigned short)iOffset;
            break;
        case 4:
            ((unsigned int*)m_pCells)[iCell] = iOffset;
            break;
        }
    }

    bool m_bNullIfMissing;          // +0x00, src: GUESS (confidence: low)
    char m_pad01[1];
    unsigned short m_usNumRows;     // +0x02, src: GUESS (confidence: low)
    unsigned short m_usNumColumns;  // +0x04, src: GUESS (confidence: low)
    char m_pad06[2];
    char* m_pStrings;               // +0x08, src: GUESS (confidence: low)
    unsigned int m_uiStringsSize;   // +0x0c, src: GUESS (confidence: low)
    int m_iBufferSize;              // +0x10, src: GUESS (confidence: medium)
    char m_pad14[2];
    unsigned char m_ucCellSize;     // +0x16, src: GUESS (confidence: low)
    char m_pad17[1];
    void* m_pCells;                 // +0x18, src: GUESS (confidence: low)
};

bool StringGrid_00485160::Parse(const String_00485280& strText)
{
    ((Value_004850f0*)this)->Reset();
    m_uiStringsSize = strText.GetLength();
    // Offset 0 stands for an empty cell, so the text starts at 1.
    m_pStrings = (char*)FireMalloc_00485280(m_uiStringsSize + 2);
    strncpy(m_pStrings + 1, strText.c_str(), m_uiStringsSize);
    m_pStrings[m_uiStringsSize + 1] = 0;
    m_pStrings[0] = 0;
    for (int iPass = 0; iPass < 2; ++iPass)
    {
        bool bQuoted = false;
        const bool bCount = iPass == 0;
        int i = 1;
        const int iEnd = m_uiStringsSize + 1;
        int iColumn = 0;
        int iRow = 0;
        if (!bCount)
        {
            AllocateCells();
            SetCell(0, 0, 1);
        }
        for (; i < iEnd; ++i)
        {
            if (m_pStrings[i] == '"')
            {
                if (!bCount)
                {
                    m_pStrings[i] = 0;
                    if (!bQuoted)
                        SetCell(iRow, iColumn, i + 1);
                }
                bQuoted = !bQuoted;
            }
            else if (m_pStrings[i] == ',' && !bQuoted)
            {
                ++iColumn;
                if (!bCount)
                {
                    SetCell(iRow, iColumn, i + 1);
                    m_pStrings[i] = 0;
                }
            }
            else if (m_pStrings[i] == '\n' && !bQuoted)
            {
                if (!bCount)
                {
                    for (int iMissing = iColumn + 1; iMissing < m_usNumColumns; ++iMissing)
                        SetCell(iRow, iMissing, -1);
                }
                else
                    m_usNumColumns = __max(m_usNumColumns, iColumn + 1);
                iColumn = 0;
                ++iRow;
                // Empty lines are skipped: the next row starts after the last of them.
                while (i < iEnd && m_pStrings[i] == '\n')
                {
                    if (!bCount)
                    {
                        m_pStrings[i] = 0;
                        SetCell(iRow, 0, i + 1);
                    }
                    ++i;
                }
                if (i < iEnd)
                    --i;
            }
            if (m_pStrings[i] == '\r')
                m_pStrings[i] = '\n';
        }
        if (bCount)
        {
            m_usNumColumns = __max(m_usNumColumns, iColumn + 1);
            m_usNumRows = iRow + 1;
        }
    }
    m_iBufferSize = m_uiStringsSize + 2;
    return m_usNumRows != 0 && m_usNumColumns != 0;
}

bool StringGrid_00485160::Load(const char* szFile)
{
    TextFile_00485280 kFile;
    const int iError = kFile.Open(szFile, 1, 0, 0);
    if (iError == 0)
        kFile.Start(false);
    if (iError != 0)
        return false;
    return Parse((const String_00485280&)kFile.m_strName);
}
#pragma comment(linker, "/include:?Load@StringGrid_00485160@@QAE_NPBD@Z")
