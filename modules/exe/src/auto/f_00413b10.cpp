// c5d-cflags: -/EHsc +/Oy- +/GS-
// c5d-review: the bit search is inline assembly and the loads have a compiler barrier, both as in TBB's own headers; the
// c5d-review: exported CallSubscript_00414710 only stands in for another caller, which gives the lookup its aligned frame.
// Keeps the files of the player's subscribed mods: tells how far a download is, and when it is done writes the file
// into the mods' folder and marks it in the mods' database.
#include <windows.h>
#include <intrin.h>
#include <malloc.h>
#include <stdarg.h>
#include <stdio.h>
#include "Database/Connection.h"
#include "Database/Results.h"
#include "FSmallObjectAllocator.h"

typedef unsigned __int64 UGCHandle_t;  // src: LIB

// src: LIB
class SteamID_00413b10
{
public:
    // src: LIB
    SteamID_00413b10() : m_unLow(0), m_unHigh(0) {}

private:
    unsigned int m_unLow;   // src: GUESS (confidence: low)
    unsigned int m_unHigh;  // src: GUESS (confidence: low)
};

// Steamworks.
// src: LIB
class ISteamRemoteStorage
{
public:
    virtual void Unused00() = 0;  // src: GUESS (confidence: low)
    virtual void Unused04() = 0;  // src: GUESS (confidence: low)
    virtual void Unused08() = 0;  // src: GUESS (confidence: low)
    virtual void Unused0c() = 0;  // src: GUESS (confidence: low)
    virtual void Unused10() = 0;  // src: GUESS (confidence: low)
    virtual void Unused14() = 0;  // src: GUESS (confidence: low)
    virtual void Unused18() = 0;  // src: GUESS (confidence: low)
    virtual void Unused1c() = 0;  // src: GUESS (confidence: low)
    virtual void Unused20() = 0;  // src: GUESS (confidence: low)
    virtual void Unused24() = 0;  // src: GUESS (confidence: low)
    virtual void Unused28() = 0;  // src: GUESS (confidence: low)
    virtual void Unused2c() = 0;  // src: GUESS (confidence: low)
    virtual void Unused30() = 0;  // src: GUESS (confidence: low)
    virtual void Unused34() = 0;  // src: GUESS (confidence: low)
    virtual void Unused38() = 0;  // src: GUESS (confidence: low)
    virtual void Unused3c() = 0;  // src: GUESS (confidence: low)
    virtual void Unused40() = 0;  // src: GUESS (confidence: low)
    virtual void Unused44() = 0;  // src: GUESS (confidence: low)
    virtual bool GetUGCDownloadProgress(UGCHandle_t hContent, int* pnBytesDownloaded, int* pnBytesExpected) = 0;  // src: LIB
    // src: LIB
    virtual bool GetUGCDetails(UGCHandle_t hContent, unsigned int* pnAppID, char** ppchName, int* pnFileSizeInBytes,
                               SteamID_00413b10* pSteamIDOwner) = 0;
    virtual int UGCRead(UGCHandle_t hContent, void* pvData, int cubDataToRead) = 0;  // src: LIB
    virtual int GetCachedUGCCount() = 0;                                             // src: LIB
    virtual UGCHandle_t GetCachedUGCHandle(int iCachedContent) = 0;                  // src: LIB
};
// src: LIB [0x00939e4c]
extern "C" __declspec(dllimport) ISteamRemoteStorage* SteamRemoteStorage();

void Throw_004094e0(int iError);  // src: LIB (TBB throw_exception) [0x00406540]

// src: GUESS (confidence: low)
struct Subscription_00413e50
{
    bool m_bUsed;                          // src: GUESS (confidence: low)
    unsigned __int64 m_ulPublishedFileId;  // src: GUESS (confidence: high)
    unsigned __int64 m_ulDownloadHandle;   // src: GUESS (confidence: high)
};

// src: LIB (TBB __TBB_machine_lg)
__forceinline unsigned int Log2_00414710(unsigned __int64 number)
{
    unsigned int result;
    __asm
    {
        bsr eax, number
        mov result, eax
    }
    return result;
}

// src: LIB (TBB __TBB_load_with_acquire)
template <typename T>
__forceinline T LoadWithAcquire_00413b10(const volatile T& location)
{
    T value = location;
    _ReadWriteBarrier();
    return value;
}

// src: LIB (TBB concurrent_vector)
class Vector_00413b10
{
public:
    // src: LIB
    struct segment_t
    {
        void* array;  // src: LIB
    };
    // src: LIB
    static unsigned int segment_base(unsigned int k) { return (1u << k) & ~1u; }
    // src: LIB
    static unsigned int segment_base_index_of(unsigned int& index)
    {
        unsigned int k = Log2_00414710(index | 1);
        index -= segment_base(k);
        return k;
    }
    // src: LIB
    unsigned int internal_capacity() const
    {
        segment_t* s = my_segment;
        unsigned int u = s == my_storage ? 3 : 32;
        unsigned int k = 0;
        while (k < u && s[k].array > (void*)0x3f)
            ++k;
        return segment_base(k);
    }
    // src: LIB
    unsigned int size() const
    {
        unsigned int sz = my_early_size;
        unsigned int cp = internal_capacity();
        return cp < sz ? cp : sz;
    }
    // src: LIB [0x00414710]
    __declspec(noinline) Subscription_00413e50& internal_subscript_with_exceptions(unsigned int index) const
    {
        if (index >= LoadWithAcquire_00413b10(my_early_size))
            Throw_004094e0(4);
        unsigned int j = index;
        unsigned int k = segment_base_index_of(j);
        if (LoadWithAcquire_00413b10(my_segment) == (segment_t*)my_storage && k >= 3)
            Throw_004094e0(5);
        void* array = LoadWithAcquire_00413b10(my_segment)[k].array;
        if (array <= (void*)0x3f)
            Throw_004094e0(6);
        return static_cast<Subscription_00413e50*>(array)[j];
    }

