// c5d-cflags: -/EHsc -/GL -/GS +/GS- -/arch:SSE2 +/arch:SSE
// c5d-review: noalias on list and version helpers keeps the order of the stores around their calls.
// c5d-review: UseNumbers only makes the compiler count more temporaries, which decides the order of the operands in an address.
// Finds out which leaderboard a game belongs to: the one of its rules, or that of the custom game of an active mod which
// allows for leaderboards and doesn't need more than the other active mods. Answers false when mods are active, but none
// of them is such a mod.
#include <new>
#include <string>
#include <string.h>
#include "Database/Connection.h"
#include "Database/Results.h"

// Only names for the compiler to number: it orders the operands of an address by these numbers, and the original's accessors,
// which are in line there, use up more of them than the ones in this file.
// src: GUESS (confidence: low)
__forceinline void UseNumbers_004b05a0(int i)
{
    const int i0 = i, i1 = i0, i2 = i1, i3 = i2, i4 = i3, i5 = i4, i6 = i5, i7 = i6, i8 = i7, i9 = i8;
    const int j0 = i9, j1 = j0, j2 = j1, j3 = j2, j4 = j3, j5 = j4, j6 = j5, j7 = j6, j8 = j7, j9 = j8;
}

// src: GUESS (confidence: low) [0x0045e060]
void FStringFree(void* pBlock);
// src: GUESS (confidence: low) [0x0045e0a0]
void* FireMalloc_007b5530(unsigned int uiSize);
// src: GUESS (confidence: low) [0x004af290]
void Format_007747f0(char* szOut, const char* szFormat, ...);
// src: EXE [0x00946370]
extern const char g_szGuid_00946370[];
// src: EXE [0x009463b4]
extern const char g_szGuid_009463b4[];
// src: EXE [0x00946420]
extern const char g_szEntryQuery_00946420[];
// src: GUESS (confidence: low)
struct Guid_004b05a0
{
    // src: GUESS (confidence: low)
    __forceinline void Print(char* szOut, const char* szFormat) const
    {
        Format_007747f0(szOut, szFormat, m_uiData1, m_usData2, m_usData3,
                        m_aucData4[0], m_aucData4[1], m_aucData4[2], m_aucData4[3], m_aucData4[4], m_aucData4[5],
                        m_aucData4[6], m_aucData4[7]);
    }

    unsigned int m_uiData1;       // src: GUESS (confidence: low)
    unsigned short m_usData2;     // src: GUESS (confidence: low)
    unsigned short m_usData3;     // src: GUESS (confidence: low)
    unsigned char m_aucData4[8];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Game_004b05a0
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall Unused000();
    // src: GUESS (confidence: low)
    virtual unsigned int __stdcall Release();
    // src: GUESS (confidence: low)
    virtual void __stdcall GetGuid(Guid_004b05a0* pkOut);
};
// What the game's libraries hand out: whoever takes it over empties it.
// src: GUESS (confidence: low)
class Lent_004b05a0
{
public:
    // src: GUESS (confidence: low)
    __forceinline ~Lent_004b05a0()
    {
        if (m_pk)
            m_pk->Release();
    }
    // src: GUESS (confidence: low)
    __forceinline Game_004b05a0* Take()
    {
        Game_004b05a0* pk = m_pk;
        m_pk = 0;
        return pk;
    }

    Game_004b05a0* m_pk;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Holder_004b05a0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Holder_004b05a0(const Lent_004b05a0& k) : m_pk(const_cast<Lent_004b05a0&>(k).Take()) {}
    // src: GUESS (confidence: low)
    __forceinline ~Holder_004b05a0() { m_pk->Release(); }
    // src: GUESS (confidence: low)
    __forceinline Game_004b05a0* operator->() const { return m_pk; }

    Game_004b05a0* m_pk;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x006c7ea0]
Lent_004b05a0 CreateGame_004b05a0();
// A mod's id and version.
// src: GUESS (confidence: low)
struct ModId_004b05a0
{
    // src: GUESS (confidence: low) [0x0040a9b0]
    ModId_004b05a0(const char* szId, int iVersion);
    // src: GUESS (confidence: low) [0x0040a9e0]
    ModId_004b05a0(const ModId_004b05a0& kOther);
    // src: GUESS (confidence: low) [0x00456370]
    const char* GetId() const;
    // src: GUESS (confidence: low) [0x0040aa40]
    int GetVersion() const;

