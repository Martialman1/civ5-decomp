// c5d-pch: string
// c5d-cflags: -/EHsc -/GL -/GS +/GS- -/arch:SSE2 +/arch:SSE
// Lua function that gives the victories of the hall of fame whose packages are all here, each as a table.
#include <string>
#include <windows.h>
#include "LuaApi.h"
#include "Database/Connection.h"
#include "Database/Results.h"
#include "Localization/String.h"

// Column and field names, of which the program holds more than one copy.
extern const char g_szBaseGame_00998a30[];  // src: GUESS (confidence: low) [0x00998a30]  "{0E3751A1-F840-4E1B-9706-519BF484E59D}"
extern const char g_szrowid_00998a58[];  // src: EXE [0x00998a58]
extern const char g_szVictoryType_00998a60[];  // src: EXE [0x00998a60]
extern const char g_szVictoryType_00998a6c[];  // src: EXE [0x00998a6c]
extern const char g_szPlayerCivilizationType_00998a78[];  // src: EXE [0x00998a78]
extern const char g_szPlayerCivilizationType_00998a90[];  // src: EXE [0x00998a90]
extern const char g_szPlayerHandicapType_00998aa8[];  // src: EXE [0x00998aa8]
extern const char g_szPlayerHandicapType_00998abc[];  // src: EXE [0x00998abc]
extern const char g_szScore_00998ad0[];  // src: EXE [0x00998ad0]
extern const char g_szScore_00998ad8[];  // src: EXE [0x00998ad8]
extern const char g_szWinningTurn_00998ae0[];  // src: EXE [0x00998ae0]
extern const char g_szWinningTurn_00998aec[];  // src: EXE [0x00998aec]
extern const char g_szIsMultiplayer_00998af8[];  // src: EXE [0x00998af8]
extern const char g_szIsMultiplayer_00998b08[];  // src: EXE [0x00998b08]
extern const char g_szPlayerTeamWon_00998b18[];  // src: EXE [0x00998b18]
extern const char g_szPlayerTeamWon_00998b28[];  // src: EXE [0x00998b28]
extern const char g_szWinningTeamLeaderCivilizationType_00998b38[];  // src: EXE [0x00998b38]
extern const char g_szWinningTeamLeaderCivilizationType_00998b5c[];  // src: EXE [0x00998b5c]
extern const char g_szMapName_00998b80[];  // src: EXE [0x00998b80]
extern const char g_szMapName_00998b88[];  // src: EXE [0x00998b88]
extern const char g_szWorldSizeType_00998b90[];  // src: EXE [0x00998b90]
extern const char g_szWorldSize_00998ba0[];  // src: EXE [0x00998ba0]
extern const char g_szGameSpeedType_00998bac[];  // src: EXE [0x00998bac]
extern const char g_szGameSpeedType_00998bbc[];  // src: EXE [0x00998bbc]
extern const char g_szWinningTeamPrimaryColor_00998bcc[];  // src: EXE [0x00998bcc]
extern const char g_szWinningTeamPrimaryColor_00998be4[];  // src: EXE [0x00998be4]
extern const char g_szWinningTeamSecondaryColor_00998bfc[];  // src: EXE [0x00998bfc]
extern const char g_szWinningTeamSecondaryColor_00998c18[];  // src: EXE [0x00998c18]
extern const char g_szStartEraType_00998c34[];  // src: EXE [0x00998c34]
extern const char g_szStartEraType_00998c44[];  // src: EXE [0x00998c44]
extern const char g_szPlayerLeaderName_00998c54[];  // src: EXE [0x00998c54]
extern const char g_szLeaderName_00998c68[];  // src: EXE [0x00998c68]
extern const char g_szPlayerCivilizationName_00998c74[];  // src: EXE [0x00998c74]
extern const char g_szCivilizationName_00998c8c[];  // src: EXE [0x00998c8c]
extern const char g_szGameEndTime_00998ca0[];  // src: EXE [0x00998ca0]
extern const char g_szGameEndTime_00998cac[];  // src: EXE [0x00998cac]
// src: GUESS (confidence: low) [0x0045e060]
void FStringFree(void* pBlock);