    int my_allocator;                        // src: LIB
    void* vector_allocator_ptr;              // src: LIB
    unsigned int my_first_block;             // src: LIB
    volatile unsigned int my_early_size;     // src: LIB
    segment_t* volatile my_segment;          // src: LIB
    segment_t my_storage[3];                 // src: LIB
};

// src: GUESS (confidence: low) [0x004147a0]
static void FormatPath(wchar_t* szOut, const wchar_t* szFormat, ...)
{
    va_list pArguments;
    va_start(pArguments, szFormat);
    vswprintf_s(szOut, MAX_PATH, szFormat, pArguments);
    va_end(pArguments);
}

// FireWorks' operator new: small blocks come from its own allocator.
// src: GUESS (confidence: low)
__forceinline void* Allocate_00413b10(size_t uiSize)
{
    if (uiSize == 0)
        uiSize = 1;
    FSmallObjectAllocator* pkAllocator = GetSmallObjectAllocator(1);
    void* pBlock;
    if (!pkAllocator || pkAllocator->m_bDisabled || !pkAllocator->FindAllocatorForSize(uiSize)
        || !(pBlock = pkAllocator->Allocate(uiSize)))
        pBlock = malloc(uiSize);
    return pBlock;
}

// src: GUESS (confidence: low)
struct Id_00766db0
{
    UGCHandle_t m_ulId;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct ModsDb_00413b10
{
    int m_ai00[15];                // src: GUESS (confidence: low)
    Database::Connection m_kDb;    // +0x3c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Friends_00766db0
{
public:
    // src: GUESS (confidence: low) [0x00413b10]
    bool Find(const Id_00766db0& kId, int* piFirst, int* piSecond);

    int m_ai00[10];              // src: GUESS (confidence: low)
    ModsDb_00413b10* m_pkOwner;  // +0x28, src: GUESS (confidence: low)
    Vector_00413b10 m_kFiles;    // +0x2c, src: GUESS (confidence: low)
    bool m_bNeeded;              // +0x4c, src: GUESS (confidence: low)
    wchar_t m_szFolder[260];     // +0x4e, src: GUESS (confidence: low)
};

bool Friends_00766db0::Find(const Id_00766db0& kId, int* piFirst, int* piSecond)
{
    *piFirst = 0;
    *piSecond = 0;
    bool bDone = false;
    if (SteamRemoteStorage()->GetUGCDownloadProgress(kId.m_ulId, piFirst, piSecond))
        return true;
    const int iFiles = SteamRemoteStorage()->GetCachedUGCCount();
    for (int i = 0; i < iFiles; ++i)
    {
        if (SteamRemoteStorage()->GetCachedUGCHandle(i) == kId.m_ulId)
            bDone = true;
    }
    if (bDone)
    {
        for (unsigned int ui = 0; ui < m_kFiles.size(); ++ui)
        {
            Subscription_00413e50& kFile = m_kFiles.internal_subscript_with_exceptions(ui);
            if (kFile.m_ulDownloadHandle == kId.m_ulId)
            {
                kFile.m_bUsed = false;
                kFile.m_ulDownloadHandle = 0;
            }
        }
        unsigned int uiApp;
        char* szName = 0;
        int iSize = 0;
        SteamID_00413b10 kOwner;
        if (SteamRemoteStorage()->GetUGCDetails(kId.m_ulId, &uiApp, &szName, &iSize, &kOwner))
        {
            wchar_t szPath[260] = { 0 };
            wchar_t szWide[260] = { 0 };
            MultiByteToWideChar(CP_UTF8, 0, szName, -1, szWide, 260);
            FormatPath(szPath, L"%s%s", m_szFolder, szWide);
            HANDLE hFile = CreateFileW(szPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                                       FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
            void* pData = Allocate_00413b10(iSize);
            memset(pData, 0, iSize);
            const int iRead = SteamRemoteStorage()->UGCRead(kId.m_ulId, pData, iSize);
            DWORD uiWritten = 0;
            WriteFile(hFile, pData, iRead, &uiWritten, NULL);
            CloseHandle(hFile);
            Database::Connection& kDb = m_pkOwner->m_kDb;
            Database::Results kResults;
            if (kDb.Execute(kResults, "UPDATE SteamWorkshopSubscribedFiles SET State = \"Downloaded\" WHERE FileName = ?;", -1))
            {
                kResults.Bind(1, szName, true);
                kResults.Execute();
            }
        }
    }
    return false;
}

// Only a stand-in for another caller.
// src: GUESS (confidence: low)
__declspec(dllexport) void* CallSubscript_00414710(const Vector_00413b10* pkVector, unsigned int uiIndex)
{
    return &pkVector->internal_subscript_with_exceptions(uiIndex);
}