    char m_acId[0x40];  // src: GUESS (confidence: low)
    int m_iVersion;     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class List_0040e2c0
{
public:
    // src: GUESS (confidence: low) [0x0040e2c0]
    void _Incsize(unsigned int uiCount);
};
// src: GUESS (confidence: low)
struct ModNode_004b05a0
{
    ModNode_004b05a0* m_pkNext;      // src: GUESS (confidence: low)
    ModNode_004b05a0* m_pkPrevious;  // src: GUESS (confidence: low)
    ModId_004b05a0 m_kValue;         // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Tag_004b05a0
{
    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct ModPlace_004b05a0
{
    // src: GUESS (confidence: low)
    __forceinline ModPlace_004b05a0(ModNode_004b05a0* pkNode) : m_pkNode(pkNode) {}

    ModNode_004b05a0* m_pkNode;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class ModList_004b05a0
{
public:
    // src: GUESS (confidence: low)
    __forceinline ModList_004b05a0() : m_pkHead(BuyNode()), m_uiSize(0) {}
    // src: GUESS (confidence: low)
    __forceinline ModList_004b05a0(const ModList_004b05a0& kOther) : m_pkHead(BuyNode()), m_uiSize(0)
    {
        insert(begin(), kOther.begin(), kOther.end());
    }
    // src: GUESS (confidence: low) [0x00409860]
    __declspec(noalias) void Destroy();
    // src: GUESS (confidence: low)
    __forceinline void FreeAtOnce()
    {
        ModNode_004b05a0* const pkHead = m_pkHead;
        ModNode_004b05a0* pkNode = pkHead->m_pkNext;
        pkHead->m_pkNext = pkHead;
        pkHead->m_pkPrevious = pkHead;
        m_uiSize = 0;
        while (pkNode != pkHead)
        {
            ModNode_004b05a0* pkNext = pkNode->m_pkNext;
            FStringFree(pkNode);
            pkNode = pkNext;
        }
        FStringFree(pkHead);
        m_pkHead = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline void Free()
    {
        clear();
        FStringFree(m_pkHead);
        m_pkHead = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline void clear()
    {
        ModNode_004b05a0* pkNode = m_pkHead->m_pkNext;
        m_pkHead->m_pkNext = m_pkHead;
        m_pkHead->m_pkPrevious = m_pkHead;
        m_uiSize = 0;
        while (pkNode != m_pkHead)
        {
            ModNode_004b05a0* pkNext = pkNode->m_pkNext;
            FStringFree(pkNode);
            pkNode = pkNext;
        }
    }
    // src: GUESS (confidence: low)
    __forceinline void push_back(const ModId_004b05a0& kValue)
    {
        ModNode_004b05a0*& rpkLast = m_pkHead->m_pkPrevious;
        ModNode_004b05a0* pkPrevious = rpkLast;
        ModNode_004b05a0* pkHead = m_pkHead;
        ModNode_004b05a0* pkNew = (ModNode_004b05a0*)FireMalloc_007b5530(sizeof(ModNode_004b05a0));
        new ((void*)&pkNew->m_pkNext) ModNode_004b05a0*(pkHead);
        new ((void*)&pkNew->m_pkPrevious) ModNode_004b05a0*(pkPrevious);
        new ((void*)&pkNew->m_kValue) ModId_004b05a0(kValue);
        ((List_0040e2c0*)this)->_Incsize(1);
        rpkLast = pkNew;
        pkNew->m_pkPrevious->m_pkNext = pkNew;
    }
    // src: GUESS (confidence: low) [0x0040e750]
    __declspec(noalias) void Insert(ModPlace_004b05a0 kWhere, ModPlace_004b05a0 kFirst, ModPlace_004b05a0 kLast, Tag_004b05a0 kTag);
    // src: GUESS (confidence: low)
    __forceinline ModPlace_004b05a0 begin() const { return ModPlace_004b05a0(m_pkHead->m_pkNext); }
    // src: GUESS (confidence: low)
    __forceinline ModPlace_004b05a0 end() const { return ModPlace_004b05a0(m_pkHead); }
    // src: GUESS (confidence: low)
    __forceinline void insert(ModPlace_004b05a0 kWhere, ModPlace_004b05a0 kFirst, ModPlace_004b05a0 kLast)
    {
        Tag_004b05a0 kTag;
        Insert(kWhere, kFirst, kLast, kTag);
    }
    // src: GUESS (confidence: low) [0x0040d050]
    __declspec(noalias) void remove(const ModId_004b05a0& kValue);

    // src: GUESS (confidence: low)
    __forceinline static ModNode_004b05a0* BuyNode()
    {
        ModNode_004b05a0* pkNode = (ModNode_004b05a0*)FireMalloc_007b5530(sizeof(ModNode_004b05a0));
        new ((void*)&pkNode->m_pkNext) ModNode_004b05a0*(pkNode);
        new ((void*)&pkNode->m_pkPrevious) ModNode_004b05a0*(pkNode);
        return pkNode;
    }

    int m_i00;                   // src: GUESS (confidence: low)
    ModNode_004b05a0* m_pkHead;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;       // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct GuidNode_004b05a0
{
    GuidNode_004b05a0* m_pkNext;      // src: GUESS (confidence: low)
    GuidNode_004b05a0* m_pkPrevious;  // src: GUESS (confidence: low)
    Guid_004b05a0 m_kValue;           // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class GuidList_004b05a0
{
public:
    // src: GUESS (confidence: low) [0x006237d0]
    GuidList_004b05a0();
    // src: GUESS (confidence: low) [0x00495980]
    __declspec(noalias) void Destroy();
    // src: GUESS (confidence: low)
    __forceinline void Free()
    {
        clear();
        FStringFree(m_pkHead);
        m_pkHead = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline void clear()
    {
        GuidNode_004b05a0* pkNode = m_pkHead->m_pkNext;
        m_pkHead->m_pkNext = m_pkHead;
        m_pkHead->m_pkPrevious = m_pkHead;
        m_uiSize = 0;
        while (pkNode != m_pkHead)
        {
            GuidNode_004b05a0* pkNext = pkNode->m_pkNext;
            FStringFree(pkNode);
            pkNode = pkNext;
        }
    }

    int m_i00;                    // src: GUESS (confidence: low)
    GuidNode_004b05a0* m_pkHead;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;        // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00623970]
bool AddMatchingGuids_004b05a0(GuidList_004b05a0& kList, unsigned int uiFlags, int iBit);
// src: GUESS (confidence: low)
struct Header_004b05a0
{
    int m_iCapacity;  // src: GUESS (confidence: low)
    int m_iLength;    // src: GUESS (confidence: low)
    short m_sRefs;    // src: GUESS (confidence: low)
    short m_sNoFree;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x0045e5c0]
Header_004b05a0* GetInitData_004b05a0();
// src: GUESS (confidence: low)
class Text_004b05a0
{
public:
    // src: GUESS (confidence: low)
    __forceinline void Release()
    {
        Header_004b05a0* const pkData = (Header_004b05a0*)m_pszData - 1;
        if (pkData != 0 && pkData != GetInitData_004b05a0() && pkData->m_sNoFree == 0)
            FStringFree(pkData);
        m_pszData = 0;
        m_pszData = (char*)(GetInitData_004b05a0() + 1);
    }

    char* m_pszData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Version_004b05a0
{
    // src: GUESS (confidence: low) [0x00408d00]
    Version_004b05a0(const Version_004b05a0& kOther);
    // src: GUESS (confidence: low) [0x0040a5f0]
    __declspec(noalias) void Destroy();
    // src: GUESS (confidence: low)
    __forceinline void Free()
    {
        m_kSecond.Release();
        m_kFirst.Release();
    }

    unsigned short m_ausParts[4];  // src: GUESS (confidence: low)
    Text_004b05a0 m_kFirst;        // src: GUESS (confidence: low)
    Text_004b05a0 m_kSecond;       // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class ModQueries_004b05a0
{
public:
    // src: GUESS (confidence: low) [0x0040aa50]
    ModQueries_004b05a0(Database::Connection* pkDatabase, Version_004b05a0 kVersion, const ModList_004b05a0* pkFirst,
                        const ModList_004b05a0* pkSecond);
    // src: GUESS (confidence: low) [0x0040be80]
    ModList_004b05a0 GetNeeded(const ModId_004b05a0& kMod, const ModList_004b05a0& kMods);

    // src: GUESS (confidence: low)
    __forceinline void FreeResults()
    {
        ((Database::Results*)m_acScenario)->Database::Results::~Results();
        ((Database::Results*)m_acModRefer)->Database::Results::~Results();
        ((Database::Results*)m_acExclusive)->Database::Results::~Results();
        ((Database::Results*)m_acModNeed)->Database::Results::~Results();
        ((Database::Results*)m_acDlcNeed)->Database::Results::~Results();
        ((Database::Results*)m_acGameNeed)->Database::Results::~Results();
        ((Database::Results*)m_acModAllow)->Database::Results::~Results();
        ((Database::Results*)m_acDlcAllow)->Database::Results::~Results();
        ((Database::Results*)m_acGameAllow)->Database::Results::~Results();
    }

    Version_004b05a0 m_kVersion;         // src: GUESS (confidence: low)
    Database::Connection* m_pkDatabase;  // src: GUESS (confidence: low)
    int m_iFirst;                        // src: GUESS (confidence: low)
    int m_iSecond;                       // src: GUESS (confidence: low)
    char m_acGameAllow[sizeof(Database::Results)];      // src: GUESS (confidence: low)
    char m_acDlcAllow[sizeof(Database::Results)];       // src: GUESS (confidence: low)
    char m_acModAllow[sizeof(Database::Results)];       // src: GUESS (confidence: low)
    char m_acGameNeed[sizeof(Database::Results)];       // src: GUESS (confidence: low)
    char m_acDlcNeed[sizeof(Database::Results)];        // src: GUESS (confidence: low)
    char m_acModNeed[sizeof(Database::Results)];        // src: GUESS (confidence: low)
    char m_acExclusive[sizeof(Database::Results)];      // src: GUESS (confidence: low)
    char m_acModRefer[sizeof(Database::Results)];       // src: GUESS (confidence: low)
    char m_acScenario[sizeof(Database::Results)];       // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class EngineOwner_0076c1c0
{
public:
    char m_ac000[0x60];                // src: GUESS (confidence: low)
    Version_004b05a0 m_kVersion;       // +0x60, src: GUESS (confidence: low)
    char m_ac070[0xa88];               // src: GUESS (confidence: low)
    Database::Connection m_kDatabase;  // +0xaf8, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076c1c0* g_pEngineOwner_0076c1c0;
// src: GUESS (confidence: low)
__forceinline void Set_004b05a0(std::string& strOut, const char* szText)
{
    if (szText != 0)
        strOut.assign(szText);
    else
        strOut.clear();
}

// The program holds this text more than once.
extern const char g_szModList_009463e8[];  // "SELECT ModID, Version from Mods where Activated = 1", src: EXE [0x009463e8]
// Results that are thrown away by hand.
// src: GUESS (confidence: low)
class ResultsRoom_004b05a0
{
public:
    // src: GUESS (confidence: low)
    __forceinline ResultsRoom_004b05a0() { ::new (m_ac00) Database::Results(0); }
    // src: GUESS (confidence: low)
    __forceinline Database::Results& Get() { return *(Database::Results*)m_ac00; }
    // src: GUESS (confidence: low)
    __forceinline void Free() { Get().Database::Results::~Results(); }

    char m_ac00[sizeof(Database::Results)];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Leaderboard_004b0f30
{
public:
    // src: GUESS (confidence: low) [0x004b05a0]
    bool GetName(std::string& strName, std::string& strMods);
};

bool Leaderboard_004b0f30::GetName(std::string& strName, std::string& strMods)
{
    { const int iA0 = 0; }
    { const int iA1 = 0; }
    { const int iA2 = 0; }
    { const int iA3 = 0; }
    { const int iA4 = 0; }
    { const int iA5 = 0; }
    { const int iA6 = 0; }
    { const int iA7 = 0; }
    { const int iA8 = 0; }
    { const int iA9 = 0; }
    { const int iA10 = 0; }
    { const int iA11 = 0; }
    { const int iA12 = 0; }
    { const int iA13 = 0; }
    { const int iA14 = 0; }
    { const int iA15 = 0; }
    Holder_004b05a0 pkGame(CreateGame_004b05a0());
    Guid_004b05a0 kGuid;
    pkGame->GetGuid(&kGuid);
    char acGuid[0x40] = { 0 };
    kGuid.Print(acGuid, g_szGuid_00946370);
    strName.assign(acGuid);
    strMods.assign("dll Leaderboard");
    GuidList_004b05a0 kGuids;
    AddMatchingGuids_004b05a0(kGuids, 1, -1);
    ModList_004b05a0 kPackages;
    for (const GuidNode_004b05a0* pkNode = kGuids.m_pkHead->m_pkNext; pkNode != kGuids.m_pkHead; pkNode = pkNode->m_pkNext)
    {
        const Guid_004b05a0 kPackage = pkNode->m_kValue;
        char acText[0x40] = { 0 };
        kPackage.Print(acText, g_szGuid_009463b4);
        kPackages.push_back(ModId_004b05a0(acText, 1));
    }
    ResultsRoom_004b05a0 kActivated;
    Database::Connection& kDatabase = g_pEngineOwner_0076c1c0->m_kDatabase;
    ModQueries_004b05a0 kQueries(&kDatabase, g_pEngineOwner_0076c1c0->m_kVersion, &kPackages, &kPackages);
    if (kDatabase.Execute(kActivated.Get(), g_szModList_009463e8, -1))
    {
        ResultsRoom_004b05a0 kEntry;
        kDatabase.Execute(kEntry.Get(),
                          g_szEntryQuery_00946420, -1);
        ModList_004b05a0 kActive;
        while (kActivated.Get().Step())
        {
            const char* szId = kActivated.Get().GetText(0);
            kActive.push_back(ModId_004b05a0(szId, kActivated.Get().GetInt(1)));
        }
        ResultsRoom_004b05a0 kAllowed;
        kDatabase.Execute(kAllowed.Get(),
                          "SELECT Value FROM ModProperties where ModID = ? and Version = ? and Name = 'SupportsLeaderboards' "
                          "LIMIT 1",
                          -1);
        for (const ModNode_004b05a0* pkNode = kActive.m_pkHead->m_pkNext; pkNode != kActive.m_pkHead;
             pkNode = pkNode->m_pkNext)
        {
            const ModId_004b05a0& kMod = pkNode->m_kValue;
            kAllowed.Get().Bind(1, kMod.GetId(), -1, false);
            kAllowed.Get().Bind(2, kMod.GetVersion());
            int iAllowed = 0;
            if (kAllowed.Get().Step())
                iAllowed = kAllowed.Get().GetInt(0);
            kAllowed.Get().Reset();
            if (iAllowed > 0)
            {
                ModList_004b05a0 kOthers(kActive);
                kOthers.remove(kMod);
                ModList_004b05a0 kNeeded = kQueries.GetNeeded(kMod, kActive);
                const ModNode_004b05a0* const pkEnd = kNeeded.m_pkHead;
                for (const ModNode_004b05a0* pkNeeded = kNeeded.m_pkHead->m_pkNext; pkNeeded != pkEnd;
                     pkNeeded = pkNeeded->m_pkNext)
                    kOthers.remove(pkNeeded->m_kValue);
                if (kOthers.m_uiSize == 0)
                {
                    kEntry.Get().Bind(1, kMod.GetId(), -1, false);
                    kEntry.Get().Bind(2, kMod.GetVersion());
                    if (kEntry.Get().Step())
                    {
                        Set_004b05a0(strMods, kEntry.Get().GetText(0));
                        Set_004b05a0(strName, kMod.GetId());
                        kNeeded.Destroy();
                        kOthers.Destroy();
                        kAllowed.Free();
                        kActive.Destroy();
                        kEntry.Free();
                        kQueries.FreeResults();
                        kQueries.m_kVersion.Destroy();
                        kActivated.Free();
                        kPackages.Destroy();
                        kGuids.Destroy();
                        return true;
                    }
                    kEntry.Get().Reset();
                }
                kNeeded.Free();
                kOthers.FreeAtOnce();
            }
        }
        if (kActive.m_uiSize > 0)
        {
            kAllowed.Free();
            kActive.Free();
            kEntry.Free();
            kQueries.FreeResults();
            kQueries.m_kVersion.Destroy();
            kActivated.Free();
            kPackages.Free();
            kGuids.Free();
            return false;
        }
        kAllowed.Free();
        kActive.Free();
        kEntry.Free();
    }
    kQueries.FreeResults();
    kQueries.m_kVersion.Free();
    kActivated.Free();
    kPackages.Free();
    kGuids.Free();
    return true;
}