namespace Localization
{
// The clang half of the build runs without the function-body half of the header, so the declaration is here.
// src: LIB [0x00939154]
CVLOCALIZATION_API String ConvertUTCDateTimetoLocalTZDateTime(SYSTEMTIME& kTime, const char* szFirst,
                                                              const char* szSecond);
}
// src: GUESS (confidence: low)
class SaveString_007975e0
{
public:
    // src: GUESS (confidence: low) [0x0045e5c0]
    static void* GetInitData();
};
// A short text.
// src: GUESS (confidence: low)
class Text_00760680
{
public:
    // src: GUESS (confidence: low)
    __forceinline Text_00760680() : m_pszData((char*)SaveString_007975e0::GetInitData() + 0x0c) {}
    // src: GUESS (confidence: low) [0x0040a6b0]
    ~Text_00760680();
    // src: GUESS (confidence: low)
    __forceinline const char* c_str() const { return m_pszData; }

    char* m_pszData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x0047db30]
void IdToString_00760680(const GUID& kId, Text_00760680& strOut, bool bBraces);
// src: GUESS (confidence: low) [0x006218c0]
int FindEntry_006218c0(const GUID& kId, bool bEnabledOnly);
// A package of the game.
// src: GUESS (confidence: low)
class Package_00760680
{
public:
    // src: GUESS (confidence: low) [0x00621110]
    bool HasBit(unsigned int uiBit) const;
};
// src: GUESS (confidence: low) [0x00621860]
Package_00760680* GetPackage_00760680(unsigned int uiPackage);

// The packages' ids.
// src: GUESS (confidence: low)
class Ids_00760680
{
public:
    // src: GUESS (confidence: low)
    struct Node
    {
        Node* m_pkNext;      // src: GUESS (confidence: low)
        Node* m_pkPrevious;  // src: GUESS (confidence: low)
        GUID m_kValue;       // src: GUESS (confidence: low)
    };
    // src: GUESS (confidence: low) [0x006237d0]
    Ids_00760680();
    // src: GUESS (confidence: low) [0x00495980]
    ~Ids_00760680();

    int m_i00;             // src: GUESS (confidence: low)
    Node* m_pkHead;        // src: GUESS (confidence: low)
    unsigned int m_uiSize; // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00623970]
bool CollectIds_00760680(Ids_00760680& kIds, unsigned int uiFlags, int iBit);

// The packages' ids as text, in a hash table.
// src: GUESS (confidence: low)
struct NameHash_00760680
{
};
// src: GUESS (confidence: low)
struct NameLess_00760680
{
};
// How the table sorts the names into its buckets.
// src: GUESS (confidence: low)
struct NameCompare_00760680
{
    // src: GUESS (confidence: low)
    __forceinline NameCompare_00760680() {}

    NameHash_00760680 m_kHash;  // src: GUESS (confidence: low)
    NameLess_00760680 m_kLess;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct NameAllocator_00760680
{
    // src: GUESS (confidence: low)
    __forceinline NameAllocator_00760680() {}
};
// src: GUESS (confidence: low)
struct NameNode_00760680
{
    NameNode_00760680* m_pkNext;      // src: GUESS (confidence: low)
    NameNode_00760680* m_pkPrevious;  // src: GUESS (confidence: low)
    std::string m_strName;            // src: GUESS (confidence: low)
};
// A place in the table.
// src: GUESS (confidence: low)
struct NamePlace_00760680
{
    NameNode_00760680* m_pkNode;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct NameAdded_00760680
{
    NamePlace_00760680 m_kPlace;  // src: GUESS (confidence: low)
    bool m_bNew;                  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class NameList_00760680
{
public:
    // src: GUESS (confidence: low)
    __forceinline NameList_00760680()
    {
        m_pkHead = MakeHead();
        m_uiSize = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline static NameNode_00760680* MakeHead()
    {
        NameNode_00760680* const pkHead = (NameNode_00760680*)::operator new(sizeof(NameNode_00760680));
        if (&pkHead->m_pkNext != 0)
            pkHead->m_pkNext = pkHead;
        if (&pkHead->m_pkPrevious != 0)
            pkHead->m_pkPrevious = pkHead;
        return pkHead;
    }
    // src: GUESS (confidence: low) [0x004ab1f0]
    void Clear();
    // src: GUESS (confidence: low)
    __forceinline ~NameList_00760680()
    {
        Clear();
        FStringFree(m_pkHead);
        m_pkHead = 0;
    }

    int m_i00;                    // src: GUESS (confidence: low)
    NameNode_00760680* m_pkHead;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;        // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class NameBuckets_00760680
{
public:
    // src: GUESS (confidence: low)
    __forceinline NameBuckets_00760680() : m_pkFirst(0), m_pkLast(0), m_pkEnd(0) {}
    // src: GUESS (confidence: low) [0x004ab410]
    void Assign(unsigned int uiCount, const NamePlace_00760680& kPlace);
    // src: GUESS (confidence: low)
    __forceinline ~NameBuckets_00760680()
    {
        if (m_pkFirst != 0)
            FStringFree(m_pkFirst);
        m_pkFirst = 0;
        m_pkLast = 0;
        m_pkEnd = 0;
    }

    int m_i00;                      // src: GUESS (confidence: low)
    NamePlace_00760680* m_pkFirst;  // src: GUESS (confidence: low)
    NamePlace_00760680* m_pkLast;   // src: GUESS (confidence: low)
    NamePlace_00760680* m_pkEnd;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Names_00760680
{
public:
    // src: GUESS (confidence: low) [0x004ab460]
    Names_00760680(const NameCompare_00760680& kCompare, const NameAllocator_00760680& kAllocator);
    // src: GUESS (confidence: low) [0x004a9380]
    NamePlace_00760680 Find(const std::string& strName);
    // src: GUESS (confidence: low) [0x004ab4d0]
    NameAdded_00760680 Insert(const std::string& strName, NamePlace_00760680 kWhere);
    // src: GUESS (confidence: low)
    __forceinline NamePlace_00760680 End()
    {
        NamePlace_00760680 kEnd;
        kEnd.m_pkNode = m_kNames.m_pkHead;
        return kEnd;
    }

    NameCompare_00760680 m_kCompare;   // src: GUESS (confidence: low)
    NameList_00760680 m_kNames;        // src: GUESS (confidence: low)
    NameBuckets_00760680 m_kBuckets;   // src: GUESS (confidence: low)
    unsigned int m_uiMask;             // src: GUESS (confidence: low)
    unsigned int m_uiMaxIndex;         // src: GUESS (confidence: low)
    float m_fBucketSize;               // src: GUESS (confidence: low)
};
// The body is here too, as the compiler looked into it.
// src: GUESS (confidence: low)
Names_00760680::Names_00760680(const NameCompare_00760680& kCompare,
                               const NameAllocator_00760680& kAllocator) : m_kCompare(kCompare), m_fBucketSize(4.0f)
{
    m_kBuckets.Assign(9, End());
    m_uiMask = 7;
    m_uiMaxIndex = 8;
}
// src: GUESS (confidence: low)
class Path_00760680
{
public:
    // src: GUESS (confidence: low) [0x004d6a90]
    Path_00760680();
    // src: GUESS (confidence: low) [0x00496290]
    ~Path_00760680();

    int m_ai00[134];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Path_004acc10;
// src: GUESS (confidence: low) [0x004acc10]
void GetHallOfFamePath_004acc10(Path_004acc10& kPath);
// src: GUESS (confidence: low)
class Path_004acae0;
// src: GUESS (confidence: low) [0x004acae0]
bool OpenDatabase_004acae0(Database::Connection& kDatabase, Path_004acae0& kPath);

// src: GUESS (confidence: low) [0x00760680]
int Lua_GetHallofFameData_00760680(lua_State* L)
{
    Path_00760680 kPath;
    GetHallOfFamePath_004acc10((Path_004acc10&)kPath);
    Database::Connection kDatabase;
    if (OpenDatabase_004acae0(kDatabase, (Path_004acae0&)kPath))
    {
        Database::Results kPackages(0);
        if (!kDatabase.Execute(kPackages, "SELECT PackageGUID from VictoryDLC where VictoryRow = ?;", -1))
            return 0;
        Database::Results kVictories(0);
        if (kDatabase.Execute(kVictories,
                              "SELECT rowid, * from Victories where Victories.rowid not in (select VictoryRow f"
                              "rom VictoryMods) order by Score DESC", -1))
        {
            Ids_00760680 kIds;
            Names_00760680 kNames((NameCompare_00760680()), (NameAllocator_00760680()));
            CollectIds_00760680(kIds, 1, -1);
            for (Ids_00760680::Node* pkNode = kIds.m_pkHead->m_pkNext; pkNode != kIds.m_pkHead; pkNode = pkNode->m_pkNext)
            {
                const GUID& kId = pkNode->m_kValue;
                const int iPackage = FindEntry_006218c0(kId, true);
                if (iPackage < 0)
                    continue;
                const Package_00760680* pkPackage = GetPackage_00760680(iPackage);
                if (pkPackage->HasBit(1))
                {
                    Text_00760680 strId;
                    IdToString_00760680(kId, strId, true);
                    const std::string strName(strId.c_str());
                    kNames.Insert(strName, kNames.End());
                }
            }
            const std::string strBase(g_szBaseGame_00998a30);
            bool bHasBase;
            {
                const NamePlace_00760680 kEnd = kNames.End();
                const NamePlace_00760680 kBase = kNames.Find(strBase);
                bHasBase = kBase.m_pkNode != kEnd.m_pkNode;
            }
            lua_createtable(L, 0, 0);
            const int iTable = lua_gettop(L);
            int iIndex = 1;
            while (kVictories.Step())
            {
                const int iVictory = kVictories.GetInt(g_szrowid_00998a58);
                bool bAll = true;
                bool bBase = false;
                kPackages.Bind(1, iVictory);
                while (kPackages.Step())
                {
                    const char* szId = kPackages.GetText(0);
                    const std::string strId(szId);
                    if (strId == strBase)
                        bBase = true;
                    const NamePlace_00760680 kFound = kNames.Find(std::string(szId));
                    if (kFound.m_pkNode == kNames.End().m_pkNode)
                    {
                        bAll = false;
                        break;
                    }
                }
                kPackages.Reset();
                if (!bAll || bHasBase != bBase)
                    continue;
                lua_createtable(L, 0, 0);
                const int iRow = lua_gettop(L);
                lua_pushstring(L, kVictories.GetText(g_szVictoryType_00998a60));
                lua_setfield(L, iRow, g_szVictoryType_00998a6c);
                lua_pushstring(L, kVictories.GetText(g_szPlayerCivilizationType_00998a78));
                lua_setfield(L, iRow, g_szPlayerCivilizationType_00998a90);
                lua_pushstring(L, kVictories.GetText(g_szPlayerHandicapType_00998aa8));
                lua_setfield(L, iRow, g_szPlayerHandicapType_00998abc);
                lua_pushinteger(L, kVictories.GetInt(g_szScore_00998ad0));
                lua_setfield(L, iRow, g_szScore_00998ad8);
                lua_pushinteger(L, kVictories.GetInt(g_szWinningTurn_00998ae0));
                lua_setfield(L, iRow, g_szWinningTurn_00998aec);
                lua_pushboolean(L, kVictories.GetBool(g_szIsMultiplayer_00998af8));
                lua_setfield(L, iRow, g_szIsMultiplayer_00998b08);
                lua_pushboolean(L, kVictories.GetBool(g_szPlayerTeamWon_00998b18));
                lua_setfield(L, iRow, g_szPlayerTeamWon_00998b28);
                lua_pushstring(L, kVictories.GetText(g_szWinningTeamLeaderCivilizationType_00998b38));
                lua_setfield(L, iRow, g_szWinningTeamLeaderCivilizationType_00998b5c);
                lua_pushstring(L, kVictories.GetText(g_szMapName_00998b80));
                lua_setfield(L, iRow, g_szMapName_00998b88);
                lua_pushstring(L, kVictories.GetText(g_szWorldSizeType_00998b90));
                lua_setfield(L, iRow, g_szWorldSize_00998ba0);
                lua_pushstring(L, kVictories.GetText(g_szGameSpeedType_00998bac));
                lua_setfield(L, iRow, g_szGameSpeedType_00998bbc);
                lua_pushstring(L, kVictories.GetText(g_szWinningTeamPrimaryColor_00998bcc));
                lua_setfield(L, iRow, g_szWinningTeamPrimaryColor_00998be4);
                lua_pushstring(L, kVictories.GetText(g_szWinningTeamSecondaryColor_00998bfc));
                lua_setfield(L, iRow, g_szWinningTeamSecondaryColor_00998c18);
                lua_pushstring(L, kVictories.GetText(g_szStartEraType_00998c34));
                lua_setfield(L, iRow, g_szStartEraType_00998c44);
                const char* szLeader = kVictories.GetText(g_szPlayerLeaderName_00998c54);
                if (szLeader)
                {
                    lua_pushstring(L, szLeader);
                    lua_setfield(L, iRow, g_szLeaderName_00998c68);
                }
                const char* szCivilization = kVictories.GetText(g_szPlayerCivilizationName_00998c74);
                if (szCivilization)
                {
                    lua_pushstring(L, szCivilization);
                    lua_setfield(L, iRow, g_szCivilizationName_00998c8c);
                }
                __int64 iTime = kVictories.GetInt64(g_szGameEndTime_00998ca0);
                SYSTEMTIME kTime;
                FileTimeToSystemTime((const FILETIME*)&iTime, &kTime);
                Localization::String strTime = Localization::ConvertUTCDateTimetoLocalTZDateTime(kTime, 0, 0);
                lua_pushstring(L, strTime.toUTF8());
                lua_setfield(L, iRow, g_szGameEndTime_00998cac);
                lua_rawseti(L, iTable, iIndex++);
            }
            return 1;
        }
    }
    return 0;
}
